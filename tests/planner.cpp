/* SPDX-License-Identifier: MIT */
#include "navplanner.h"
extern "C" {
#include "nav_engine.h"
}
#include <cmath>
#include <cstdio>
#include <limits>
#include <stdexcept>
#include <functional>
static void require(bool b,const char *s){if(!b)throw std::runtime_error(s);}
static void rejected(std::function<void()> f){bool bad=false;try{f();}catch(const std::exception&){bad=true;}require(bad,"Invalid planner input accepted");}
static double altitude(double lat,double dec,double lha){const double r=std::acos(-1.)/180;return std::asin(std::sin(lat*r)*std::sin(dec*r)+std::cos(lat*r)*std::cos(dec*r)*std::cos(lha*r))/r;}
int main(){try{
    navplanner::Options o;auto sun=navplanner::generate(o);
    require(sun.pages.size()==3&&sun.windows.size()==4,"Four sights plus UPS page count");
    const double scale=1.5*72/25.4;double largest=0;
    for(bool moon:{false,true}){
        o.moon=moon;o.hours=moon?std::vector<double>{10,12,14,16}:std::vector<double>{17,18.5,20.5,22};
        auto doc=navplanner::generate(o);
        require(doc.pdf().find("/MediaBox [0 0 612 792]")!=std::string::npos,"Letter-size PDF");
        for(size_t j=0;j<doc.windows.size();j++){
            auto w=doc.windows[j];require(std::abs(w.hc-altitude(o.latitude,w.dec,w.lha))<1e-9,"Independent spherical altitude");
            NavAlmanac terms{};require(!nav_almanac(moon?NAV_MOON:NAV_SUN,nav_julian_date(2026,11,28,0,0,0)+w.hour/24,&terms),"Correction ephemeris");
            require(w.corrections.size()==5,"Five apparent-altitude correction entries");
            double previous=-1;
            for(auto c:w.corrections){
                const double r=std::acos(-1.)/180;
                require(c.ha>=0&&c.ha<=90&&c.ha>previous,"Correction altitudes ordered and valid");previous=c.ha;
                double refr=-1.002*std::tan((90-c.ha-7.32/(c.ha+4.32))*r)*(0.28*1010/283);
                double true_limb=c.ha+refr/60;
                double sd=terms.sd_deg*60*(moon?1+std::sin(terms.hp_deg*r)*std::sin(true_limb*r):1);
                double par=std::asin(std::sin(terms.hp_deg*r)*std::cos(true_limb*r))/r*60;
                require(std::abs(c.refr-refr)<1e-9&&std::abs(c.sd-sd)<1e-9&&std::abs(c.par-par)<1e-9,"Observed-altitude R, augmented SD and parallax");
                require(std::abs(c.sum-(refr+sd+par))<1e-9,"Signed correction sum, before rounding");
                require(std::abs(c.ha*12-std::round(c.ha*12))<1e-7,"Printed Ha uses exact five-minute steps");
            }
            auto first=w.corrections.front(),last=w.corrections.back();
            require(first.ha+first.sum/60<=w.low_hc+1e-6&&last.ha+last.sum/60>=w.low_hc+1-1e-6,"Correction table brackets plotted Ho range");
            require(doc.pdf().find("Ha = Hs + IC - dip; Ho = Ha + Add.")!=std::string::npos,"Printed correction sequence");
            require(w.low_lha<w.high_lha,"Nonempty LHA window");
            bool got=false;
            for(auto c:doc.pages[j/2].commands)if(c.type==navplanner::Command::Path&&c.color==0x07516a){
                double top=(j%2?405:65)+26;
                if(std::abs(c.points.front().y-(top+90*72/25.4-(altitude(o.latitude,w.dec,w.low_lha)-w.low_hc)*60*scale))<1e-7)got=true;
            }
            require(got,"Graph Hc uses exact 1.5 mm per minute scale");
            for(int k=-10;k<=10;k++){
                double sec=k*15.,jd=nav_julian_date(2026,11,28,0,0,0)+(w.hour+sec/3600)/24;
                NavAlmanac a{},edge{};require(!nav_almanac(moon?NAV_MOON:NAV_SUN,jd,&a),"Ephemeris sample");
                double dec=w.dec;
                if(w.time_curves){double ej=nav_julian_date(2026,11,28,0,0,0)+(w.hour+(sec<0?-150:150)/3600.)/24;
                    require(!nav_almanac(moon?NAV_MOON:NAV_SUN,ej,&edge),"Edge epoch");dec+=(edge.dec_deg-w.dec)*std::abs(sec)/150;}
                for(double lha:{w.low_lha,w.lha,w.high_lha})largest=std::max(largest,std::abs(altitude(o.latitude,dec,lha)-altitude(o.latitude,a.dec_deg,lha))*60);
            }
        }
        if(moon)require(doc.windows[0].time_curves,"Moon declination has time-specific curves");
    }
    require(largest<.03,"Printed UTC approximation exceeds 0.03 minute in sample pack");
    o.moon=false;o.hours={15};
    auto low=navplanner::generate(o);
    require(low.pages.size()==2&&low.windows[0].corrections.front().ha<5,"Single low-altitude sight pack");
    require(low.pdf().find("refraction uncertain")!=std::string::npos,"Low-altitude note printed");
    require(low.windows[0].corrections.front().sum<0&&low.windows[0].corrections.back().sum>0,"Low Sun correction changes sign across lookup");
    o.ups_only=true;
    for(double lat:{-75.,-34.,0.,34.,75.}){
        o.latitude=lat;auto doc=navplanner::generate(o);require(doc.pages.size()==1,"UPS-only count");
        bool spacing=false;for(auto c:doc.pages[0].commands)if(c.type==navplanner::Command::Line&&std::abs(c.x-(318+60*scale*std::cos(lat*std::acos(-1.)/180)))<1e-7&&std::abs(c.w-c.x)<1e-9&&c.h-c.y>500)spacing=true;
        require(spacing,"Longitude meridian spacing equals 60 NM times cosine ALAT");
    }
    require(navplanner::parse_angle("-0 30",true)==-.5,"South/west below one degree");
    require(navplanner::parse_times("10:00,12:30:15").size()==2,"UTC seconds input");
    for(auto text:{"nan","34 rubbish","34 60","34.5 10","76"})rejected([&]{navplanner::parse_angle(text,true);});
    for(auto text:{"","10:00,","24:00","12:00,10:00","12:00,12:00","10:00:60","10:00junk"})rejected([&]{navplanner::parse_times(text);});
    o.date="2026-02-30";rejected([&]{navplanner::generate(o);});
    o.date="2026-11-28";o.ups_only=false;o.moon=true;o.latitude=34;o.longitude=-120;o.hours={0};rejected([&]{navplanner::generate(o);});
    o.latitude=std::numeric_limits<double>::quiet_NaN();rejected([&]{navplanner::generate(o);});
    std::printf("Planner: Sun/Moon geometry and altitude corrections, lookup coverage, low-altitude signs, physical scales, UTC interpolation (max %.6f arcmin), latitude range and input guards passed.\n",largest);
    nav_engine_shutdown();return 0;
}catch(const std::exception &e){std::fprintf(stderr,"Planner check: %s\n",e.what());return 1;}}
