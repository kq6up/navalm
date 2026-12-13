/* SPDX-License-Identifier: MIT */
#include "navups.h"
#include "navfltk_plot.h"
#include <filesystem>
#include <fstream>
using namespace desktop;
void check(bool ok,const char *why){if(!ok)throw std::runtime_error(why);}
int main(){try{
 char err[512];std::vector<Sight>s(3);std::vector<Reduction>r(3);
 for(int i=0;i<3;i++){date_time("2026-12-13","12:00:00",s[i]);std::strcpy(s[i].body,"sun");s[i].hs_deg=30;s[i].temp_c=10;s[i].press_mb=1010; r[i].ap_lat=15;r[i].ap_lon=-47;}
 r[0].zn=90;r[1].zn=0;r[2].zn=45;r[2].intercept_nm=6/std::sqrt(2.);
 FixResult f{},ls{};
 check(!navsight_fix_method(s.data(),r.data(),3,0,0,0,0,0,0,0,&f,1,err,sizeof err),err);
 check(!navsight_fix(s.data(),r.data(),3,0,0,0,0,0,0,0,&ls,err,sizeof err),err);
 check(std::abs((f.lat-15)*60-2)<1e-9&&std::abs((f.lon+47)*60*std::cos(15*M_PI/180)-2)<1e-9,"triangle centroid (2,2)");
 check(std::abs((ls.lat-15)*60-1.5)<1e-9,"least squares unchanged");check(!f.have_ellipse&&ls.have_ellipse,"centroid has no LS ellipse");
 auto o=overlay(s,r,f);o.traditional=true;o.sheet_lat=15;o.sheet_lon=-47;o.centroid=true;
 auto d=make_sheet(o);bool got=false;
 for(auto &m:d.marks)if(m.role=="fix"){auto g=d.geographic(o,{(m.points[0].x+m.points[48].x)/2,(m.points[0].y+m.points[48].y)/2});check(std::abs(g.lat-f.lat)<1e-10&&std::abs(g.lon-f.lon)<1e-10,"fix symbol matches returned coordinates");got=true;}
 check(got,"fix symbol present");
 // The configured ALAT may differ from the solver plane; geographic anchoring must survive.
 o.sheet_lat=16;auto projected=make_sheet(o);auto origin=projected.canvas(0,0);auto geo=projected.geographic(o,origin);
 check(std::abs(geo.lat-f.lat)<1e-10&&std::abs(geo.lon-f.lon)<1e-10,"ALAT reprojection roundtrip");o.sheet_lat=15;
 // Name/time pairs share an angle and lie on opposite sides of their LOP.
 std::vector<const Caption*> labels;for(auto &c:d.captions)if(c.map_geometry)labels.push_back(&c);
 check(labels.size()==6,"one name/time pair per LOP");
 for(size_t i=0;i<labels.size();i+=2){auto &a=*labels[i],&b=*labels[i+1];check(a.rotation==b.rotation,"name/time rotations match");
  double angle=a.rotation*M_PI/180,normal_x=-std::sin(angle),normal_y=std::cos(angle);
  check(std::abs((b.point.x-a.point.x)*normal_x+(b.point.y-a.point.y)*normal_y-14)<1e-9,"labels straddle the actual line");}

 auto gj=geojson(o);check(gj.find("longitude-")==std::string::npos&&gj.find("compass")==std::string::npos,"decoration absent from GeoJSON");
 // Running fix: common one-hour eastward movement translates the whole triangle.
 for(auto &si:s){si.has_motion=1;si.course=90;si.speed=5;}
 FixResult run{};check(!navsight_fix_method(s.data(),r.data(),3,1,2026,12,13,13,0,0,&run,1,err,sizeof err),err);
 check(std::abs((run.lon-f.lon)*60*std::cos(15*M_PI/180)-5)<1e-6,"running centroid preserves advancement");
 r[1].zn=90.5;check(navsight_fix_method(s.data(),r.data(),3,0,0,0,0,0,0,0,&run,1,err,sizeof err)!=0,"nearly parallel centroid rejected");r[1].zn=0;
 check(!navsight_fix_method(s.data(),r.data(),2,0,0,0,0,0,0,0,&run,1,err,sizeof err),"two-line intersection");
 std::filesystem::create_directories(".build/ups-test");
 for(double lat:{-70.,-34.,0.,15.,34.,70.})for(bool a4:{false,true}){
  Overlay blank;blank.traditional=blank.blank=true;blank.sheet_lat=blank.lat=blank.grid_lat=lat;blank.a4=a4;blank.longitude_labels=false;
  auto sheet=make_sheet(blank);int ticks=0,curves=0,stripes=0;std::vector<const Mark*> nm;
  for(auto &m:sheet.marks){check(!m.map_geometry,"blank sheet contains no geographic overlays");if(m.role=="compass-tick")ticks++;if(m.role=="longitude-curve"){curves++;nm.push_back(&m);}if(m.role=="longitude-stripe")stripes++;}
  check(ticks==360&&curves==11&&stripes==3,"full rose and nomogram");
  for(int p=0;p<=280;p++){
   double factor=3.65*std::cos(p/4.*M_PI/180);
   check(std::abs(nm[7]->points[p].x-nm[3]->points[p].x-24*factor)<1e-9,"main20 + remainder4 divider distance");
   for(int i=5;i<10;i++)check(std::abs(nm[i+1]->points[p].x-nm[i]->points[p].x-2*factor)<1e-9,"five two-minute subdivisions");
  }
  for(int format:{0,1}){size_t size=0;char *data=navups_export(nullptr,nullptr,0,nullptr,lat,0,0,a4,format,0,&size,err,sizeof err);check(data,err);
   std::string path=".build/ups-test/blank-"+std::to_string(int(lat))+(a4?"-a4":"-letter")+(format?".pdf":".svg");std::ofstream(path,std::ios::binary).write(data,size);std::free(data);}
 }
 for(int format:{0,1}){size_t n;char *data=navups_export(s.data(),r.data(),3,&f,15,-47,1,0,format,1,&n,err,sizeof err);check(data,err);std::ofstream(std::string(".build/ups-test/fix")+(format?".pdf":".svg"),std::ios::binary).write(data,n);std::free(data);}
 size_t n;check(!navups_export(nullptr,nullptr,0,nullptr,15.1,0,0,0,0,0,&n,err,sizeof err),"fractional centre rejected");
 std::puts("UPS: both hemispheres, Letter/A4, divider scale, exports, centroid, motion and geographic isolation passed.");return 0;
}catch(const std::exception&e){std::fprintf(stderr,"UPS: %s\n",e.what());return 1;}}
