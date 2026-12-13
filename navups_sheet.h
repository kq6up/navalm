/* SPDX-License-Identifier: MIT
 * Approved traditional UPS: physical points; one NM = 3.65 points.
 * Included after navfltk_sheet.h. Decoration is never geographic data.
 */
#ifndef NAVUPS_SHEET_H
#define NAVUPS_SHEET_H
namespace desktop {
inline Sheet make_traditional_sheet(const Overlay &o){
    const double S=3.65,R=60*S,lat=o.sheet_lat,lon=o.sheet_lon;
    if(!std::isfinite(lat)||std::abs(lat)>70||std::floor(lat)!=lat ||
       !std::isfinite(lon)||std::abs(lon)>180||std::floor(lon)!=lon)
        throw std::runtime_error("Traditional UPS: whole-degree latitude -70 to 70 and longitude -180 to 180 required.");
    Sheet d;d.page_width=o.a4?595.275590551:612;d.page_height=o.a4?841.88976378:792;
    double W=d.page_width,H=d.page_height,cx=W/2-17,cy=345,cl=std::cos(lat*M_PI/180);
    // Preserve the solver's tangent-plane geometry. Longitude lines and all
    // geographic vectors use that same scale; sheet centre is chosen from APs.
    d.scale=S;d.ce=(lon-o.lon)*60*std::cos(o.grid_lat*M_PI/180);d.cn=(lat-o.lat)*60;
    d.pcx=cx;d.pcy=cy;d.east_scale=cl/std::cos(o.grid_lat*M_PI/180);d.clips[0]={24,78,W-72,cy+R-78};
    const std::string ink="#303030",red="#a13c35",brown="#ac692c";
    auto line=[&](double x,double y,double xx,double yy,double weight=.45,const std::string &c="#303030",const char *role="ups-decoration"){
        d.line({x,y},{xx,yy},{c,"none","",weight},0,-1,role,false);
    };
    auto text=[&](double x,double y,const std::string &t,double size=8,const std::string &c="#303030",const std::string &anchor="middle",double rotation=0,bool bold=false){
        d.text({x,y},t,0,-1,size,c,anchor,false,bold);d.captions.back().rotation=rotation;
    };
    auto degree=[](double a,bool latitude){return std::string(a<0?(latitude?"S ":"W "):(latitude?"N ":"E "))+std::to_string(int(std::abs(a)))+"°";};
    text(W/2,23,"NavAlm - Traditional Universal Plotting Sheet",11,ink,"middle",0,true);
    text(W/2,36,o.blank?"Blank sheet | 60 NM rose radius":"Sight times UTC | 60 NM rose radius",7);
    // For fixes, reproject to ALAT consistently in the plotting plane below.
    for(int n:{-60,0,60}){
        double y=cy-n*S;line(24,y,W-48,y,n==0?.9:.55,ink,"ups-parallel");
        text(W-43,y+3,degree(lat+n/60.,true),10,red,"start",0,true);
    }
    for(int i:{-1,0,1}){
        double x=cx+i*60*S*cl;if(i)line(x,78,x,cy+R,.55,ink,"ups-meridian");
        double lo=lon+i;if(lo>180)lo-=360;if(lo< -180)lo+=360;
        text(x,72,o.longitude_labels?degree(lo,false):"____°",10,red,"middle",0,true);
    }
    d.circle({cx,cy},R,{ink,"none","",.55},0,-1,"compass-rose",false);
    // More points than the generic display circle: preserve divider geometry.
    auto &circle=d.marks.back().points;circle.clear();for(int i=0;i<1440;i++){double a=i*M_PI/720;circle.push_back({cx+R*std::sin(a),cy-R*std::cos(a)});}
    for(int b=0;b<360;b++){
        double a=b*M_PI/180,len=b%10==0?11:b%5==0?7:3.5;
        line(cx+R*std::sin(a),cy-R*std::cos(a),cx+(R-len)*std::sin(a),cy-(R-len)*std::cos(a),b%10==0?.6:.35,ink,"compass-tick");
        if(b%10==0){double x=cx+(R+8)*std::sin(a),y=cy-(R+8)*std::cos(a)+2;if(b==0||b==180)x+=9;
            text(x,y,std::to_string(b),8,ink,"middle",b<=90?b:b<=270?b-180:b-360);}
    }
    line(cx,47,cx,59,.65);line(cx,77,cx,748,.65);
    for(int n=-110;n<=81;n++){
        double y=cy-n*S;if(y<47||y>748||(y>59&&y<77))continue;
        double len=n%10==0?11:n%5==0?7:3;line(cx,y,cx+len,y,n%5==0?.55:.3,ink,"latitude-minute");
        if(n%10==0&&n%60!=0&&std::abs(y-72)>10){
            text(cx-5,y+2.5,std::to_string((-n%60+60)%60),7,ink,"end");
            text(cx+len+5,y+2.5,std::to_string((n%60+60)%60),7,ink,"start");}
    }
    text(cx-7,44,"S",7,ink,"end");text(cx+17,44,"N",7,ink,"start");
    text(cx-7,761,"S latitude",7,ink,"end");text(cx+17,761,"N latitude",7,ink,"start");
    double zx=W-90,yb=742;
    auto nom=[&](double m,double phi){return Point{zx+10*S-(m+10)*S*std::cos(phi*M_PI/180),yb-2*phi};};
    for(int j=0;j<5;j+=2){std::vector<Point> v;for(int p=0;p<=280;p++)v.push_back(nom(-2*j,p/4.));for(int p=280;p>=0;p--)v.push_back(nom(-2*(j+1),p/4.));d.path(v,{"none","#d8d8d8","",0},0,-1,true,"longitude-stripe",false);}
    for(int p=0;p<=70;p+=5){auto a=nom(50,p),b=nom(-10,p);line(a.x,a.y,b.x,b.y,p%10==0?.5:.3,ink,"longitude-latitude");}
    for(int m:{50,40,30,20,10,0,-2,-4,-6,-8,-10}){std::vector<Point> v;for(int p=0;p<=280;p++)v.push_back(nom(m,p/4.));d.path(v,{ink,"none","",m>=0||m==-10?.5:.3},0,-1,false,"longitude-curve",false);}
    for(int p=0;p<=70;p+=10)text(zx+10*S+5,yb-2*p+2.5,std::to_string(p)+"°",7,ink,"start");
    for(int m:{50,40,30,20,10,0,-10})text(nom(m,0).x,yb+12,std::to_string(std::abs(m)));
    auto na=nom(50,std::abs(lat)),nb=nom(-10,std::abs(lat));line(na.x,na.y,nb.x,nb.y,.65,red);
    text(zx-20*S,588,"LONGITUDE MINUTES / DEPARTURE",7,ink,"middle",0,true);
    text(zx-20*S,766,"Right strip: 2' divisions - red line: "+std::to_string(int(std::abs(lat)))+"°",6.5);
    if(o.blank){for(auto row:{std::pair<double,const char*>{602,"Date: _______________________"},{623,"DR: ________________________"},{644,"Fix: ________________________"}})text(26,row.first,row.second,9,ink,"start");}
    else{
        auto lines=geometry(o.reductions,o.fix);
        // Convert the old plane to the printed latitude's longitude scale.
        double ratio=cl/std::cos(o.grid_lat*M_PI/180);
        auto P=[&](double e,double n){return Point{cx+(e-d.ce)*ratio*S,cy-(n-d.cn)*S};};
        // Native maps and GeoJSON use this same transformation via Sheet::east_scale.
        auto arrow=[&](Point a,Point b,const char *role,const std::string &color){
            d.line(a,b,{color,"none","",.7},1,0,role);
            double x=b.x-a.x,y=b.y-a.y,len=std::hypot(x,y);if(len<1e-9)return;x/=len;y/=len;
            for(int sign:{-1,1})d.line(b,{b.x-5*x+sign*1.4*y,b.y-5*y-sign*1.4*x},{color,"none","",.7},1,0,"open-arrow");
        };
        for(size_t i=0;i<lines.size();i++){
            auto l=lines[i];Point ap=P(l.ae,l.an),ip=P(l.e,l.n),original=P(l.original_e,l.original_n);
            if(o.fix.advanced_nm[i]>0)d.line(original,ap,{red,"none","2 3",.6},1,0,"motion");
            d.circle(ap,3.3,{red,"none","",.65},1,0,"assumed-position");arrow(ap,ip,"intercept",red);
            double vx=l.un*ratio,vy=l.ue,len=std::hypot(vx,vy);vx/=len;vy/=len;
            // Clip the infinite LOP to a 56-NM radius, without changing scale.
            double px=ip.x-cx,py=ip.y-cy,dot=px*vx+py*vy,disc=dot*dot+std::pow(56*S,2)-px*px-py*py;
            if(disc<=0)continue;double t0=-dot-std::sqrt(disc),t1=-dot+std::sqrt(disc);
            Point a{ip.x+t0*vx,ip.y+t0*vy},b{ip.x+t1*vx,ip.y+t1*vy};
            arrow(a,b,"lop",brown);arrow(b,a,"lop-end",brown);
            double t=t0*.8+t1*.2;Point q{ip.x+t*vx,ip.y+t*vy};double ang=std::atan2(vy,vx)*180/M_PI;
            if(ang>90)ang-=180;if(ang< -90)ang+=180;double nx=-std::sin(ang*M_PI/180),ny=std::cos(ang*M_PI/180);
            std::string name=std::strcmp(o.sights[i].body,"star")?o.sights[i].body:o.sights[i].star;
            if(!name.empty())name[0]=std::toupper((unsigned char)name[0]);
            char time[32];int sec=std::lround(o.sights[i].s)+60*o.sights[i].mi+3600*o.sights[i].h;sec%=86400;
            std::snprintf(time,sizeof time,"%02d:%02d:%02d",sec/3600,sec/60%60,sec%60);
            for(int side:{-1,1}){d.text({q.x+(side<0?-4:10)*nx,q.y+(side<0?-4:10)*ny},side<0?name:time,2,0,8,red,"middle",false,false,false,false,true);d.captions.back().rotation=ang;}
        }
        Point fix=P(0,0);d.circle(fix,3.2,{red,"none","",1},3,0,"fix");d.text({fix.x+6,fix.y-7},"FIX",3,0,7,red,"start",false,true);
        char a[64],b[64];text(26,602,o.centroid&&lines.size()==3?"THREE-SIGHT CENTROID":"CELESTIAL FIX",8,red,"start",0,true);
        text(26,620,navsight_fmt_lat(o.fix.lat,a,sizeof a),9,red,"start");text(26,635,navsight_fmt_lon(o.fix.lon,b,sizeof b),9,red,"start");
        text(26,652,"RMS residual: "+decimal(o.fix.rms_nm,2)+" NM",7,ink,"start");
        char stamp[80];std::snprintf(stamp,sizeof stamp,"Fix UTC %04d-%02d-%02d %02d:%02d:%02d",o.fix.fy,o.fix.fmo,o.fix.fd,o.fix.fh,o.fix.fmi,int(std::floor(o.fix.fs)));
        text(26,665,stamp,7,ink,"start");
    }
    text(26,687,"Print at 100% / Actual size",8,ink,"start",0,true);
    text(26,700,"Check both arms: each must measure 20 mm.",7,ink,"start");
    double cal=20*72/25.4;line(30,762,30+cal,762,.65);line(30,762,30,762-cal,.65);
    line(28,762-cal,32,762-cal,.6);line(30+cal,760,30+cal,764,.6);text(30+cal/2,774,"20 mm",7);
    text(105,729,"1 NM = 1.2876 mm",7,ink,"start");
    text(W/2,H-12,"NavAlm - Traditional Universal Plotting Sheet",6.5);
    return d;
}
}
#endif
