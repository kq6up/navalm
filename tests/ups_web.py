#!/usr/bin/env python3
"""Actual web/native export identity and numerical fix consistency."""
import json,math,tempfile,subprocess,urllib.parse
from pathlib import Path
from web_book import server,request,api,ROOT
with tempfile.TemporaryDirectory(prefix='navalm-ups-') as tmp:
    work=Path(tmp);proc,port=server(ROOT/'navalm',work,work)
    try:
        for lat in [-34,0,15,70]:
            for fmt in ['pdf','svg']:
                q=urllib.parse.urlencode(dict(blank=1,latitude=lat,labels=0,format=fmt,a4=1))
                status,_,body=request(port,'/api/ups?'+q);assert status==200,(status,body)
                file=work/('sheet.'+fmt)
                subprocess.run([str(ROOT/'navalm-book'),'--traditional-ups','--latitude',str(lat),'--paper','a4','--format',fmt,'--output',str(file)],check=True)
                assert file.read_bytes()==body,'Web and CLI exports diverged'
        for bad in ['nan','71','15.5','oops','15junk']:
            assert request(port,'/api/ups?blank=1&latitude='+bad)[0]==400,bad
        cases=json.loads((ROOT/'tests/fixtures/plotting.json').read_text())['cases']
        for name,case in cases.items():
            data={'n':len(case['sights']),'centroid':1}
            for i,s in enumerate(case['sights']):
                for key,val in s.items():data[f'{key}{i}']=val
            q=urllib.parse.urlencode(data);r=api(port,'/api/fix?'+q);assert 'error' not in r,r
            assert r['method']=='cocked-hat centroid' and not r['have_ellipse']
            status,_,svg=request(port,'/api/ups?'+q);assert status==200,svg
            assert svg.count(b'data-role="compass-tick"')==360
            assert b'data-role="fix"' in svg and b'rotate(' in svg
            # Independently recover pairwise LOP intersections in the returned fix plane.
            cl=math.cos(math.radians(sum(l['ap_lat'] for l in r['lops'])/3));lines=[]
            for l in r['lops']:
                z=math.radians(l['zn']);b=math.radians(l['advanced_brg'])
                x=(l['ap_lon']-r['lon'])*60*cl+l['advanced_nm']*math.sin(b)
                y=(l['ap_lat']-r['lat'])*60+l['advanced_nm']*math.cos(b)
                u,v=math.sin(z),math.cos(z);lines.append((u,v,u*x+v*y+l['intercept_nm']))
            points=[]
            for i,j in [(0,1),(1,2),(2,0)]:
                a,b,c=lines[i];d,e,f=lines[j];det=a*e-b*d
                points.append(((c*e-b*f)/det,(a*f-c*d)/det))
            assert abs(sum(x for x,y in points)/3)<.002
            assert abs(sum(y for x,y in points)/3)<.002
        print('UPS HTTP: native/CLI export identity, both hemispheres, invalid-input rejection and stationary/running centroid passed.')
    finally:proc.terminate();proc.wait(timeout=10)
