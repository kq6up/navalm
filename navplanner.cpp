/* SPDX-License-Identifier: MIT */
#include "navplanner.h"
#include "nav_version.h"
extern "C" {
#include "nav_engine.h"
#include "navsky.h"
#include "navsight.h"
}
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>

namespace navplanner {
namespace {
constexpr double mm=72/25.4, scale=1.5*mm, pi=3.14159265358979323846;
constexpr unsigned ink=0x253740,blue=0x07516a,green=0x1d684a,amber=0xa44e09,grid=0xcfd5d8,light=0xeff2f3;
double wrap(double a){a=std::fmod(a,360);return a<0?a+360:a;}
std::string num(double a,int digits=1){std::ostringstream s;s.imbue(std::locale::classic());s<<std::fixed<<std::setprecision(digits)<<a;return s.str();}
std::string signednum(double a){return (a<-.05?"-":"+")+num(std::abs(a)<.05?0:std::abs(a));}
std::string dm(double a,int places=1,int width=2){
    long factor=places?10:1,n=std::lround(std::abs(a)*60*factor);
    std::ostringstream s;s.imbue(std::locale::classic());s<<(a<0?"-":"")<<std::setw(width)<<std::setfill('0')<<n/(60*factor)<<"°";
    s<<std::setw(places?4:2)<<std::fixed<<std::setprecision(places)<<double(n%(60*factor))/factor<<"'";return s.str();
}
std::string clock(double h){int t=int(std::lround(h*3600));char b[32];std::snprintf(b,sizeof b,"%02d:%02d:%02d",t/3600,t/60%60,t%60);return b;}
std::string latlabel(double a,int places=0){return dm(std::abs(a),places)+(a<0?" S":" N");}
std::string lonlabel(double a){return dm(std::abs(a),1,3)+(a<0?" W":" E");}
// Standard PDF Helvetica widths; UTF-8 degree is converted to WinAnsi 0xB0.
std::string winansi(const std::string &s){std::string r;for(size_t i=0;i<s.size();i++){if((unsigned char)s[i]==0xc2&&i+1<s.size()&&(unsigned char)s[i+1]==0xb0){r+=char(0xb0);i++;}else if((unsigned char)s[i]<128)r+=s[i];else throw std::runtime_error("Unsupported planner text character.");}return r;}
double textwidth(const std::string &text,double size,bool bold){
    // Numeric and prose spacing use Adobe core-font metrics, not guessed average widths.
    static const int normal[]={278,278,355,556,556,889,667,191,333,333,389,584,278,333,278,278,556,556,556,556,556,556,556,556,556,556,278,278,584,584,584,556,1015,667,667,722,722,667,611,778,722,278,500,667,556,833,722,778,667,778,722,667,611,722,667,944,667,667,611,278,278,278,469,556,333,556,556,500,556,556,278,556,556,222,222,500,222,833,556,556,556,556,333,500,278,556,500,722,500,500,500,334,260,334,584};
    static const int strong[]={278,333,474,556,556,889,722,238,333,333,389,584,278,333,278,278,556,556,556,556,556,556,556,556,556,556,333,333,584,584,611,611,975,722,722,722,722,667,611,778,722,278,556,722,611,833,722,778,667,778,722,667,611,722,667,944,667,667,611,333,278,333,584,556,333,556,611,556,611,556,333,611,611,278,278,556,278,889,611,611,611,611,389,556,333,611,556,778,556,556,500,389,280,389,584};
    double n=0;for(unsigned char c:winansi(text))n+=c==0xb0?400:(c>=32&&c<=126?(bold?strong:normal)[c-32]:0);return n*size/1000;
}
struct Painter {
    Page &p;
    void text(double x,double y,const std::string &s,double size=8,bool bold=false,unsigned color=ink,int anchor=0){
        double w=textwidth(s,size,bold);x-=anchor==1?w/2:anchor==2?w:0;
        if(x<20||x+w>592||y<18||y>774)throw std::runtime_error("Planner layout outside margins: "+s);
        Command c{};c.type=Command::Text;c.x=x;c.y=y;c.text=s;c.size=size;c.bold=bold;c.color=color;p.commands.push_back(c);
    }
    void line(double x,double y,double x2,double y2,unsigned color=grid,double weight=.5,bool dash=false){Command c{};c.type=Command::Line;c.x=x;c.y=y;c.w=x2;c.h=y2;c.color=color;c.weight=weight;c.dashed=dash;p.commands.push_back(c);}
    void box(double x,double y,double w,double h,unsigned color=ink,bool fill=false){Command c{};c.type=Command::Box;c.x=x;c.y=y;c.w=w;c.h=h;c.color=color;c.fill=fill;p.commands.push_back(c);}
    void path(const std::vector<Point> &points,unsigned color=blue,double weight=.9,bool dashed=false){Command c{};c.type=Command::Path;c.points=points;c.color=color;c.weight=weight;c.dashed=dashed;p.commands.push_back(c);}
    void circle(double x,double y,double radius){Command c{};c.type=Command::Circle;c.x=x;c.y=y;c.w=radius;c.color=0xa7b2b7;c.weight=.65;p.commands.push_back(c);}
};
NavAlmanac almanac(bool moon,double jd){NavAlmanac a{};if(nav_almanac(moon?NAV_MOON:NAV_SUN,jd,&a))throw std::runtime_error(nav_engine_last_error());return a;}
std::pair<double,double> horizontal(double lat,double lha,double dec){double h,z;int defined;navsky_horizontal(wrap(lha),dec,lat,0,&h,&z,&defined);if(!defined)throw std::runtime_error("Azimuth is undefined at the zenith. Choose another sight time.");return {h,z};}
double epoch(const Options &o){int y,m,d;char tail;
    for(size_t i=0;i<o.date.size();i++)if((i==4||i==7)?o.date[i]!='-':(o.date[i]<'0'||o.date[i]>'9'))throw std::runtime_error("Use calendar date YYYY-MM-DD."); if(std::sscanf(o.date.c_str(),"%d-%d-%d%c",&y,&m,&d,&tail)!=3||o.date.size()!=10||y<1600||y>2200||m<1||m>12)throw std::runtime_error("Use a calendar date YYYY-MM-DD, 1600 to 2200.");int days[]={31,28+(y%4==0&&(y%100!=0||y%400==0)),31,30,31,30,31,31,30,31,30,31};if(d<1||d>days[m-1])throw std::runtime_error("Invalid calendar day.");return nav_julian_date(y,m,d,0,0,0);}
Correction correction(const Options &o,double hour,double ha){
    // Use the observed-altitude reducer, not the almanac's predicted-Hc approximation.
    Sight s{};std::sscanf(o.date.c_str(),"%d-%d-%d",&s.y,&s.mo,&s.d);
    double seconds=hour*3600;s.h=int(seconds/3600);seconds-=s.h*3600;s.mi=int(seconds/60);s.s=seconds-s.mi*60;
    std::snprintf(s.body,sizeof s.body,"%s",o.moon?"moon":"sun");
    s.hs_deg=ha;s.limb=1;s.temp_c=10;s.press_mb=1010;s.reduce_at_dr=1;
    s.dr_lat=o.latitude;s.dr_lon=o.longitude;
    Reduction r{};char error[512];if(navsight_reduce(&s,&r,error,sizeof error))throw std::runtime_error(error);
    return {ha,-r.r_min,r.sd_min,r.par_min,(r.ho-ha)*60};
}
void corrections(const Options &o,Window &w){
    // Invert only to select a useful Ha range. Every printed value is then
    // evaluated directly at its printed Ha, with no rounded-term accumulation.
    auto apparent=[&](double ho){double lo=0,hi=90;for(int n=0;n<28;n++){double mid=(lo+hi)/2;auto c=correction(o,w.hour,mid);if(mid+c.sum/60<ho)lo=mid;else hi=mid;}return (lo+hi)/2;};
    double low=std::floor(apparent(w.low_hc)*12)/12;
    double high=apparent(w.low_hc+1),step=std::max(1./12,std::ceil((high-low)*3)/12);
    low=std::max(0.,std::min(low,90-4*step));
    for(int n=0;n<5;n++)w.corrections.push_back(correction(o,w.hour,low+n*step));
}
Window prepare(const Options &o,double jd,double hour){
    Window w;w.hour=hour;auto a=almanac(o.moon,jd+hour/24);w.gha=a.gha_deg;w.dec=a.dec_deg;w.lha=wrap(a.gha_deg+o.longitude);
    auto hz=horizontal(o.latitude,w.lha,w.dec);w.hc=hz.first;w.zn=hz.second;
    if(w.hc<0)throw std::runtime_error(std::string(o.moon?"Moon":"Sun")+" is below the geometric horizon at "+clock(hour)+" UTC. Choose another time.");
    auto before=almanac(o.moon,jd+(hour-150/3600.)/24),after=almanac(o.moon,jd+(hour+150/3600.)/24);
    double centre=std::round(w.lha*12)/12,span=1,minh=0,maxh=0;
    for(int attempt=0;attempt<3;attempt++){
        minh=90;maxh=-90;w.time_error_minutes=0;
        for(int k=0;k<=100;k++)for(double dec:{before.dec_deg,w.dec,after.dec_deg}){
            double lha=centre-span/2+span*k/100.,h=horizontal(o.latitude,lha,dec).first;
            minh=std::min(minh,h);maxh=std::max(maxh,h);
            w.time_error_minutes=std::max(w.time_error_minutes,std::abs(h-horizontal(o.latitude,lha,w.dec).first)*60);
        }
        if((maxh-minh)*60<=42 || attempt==2)break;
        span*=.75;
    }
    if((maxh-minh)*60>55)throw std::runtime_error("This sight changes altitude too rapidly for the printed window.");
    w.low_lha=centre-span/2;w.high_lha=centre+span/2;w.low_hc=std::floor((minh+maxh)*30-30)/60;
    w.time_curves=w.time_error_minutes>.03;corrections(o,w);return w;
}
void heading(Painter &p,const Options &o){p.text(30,25,"NavAlm | Sight Planner",17,true,blue);p.text(582,25,"PRINT AT 100%",8,true,green,2);p.text(30,43,o.date+" UTC | "+(o.moon?"MOON":"SUN")+" | ALAT "+latlabel(o.latitude,1)+" | Use within 2m30s of each alarm",8);p.line(30,51,582,51,ink,.7);}
void sight(Painter &p,const Options &o,const Window &w,int number,double top,double jd){
    const double x=72,y=top+26,width=458,height=90*mm;
    auto px=[&](double a){return x+(a-w.low_lha)/(w.high_lha-w.low_lha)*width;};
    auto py=[&](double h){return y+height-(h-w.low_hc)*60*scale;};
    p.text(30,top,num(number,0)+"  ALARM "+clock(w.hour)+" UTC",10.2,true);
    p.text(582,top,"Window centre: "+lonlabel(o.longitude),8.2,true,green,2);
    p.text(30,top+14,"At alarm: GHA "+dm(w.gha,1,3)+"   Dec "+dm(w.dec)+"   Hc "+dm(w.hc)+"   Zn "+num(w.zn)+"° T",7.5);
    p.text(30,top+25,"Hc",7.6,true,blue);p.text(582,top+14,"Az at alarm",7.3,true,amber,2);
    for(int k=int(std::ceil(w.low_lha*60));k<=int(std::floor(w.high_lha*60));k++){
        double xx=px(k/60.);p.line(xx,y,xx,y+height,k%5==0?grid:light,k%5==0?.5:.3);
        p.line(xx,y+height,xx,y+height+(k%10==0?4:2),ink,.45);
        if(k%10==0)p.text(xx,y+height+12,dm(wrap(k/60.),0,3),7.1,false,ink,1);
    }
    int low=int(std::lround(w.low_hc*60));
    for(int k=low;k<=low+60;k++){
        double yy=py(k/60.);p.line(x,yy,x+width,yy,k%5==0?grid:light,k%5==0?.55:.3);
        p.line(x-(k%10==0?7:k%5==0?4.5:2),yy,x,yy,blue,k%5==0?.6:.45);
        if(k%5==0)p.text(x-10,yy+2.4,dm(k/60.,0),7.2,false,blue,2);
    }
    auto a0=almanac(o.moon,jd+(w.hour-150/3600.)/24),a1=almanac(o.moon,jd+(w.hour+150/3600.)/24);
    std::vector<Point> az;double zlow=1e9,zhigh=-1e9;
    for(int k=0;k<=600;k++){
        double a=w.low_lha+(w.high_lha-w.low_lha)*k/600.;auto hz=horizontal(o.latitude,a,w.dec);
        double z=w.zn+std::remainder(hz.second-w.zn,360.);zlow=std::min(zlow,z);zhigh=std::max(zhigh,z);az.push_back({px(a),z});
    }
    if(zhigh-zlow>45)throw std::runtime_error("Azimuth changes too rapidly near the zenith; choose a different time.");
    zlow=std::floor(zlow*2)/2;zhigh=std::ceil(zhigh*2)/2;if(zhigh==zlow)zhigh+=.5;
    for(auto &pt:az)pt.y=y+height-(pt.y-zlow)/(zhigh-zlow)*height;
    p.path(az,amber,.75,true);
    for(double z=zlow;z<=zhigh+.01;z+=.5){double yy=y+height-(z-zlow)/(zhigh-zlow)*height;p.line(x+width,yy,x+width+3,yy,amber);p.text(x+width+7,yy+2.4,num(wrap(z))+"°",7.2,false,amber);}
    for(int curve:w.time_curves?std::vector<int>{-1,1,0}:std::vector<int>{0}){
        double dec=curve<0?a0.dec_deg:curve>0?a1.dec_deg:w.dec;std::vector<Point> points;
        for(int k=0;k<=600;k++){double a=w.low_lha+(w.high_lha-w.low_lha)*k/600.;points.push_back({px(a),py(horizontal(o.latitude,a,dec).first)});}
        p.path(points,curve<0?0x88959b:curve>0?green:blue,curve?.65:.9,curve!=0);
    }
    p.box(x,y,width,height);
    double bottom=y+height;
    p.text(30,bottom+21,w.time_curves?"Hc: "+clock(w.hour-150/3600.)+" gray / "+clock(w.hour)+" blue":"Hc: solid blue. Az: dashed amber (at alarm).",7);
    p.text(30,bottom+29,w.time_curves?clock(w.hour+150/3600.)+" green; interpolate UTC. Az: amber.":"Use actual LHA; measure vertical Ho-Hc.",7);
    p.text(30,bottom+38,"UTC __________  ALON __________",8);
    p.text(30,bottom+46,"Ho _________ Int ______ NM   T / A",8);
    p.box(270,bottom+17,312,32,grid);
    const auto &middle=w.corrections[2];
    p.text(275,bottom+25,"LOWER LIMB | 1010 hPa, 10°C | SD "+signednum(middle.sd)+"' at "+dm(middle.ha,0),7,true,blue);
    p.text(275,bottom+33,"Ha",7,true);
    p.text(275,bottom+41,"Add",7,true);
    for(size_t n=0;n<w.corrections.size();n++){
        const auto &c=w.corrections[n];double xx=330+53*n;
        p.text(xx,bottom+33,dm(c.ha,0),7,false,ink,1);
        p.text(xx,bottom+41,signednum(c.sum),7,true,ink,1);
    }
    p.text(275,bottom+48,std::string("Add = Refr + SD + PA (arcmin).")+(w.corrections.front().ha<5?" Below 5°: refraction uncertain.":""),6.3);
}
void ruler(Painter &p,int page,int count){
    p.line(30,742,582,742);p.text(30,752,"Ha = Hs + IC - dip; Ho = Ha + Add. Interpolate Add. Nonstandard atmosphere: almanac additional corrections.",7.1);
    p.line(30,765,30+10*scale,765,ink,.8);for(int k=0;k<=10;k++){double tick=k%10==0?6:k%5==0?4:2;p.line(30+k*scale,765-tick,30+k*scale,765+tick,ink,.6);}
    p.text(83,767,"10 NM = 15 mm",7.4,true,green);p.line(235,765,235+50*mm,765,ink,.8);for(int k=0;k<=5;k++)p.line(235+k*10*mm,762,235+k*10*mm,768,ink);
    p.text(385,767,"50 mm printer check",7.4);p.text(582,767,std::to_string(page)+" / "+std::to_string(count),7.4,false,ink,2);
}
void ups(Painter &p,const Options &o){
    double lat=o.latitude,r=60*scale,cx=318,cy=377,x=cx-r,y=cy-r,lon=r*std::cos(lat*pi/180);
    p.text(30,25,"NavAlm | Plotting sheet at "+latlabel(lat,1),16,true,blue);p.text(582,25,"PRINT AT 100%",8,true,green,2);
    p.text(30,44,"ALAT "+latlabel(lat,1)+" | 1 NM = 1.5 mm | Plot date / time: __________________",8.5);p.line(30,53,582,53,ink,.7);
    p.text(30,69,"Choose a whole-degree central ALON; fill in that longitude and its adjacent degrees above the lines.",7.8);
    p.text(30,84,"Daily latitude band: "+latlabel(lat-.5,1)+" to "+latlabel(lat+.5,1)+". Choose a new ALAT beyond this band.",7.8);
    for(int k=-1;k<=1;k++){double xx=cx+k*lon;p.text(std::min(560.,std::max(50.,xx)),108+(std::abs(lat)>65&&k==0?12:0),k?"_____° E/W":"ALON _____° E/W",8,true,green,1);p.line(xx,y,xx,y+2*r,ink,k?.7:.9);}
    for(int n=-60;n<=60;n++){
        double yy=cy-n*scale,tick=n%10==0?8:n%5==0?5:2;p.line(cx-tick,yy,cx+tick,yy,ink,n%5==0?.6:.45);
        if(n%5==0)p.line(x,yy,x+2*r,yy,n==0?ink:n%30==0?grid:light,n==0?1.4:n%30==0?.55:.3);
        if(n%10==0)p.text(x-7,yy+2.4,latlabel(lat+n/60.),6.8,n%30==0,ink,2);
    }
    for(int n:{-30,30})p.line(x,cy-n*scale,x+2*r,cy-n*scale,green,.6,true);
    p.circle(cx,cy,r);
    for(int z=0;z<360;z++){
        double a=z*pi/180,r2=r-(z%10==0?6:z%5==0?4:2);
        p.line(cx+r*std::sin(a),cy-r*std::cos(a),cx+r2*std::sin(a),cy-r2*std::cos(a),0xa7b2b7,.45);
        if(z%10==0){double tx=cx+(r-16)*std::sin(a),ty=cy-(r-16)*std::cos(a)+2.5;char b[20];std::snprintf(b,sizeof b,"%03d°",z);double tw=textwidth(b,6.8,false);p.box(tx-tw/2-1,ty-6,tw+2,8,0xffffff,true);p.text(tx,ty,b,6.8,false,0x687a84,1);}
    }
    p.text(30,659,"LONGITUDE DIVIDER SCALE | minutes of longitude at ALAT "+latlabel(lat,1),8.5,true,blue);
    p.text(30,675,"Measure from zero. Transfer the opening horizontally from the chosen whole-degree meridian.",7.7);
    p.line(50,698,50+lon,698,ink,.8);
    for(int k=0;k<=60;k++){double xx=50+k*lon/60;p.line(xx,695,xx,698+(k%10==0?6:k%5==0?4:2),ink,.55);if(k%10==0)p.text(xx,717,std::to_string(k),7.5,false,ink,1);}
    p.text(50+lon+15,717,"minutes",7.5);p.line(365,698,365+50*mm,698,ink,.8);for(int k=0;k<=5;k++)p.line(365+k*10*mm,695,365+k*10*mm,702,ink);
    p.text(365,717,"50 mm printer check",7.5);
    p.text(30,739,"Use LAT for NM. Transfer intercepts directly from the matching 1.5 mm/NM Hc graphs.",8,true,green);
    p.text(30,755,"From your AP, lay the intercept along Zn toward/away; draw the LOP perpendicular to Zn.",7.8);
    p.text(30,770,"Circle radius: 60 NM. Longitude spacing fixed at ALAT. Advance earlier LOPs by the run for a running fix.",7.1);
}
}
double parse_angle(const std::string &s,bool latitude){
    std::istringstream in(s);in.imbue(std::locale::classic());double d,m=0;std::string extra;
    if(!(in>>d)||!std::isfinite(d))throw std::runtime_error("Enter an angle in decimal degrees or degrees and minutes.");
    if(in>>m){if(!std::isfinite(m)||m<0||m>=60||std::floor(std::abs(d))!=std::abs(d))throw std::runtime_error("Use whole degrees followed by minutes 0 to less than 60.");d=std::signbit(d)?d-m/60:d+m/60;}
    else if(!in.eof())throw std::runtime_error("Invalid angle.");
    if(in>>extra)throw std::runtime_error("Invalid angle.");
    if(std::abs(d)>(latitude?75:180))throw std::runtime_error(latitude?"Choose ALAT between 75 S and 75 N for a readable plotting scale.":"Longitude must be between 180 W and 180 E.");return d;
}
std::vector<double> parse_times(const std::string &s){
    std::vector<double> result;std::istringstream in(s);std::string item;
    while(std::getline(in,item,',')){
        int h,m;double sec=0;int used=0;
        if(std::sscanf(item.c_str()," %d:%d:%lf %n",&h,&m,&sec,&used)!=3){sec=0;used=0;if(std::sscanf(item.c_str()," %d:%d %n",&h,&m,&used)!=2)throw std::runtime_error("Use comma-separated UTC times HH:MM or HH:MM:SS.");}
        if(used<=0||size_t(used)!=item.size()||h<0||h>23||m<0||m>59||!std::isfinite(sec)||sec<0||sec>=60)throw std::runtime_error("Invalid UTC sight time.");
        result.push_back(h+m/60.+sec/3600.);
    }
    if(result.size()<1||result.size()>4||s.empty()||s.back()==',')throw std::runtime_error("Choose one to four UTC sight times.");
    if(!std::is_sorted(result.begin(),result.end())||std::adjacent_find(result.begin(),result.end())!=result.end())throw std::runtime_error("Enter distinct UTC times in increasing order.");return result;
}
Document generate(const Options &o){
    if(!std::isfinite(o.latitude)||std::abs(o.latitude)>75||!std::isfinite(o.longitude)||std::abs(o.longitude)>180)throw std::runtime_error("Invalid ALAT or longitude.");
    double jd=epoch(o);Document doc;
    if(!o.ups_only){
        if(o.hours.empty()||o.hours.size()>4)throw std::runtime_error("Choose one to four UTC sight times.");
        char error[512];if(nav_engine_init(error,sizeof error))throw std::runtime_error(error);
        double previous=-1;for(double h:o.hours){if(!std::isfinite(h)||h<0||h>=24||h<=previous)throw std::runtime_error("UTC times must increase within one day.");previous=h;doc.windows.push_back(prepare(o,jd,h));}
        int count=int((doc.windows.size()+1)/2)+1;
        for(size_t first=0;first<doc.windows.size();first+=2){doc.pages.push_back({"Sight windows",{}});Painter p{doc.pages.back()};heading(p,o);for(size_t k=first;k<std::min(first+2,doc.windows.size());k++)sight(p,o,doc.windows[k],int(k)+1,k==first?65:405,jd);ruler(p,int(doc.pages.size()),count);}
    }
    doc.pages.push_back({"ALAT plotting sheet",{}});Painter p{doc.pages.back()};ups(p,o);return doc;
}
std::string Document::pdf() const {
    if(pages.empty())throw std::runtime_error("Empty sight pack.");
    std::vector<std::string> objects;
    objects.push_back("<< /Type /Catalog /Pages 2 0 R >>");std::string kids;
    for(size_t i=0;i<pages.size();i++)kids+=std::to_string(5+2*i)+" 0 R ";
    objects.push_back("<< /Type /Pages /Count "+std::to_string(pages.size())+" /Kids ["+kids+"] >>");
    for(auto font:{"Helvetica","Helvetica-Bold"})objects.push_back(std::string("<< /Type /Font /Subtype /Type1 /BaseFont /")+font+" /Encoding /WinAnsiEncoding >>");
    for(size_t i=0;i<pages.size();i++){
        std::ostringstream out;out.imbue(std::locale::classic());out<<std::fixed<<std::setprecision(5);
        for(const auto &c:pages[i].commands){
            double r=((c.color>>16)&255)/255.,g=((c.color>>8)&255)/255.,b=(c.color&255)/255.;
            out<<"q "<<r<<' '<<g<<' '<<b<<" RG "<<r<<' '<<g<<' '<<b<<" rg "<<c.weight<<" w "<<(c.dashed?"[4 3]":"[]")<<" 0 d\n";
            if(c.type==Command::Text){std::string text;for(unsigned char ch:winansi(c.text)){if(ch=='('||ch==')'||ch=='\\')text+='\\';text+=char(ch);}out<<"BT /F"<<(c.bold?1:0)<<' '<<c.size<<" Tf 1 0 0 1 "<<c.x<<' '<<792-c.y<<" Tm ("<<text<<") Tj ET\n";}
            else if(c.type==Command::Line)out<<c.x<<' '<<792-c.y<<" m "<<c.w<<' '<<792-c.h<<" l S\n";
            else if(c.type==Command::Box)out<<c.x<<' '<<792-c.y-c.h<<' '<<c.w<<' '<<c.h<<" re "<<(c.fill?"f":"S")<<'\n';
            else if(c.type==Command::Path&&!c.points.empty()){out<<c.points[0].x<<' '<<792-c.points[0].y<<" m ";for(size_t k=1;k<c.points.size();k++)out<<c.points[k].x<<' '<<792-c.points[k].y<<" l ";out<<"S\n";}
            else if(c.type==Command::Circle){double x=c.x,y=792-c.y,r=c.w,k=r*.5522847498307936;out<<x+r<<' '<<y<<" m "<<x+r<<' '<<y+k<<' '<<x+k<<' '<<y+r<<' '<<x<<' '<<y+r<<" c "<<x-k<<' '<<y+r<<' '<<x-r<<' '<<y+k<<' '<<x-r<<' '<<y<<" c "<<x-r<<' '<<y-k<<' '<<x-k<<' '<<y-r<<' '<<x<<' '<<y-r<<" c "<<x+k<<' '<<y-r<<' '<<x+r<<' '<<y-k<<' '<<x+r<<' '<<y<<" c S\n";}
            out<<"Q\n";
        }
        std::string body=out.str();objects.push_back("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] /Resources << /Font << /F0 3 0 R /F1 4 0 R >> >> /Contents "+std::to_string(6+2*i)+" 0 R >>");objects.push_back("<< /Length "+std::to_string(body.size())+" >>\nstream\n"+body+"endstream");
    }
    std::ostringstream out;out.imbue(std::locale::classic());out<<"%PDF-1.4\n% NavAlm Sight Planner " NAVALM_VERSION "\n";std::vector<long long> offsets{0};
    for(size_t i=0;i<objects.size();i++){offsets.push_back(static_cast<long long>(out.tellp()));out<<i+1<<" 0 obj\n"<<objects[i]<<"\nendobj\n";}
    auto xref=out.tellp();out<<"xref\n0 "<<objects.size()+1<<"\n0000000000 65535 f \n";for(size_t i=1;i<offsets.size();i++)out<<std::setfill('0')<<std::setw(10)<<offsets[i]<<" 00000 n \n";
    out<<"trailer\n<< /Size "<<objects.size()+1<<" /Root 1 0 R >>\nstartxref\n"<<xref<<"\n%%EOF\n";return out.str();
}
}
