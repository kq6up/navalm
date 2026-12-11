/* SPDX-License-Identifier: MIT */
#include "navbook.h"
#include <algorithm>
#include <cmath>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <random>
#include <stdexcept>
#include <vector>
static void require(bool p,const char *s) { if(!p) throw std::runtime_error(s); }
// Execute the PRINTED traditional K/K~L instructions independently of reduce().
// All lookups use the same rounded integers that appear in the book.
struct PencilResult { double hc, zn, k, separation; bool ready, caution; };
static PencilResult pencil(const navbook::Ageton &tab,double lat,double dec,double lha,bool interp,bool notebook=false) {
    double t=lha<180?lha:360-lha;
    double entry=t>90?180-t:t;
    double ar=tab.a(entry,interp)+tab.b(dec,interp);
    double r=tab.inverse_a(ar,interp),br=tab.b(r,interp);
    double ak=tab.a(dec,interp)-br;
    if(notebook&&ak<0) return {0,0,0,0,false,true}; // printed negative-log STOP
    double acute=notebook||ak>=15051?tab.inverse_a(ak,interp):
        tab.inverse_b(tab.b(dec,interp)+tab.b(entry,interp)-br,interp);
    double k=t<90?acute:180-acute;
    bool same=std::signbit(lat)==std::signbit(dec);
    double separation=same?std::abs(k-std::abs(lat)):k+std::abs(lat);
    require(separation<90,"Printed K~L horizon rule");
    double hc=tab.inverse_a(br+tab.b(separation,interp),interp),bh=tab.b(hc,interp);
    double az=ar-bh;
    if(notebook&&az<0) return {0,0,0,0,false,true};
    double zacute=notebook||az>=15051?tab.inverse_a(az,interp):
        tab.inverse_b(br+tab.a(separation,interp)-bh,interp);
    double z=same&&k>std::abs(lat)?zacute:180-zacute;
    bool east=lha>180;
    double zn=lat<0?(east?180-z:180+z):(east?z:360-z);
    bool ready=std::isfinite(ar)&&std::isfinite(ak)&&std::isfinite(br)&&std::isfinite(bh);
    if(!notebook&&ak<15051) ready=ready&&std::isfinite(tab.b(entry,interp));
    if(!notebook&&az<15051) ready=ready&&std::isfinite(tab.a(separation,interp));
    bool caution=false;
    for(double a:{entry,std::abs(dec),r,acute,separation,hc,zacute}) {
        if(a>90) a=180-a;
        caution=caution || a<3 || a>87;
    }
    return {hc,zn,k,separation,ready,caution};
}
int main() {
    try {
        navbook::Ageton t;
        // Regression limits below reflect 100000-scale quantization; they
        // guard this sampled domain and are not universal accuracy guarantees.
        require(t.a(30)==30103,"100000-scale logarithm at 30 degrees");
        require(t.a(20)==46595 && t.b(20)==2701,"Direct-heading reference photograph values");
        require(t.a(159)==t.a(21) && t.b(159)==t.b(21),"Bottom degree headings keep A/B names");
        require(t.a(0)>1e10 && t.b(90)>1e10,"Singular endpoints");
        require(t.b(60)==t.a(30) && t.a(60)==t.b(30),"Complement identity retains exact numerical symmetry");
        require(t.a(25)==t.b(65),"Complement identity");
        require(t.a(120)==t.a(60),"Obtuse magnitudes");
        std::mt19937_64 rng(2112027);
        std::uniform_real_distribution<double> lat(-70,70),dec(-30,30),lha(0,360);
        constexpr double rad=3.14159265358979323846/180;
        for(bool full_sky:{false,true}) for(bool interp:{false,true}) {
            std::vector<double> errors,azerrors; size_t excluded=0;
            double maxe=0,wl=0,wd=0,wh=0;
            size_t branches[8]={},zone_count[2]={},paper_stops=0;
            double zone_hc[2]={},zone_az[2]={};
            double notebook_hc=0,notebook_az=0;size_t notebook_cases=0,notebook_branches[8]={};
            rng.seed(2112027);
            for(int i=0;i<200000;++i) {
                double l=lat(rng),d=dec(rng),h=lha(rng);
                if(full_sky) {l=l/70*89;d=d/30*89;}
                auto r=t.reduce(l,d,h,interp);
                if(!r.usable) { ++excluded; continue; }
                auto written=pencil(t,l,d,h,interp);
                require(std::abs(written.hc-r.altitude)<1e-5,"Printed altitude agrees with engine");
                require(std::abs(std::remainder(written.zn-r.azimuth,360.))<1e-5,
                        "Printed elevated-pole quadrant rules agree with engine");
                if(!written.ready) ++paper_stops;
                ++branches[(l<0?4:0)+(h>180?2:0)+(std::min(h,360-h)>90?1:0)];
                double u=std::sin(l*rad)*std::sin(d*rad)+std::cos(l*rad)*std::cos(d*rad)*std::cos(h*rad);
                double n=std::cos(l*rad)*std::sin(d*rad)-std::sin(l*rad)*std::cos(d*rad)*std::cos(h*rad);
                double e=-std::cos(d*rad)*std::sin(h*rad);
                double hc=std::atan2(u,std::hypot(n,e))/rad;
                double zn=std::atan2(e,n)/rad; if(zn<0) zn+=360;
                // Audit the simpler all-A notebook path separately from the B alternatives:
                // then the name/quadrant rules. The worksheet's B alternative
                // above remains a separate independent path through the tables.
                auto notebook=pencil(t,l,d,h,interp,true);
                if(notebook.ready&&!notebook.caution &&
                   !(notebook.k>=87.5&&notebook.k<=92.5)) {
                    notebook_hc=std::max(notebook_hc,std::abs(notebook.hc-hc)*60);
                    notebook_az=std::max(notebook_az,std::abs(std::remainder(notebook.zn-zn,360.))*60);
                    ++notebook_cases;
                    ++notebook_branches[(l<0?4:0)+(h>180?2:0)+(std::min(h,360-h)>90?1:0)];
                }
                double err=std::abs(r.altitude-hc)*60;
                double az=std::abs(std::remainder(r.azimuth-zn,360.))*60;
                if(written.ready) {
                    auto zone=written.caution?1:0;
                    ++zone_count[zone];zone_hc[zone]=std::max(zone_hc[zone],err);
                    zone_az[zone]=std::max(zone_az[zone],az);
                }
                if(err>maxe) { maxe=err;wl=l;wd=d;wh=h; }
                errors.push_back(err);azerrors.push_back(az);
            }
            std::sort(errors.begin(),errors.end()); std::sort(azerrors.begin(),azerrors.end());
            std::printf("Ageton %s %s: accepted %zu/200000; excluded %zu; Hc p50 %.3f p99 %.3f max %.3f arcmin; Zn max %.3f arcmin\n",
                full_sky?"full-sky":"solar-range",interp?"interpolated":"nearest row",errors.size(),excluded,errors[errors.size()/2],errors[errors.size()*99/100],errors.back(),azerrors.back());
            std::printf("Worst Hc: lat %.8f dec %.8f LHA %.8f\n",wl,wd,wh);
            std::printf("Printed caution audit: regular %zu max Hc %.3f / Zn %.3f arcmin; caution %zu max Hc %.3f / Zn %.3f; paper STOP %zu\n",
                zone_count[0],zone_hc[0],zone_az[0],zone_count[1],zone_hc[1],zone_az[1],paper_stops);
            require(zone_count[0]>0 && zone_count[1]>0,"Both regular and caution zones audited");
            for(auto n:branches) require(n>0,"Every printed hemisphere/EW/t branch exercised");
            require(errors.size()>70000,"Sufficient accepted test domain");
            require(errors.back()<(interp?1.1:1.5),"Altitude error regression");
            require(azerrors.back()<(interp?7:14),"Azimuth quadrant regression");
            std::printf("Notebook eight-step algorithm: %zu regular cases; max Hc %.3f / Zn %.3f arcmin\n",notebook_cases,notebook_hc,notebook_az);
            require(notebook_cases>50000,"Notebook algorithm sampled across full domain");
            for(auto n:notebook_branches) require(n>0,"Notebook hemisphere/EW/t quadrants exercised");
            require(notebook_hc<(interp?2:4)&&notebook_az<(interp?11:18),"Notebook algorithm altitude/bearing regression");
        }
        for(auto c:{std::pair<double,double>{60,300},{120,240}}) {
            auto a=t.reduce(-20,15,c.first,true),b=t.reduce(-20,15,c.second,true);
            if(a.usable&&b.usable) { require(std::abs(a.altitude-b.altitude)<1e-7,"East/west symmetry");
                require(std::abs(a.azimuth+b.azimuth-360)<1e-7,"East/west azimuth"); }
        }
        for(double hemisphere:{-1.,1.}) for(double lha:{120.,240.}) {
            auto w=pencil(t,75*hemisphere,20*hemisphere,lha,true);
            require(w.k>90 && w.separation<90,"Obtuse K, positive K~L above-horizon example");
        }
        // Deliberately sample near danger-zone and singular boundaries in addition
        // to the broad random audit. A printed INF is a stop even if a software
        // limiting value could still be computed.
        size_t edge_ok=0,edge_stop=0;
        double edge_hc=0,edge_zn=0;
        for(bool interp:{false,true})
        for(double a:{.001,.004,.0082,.0084,.02,.05,1.,2.9,3.,3.1,86.9,87.,87.1,89.99,
                      90.01,92.9,93.,93.1,176.9,177.,177.1,179.99})
        for(double lat:{-80.,-60.,-30.,-5.,0.,5.,30.,60.,80.})
        for(double dec:{-60.,-23.,-3.,-.00834,.00834,3.,23.,60.})
        for(double h:{a,360-a}) {
            auto r=t.reduce(lat,dec,h,interp);
            if(!r.usable) {++edge_stop;continue;}
            auto w=pencil(t,lat,dec,h,interp);
            if(!w.ready) {++edge_stop;continue;}
            double hc=std::asin(std::sin(lat*rad)*std::sin(dec*rad)+
                std::cos(lat*rad)*std::cos(dec*rad)*std::cos(h*rad))/rad;
            double zn=std::atan2(-std::cos(dec*rad)*std::sin(h*rad),
                std::cos(lat*rad)*std::sin(dec*rad)-std::sin(lat*rad)*std::cos(dec*rad)*std::cos(h*rad))/rad;
            edge_hc=std::max(edge_hc,std::abs(w.hc-hc)*60);
            edge_zn=std::max(edge_zn,std::abs(std::remainder(w.zn-zn,360.))*60);
            ++edge_ok;
        }
        require(edge_ok>0 && edge_stop>0,"Boundary usable and stop cases exercised");
        std::printf("Targeted boundaries: %zu usable, %zu stopped; max Hc %.3f / Zn %.3f arcmin (sample, not a guarantee)\n",
            edge_ok,edge_stop,edge_hc,edge_zn);
        navbook::Options o; o.year=2027;
        auto ne=pencil(t,34,60,240,true),sw=pencil(t,34,-20,45,true);
        require(ne.k>90 && ne.zn>0 && ne.zn<90,"Northeast worked case reads obtuse K from bottom");
        require(sw.k<90 && sw.zn>180 && sw.zn<270,"Southwest worked case reads Z from bottom");
        o.sun_moon=o.planets=o.stars=o.events=o.increments=o.corrections=false;
        o.reduction=navbook::Reduction::Ageton;
        auto pdf=navbook::generate(o);
        require(pdf.find("%PDF-1.4")==0,"Native PDF header");
        require(pdf.find("/Count 52 ")!=std::string::npos,"Two opening pages, 49 Ageton pages and index");
        require(pdf.find("AGETON | DIRECT-HEADING TABLES")<pdf.find("AGETON | PENCIL FORM"),"Notebook algorithm opens Ageton section");
        require(pdf.find("WORKED EXAMPLE 1 | NORTHEAST")!=std::string::npos &&
                pdf.find("WORKED EXAMPLE 2 | SOUTHWEST")!=std::string::npos,"Both worked pencil examples present");
        require(pdf.find("TWO DEGREES PER PAGE")==std::string::npos,"No repeated layout commentary");
        o.format=navbook::Format::Latex;
        auto tex=navbook::generate(o);
        require(tex.find("\\documentclass[10pt]{article}")!=std::string::npos &&
                tex.find("\\end{document}")!=std::string::npos,"Standalone LaTeX document");
        size_t pictures=0,position=0;
        while((position=tex.find("\\begin{picture}",position))!=std::string::npos) {++pictures;++position;}
        require(pictures==52,"LaTeX preserves complete Ageton page count");
        require(tex.find("{-}{-}")!=std::string::npos,
                "LaTeX literal hyphens escaped");
        require(tex.find("\\pdfbookmark[0]")!=std::string::npos,"LaTeX section bookmarks");
        o.format=navbook::Format::Pdf;
        bool cancelled=false;
        try { navbook::generate(o,[](int,const std::string &){return false;}); }
        catch(const std::exception&) {cancelled=true;}
        require(cancelled,"Cancellation");
        for(int year:{1599,2201}) {
            bool rejected=false; o.year=year;
            try { navbook::generate(o); } catch(const std::exception &) {rejected=true;}
            require(rejected,"Unsupported year rejected");
        }
        o.year=2027; o.reduction=navbook::Reduction::None;
        bool rejected=false;
        try { navbook::generate(o); } catch(const std::exception &) {rejected=true;}
        require(rejected,"Empty section selection rejected");
        // Verify the new limb geometry by independently forward-observing a
        // geocentric Moon vector, then checking the actual printed workflow.
        double max_moon_geometry=0,max_moon_lookup=0;
        size_t moon_cases=0;
        auto tenth=[](double x){return std::floor(x*10+.5)/10.;};
        double first[540],second[26][18][2];
        for(int i=0;i<540;++i)first[i]=tenth(navbook::MoonCorrections::first(i/6.));
        for(int row=0;row<26;++row)for(int band=0;band<18;++band)for(int li=0;li<2;++li)
            second[row][band][li]=tenth(navbook::MoonCorrections::second(54+row*.3,band*5,li==0?1:-1));
        require(first[0]==34.4 && first[210]==56.5,"Reviewed Moon first-correction values");
        require(second[10][2][0]==4.2 && second[20][9][1]==4.5,"Reviewed Moon L/U values");
        for(int minute=0;minute<=5390;++minute)for(int hi=0;hi<=150;++hi)for(int li=0;li<2;++li) {
            double ha=minute/60.,hp=54+hi*.05;int limb=li==0?1:-1;
            double c=navbook::MoonCorrections::total(ha,hp,limb),ho=ha+c/60.;
            if(ho>90)continue;
            double distance=1/std::sin(hp/60*rad);
            double x=distance*std::cos(ho*rad),z=distance*std::sin(ho*rad)-.9982;
            double hc=std::atan2(z,x)/rad,sd=std::asin(.2724/std::hypot(x,z))/rad;
            double r=1.002/std::tan((ha+7.32/(ha+4.32))*rad);
            max_moon_geometry=std::max(max_moon_geometry,std::abs(hc-limb*sd-(ha-r/60.))*60);
            int i=std::min(538,minute/10),j=std::min(24,int(std::floor((hp-54)/.3))),band=int(ha/5);
            double f=(ha-i/6.)*6,g=(hp-(54+j*.3))/.3;
            double c1=first[i]*(1-f)+first[i+1]*f;
            double c2=second[j][band][li]*(1-g)+second[j+1][band][li]*g;
            max_moon_lookup=std::max(max_moon_lookup,std::abs(tenth(c1+c2-(li==1?30:0))-c));
            ++moon_cases;
        }
        require(max_moon_geometry<1e-8,"Moon parallax/SD signs and augmentation: independent forward geometry");
        require(max_moon_lookup<.27,"Printed Moon interpolation and rounding error on sampled domain");
        std::printf("Moon: %zu cases; forward residual %.3g'; maximum printed lookup error %.4f'\n",
                    moon_cases,max_moon_geometry,max_moon_lookup);
        auto moon=o;moon.corrections=true;moon.shade_rows=true;
        auto moon_pdf=navbook::generate(moon);
        require(moon_pdf.find("/Count 7 ")!=std::string::npos,"Introduction, front reference, three Moon pages, index");
        require(moon_pdf.find("MOON ALTITUDE CORRECTIONS | 0-35 degrees")!=std::string::npos &&
                moon_pdf.find("MOON ALTITUDE CORRECTIONS | 35-90 degrees")!=std::string::npos &&
                moon_pdf.find("MOON TABLES | USE AND WORKED EXAMPLES")!=std::string::npos,"Both Moon ranges and instructions");
        require(moon_pdf.find("HP 54'")==std::string::npos,"Coarse lunar parallax grid replaced");
        moon.format=navbook::Format::Latex;
        auto moon_tex=navbook::generate(moon);
        require(moon_tex.find("MOON\\ ALTITUDE\\ CORRECTIONS")!=std::string::npos &&
                moon_tex.find("UPPER\\ LIMB:")!=std::string::npos,"LaTeX includes Moon tables and limb rule");
        // Reference-only books must work without loading an ephemeris.
        auto reference=o; reference.increments=true; reference.shade_rows=true;
        auto combined=navbook::generate(reference);
        require(combined.find("/Count 63 ")!=std::string::npos,
                "Sixty combined minute pages plus introduction and index");
        reference.format=navbook::Format::Latex;
        auto combined_tex=navbook::generate(reference);
        require(combined_tex.find("SECONDS\\ CORRECTION")!=std::string::npos,
                "Combined LaTeX export includes seconds lookup");
        auto dir=std::filesystem::temp_directory_path()/std::filesystem::u8path("navalm-book-test-"+
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
        std::filesystem::create_directory(dir);
        try {
            auto path=dir/std::filesystem::u8path(u8"almanac-é.pdf");
            navbook::save(path.u8string(),"previous destination");
            navbook::save(path.u8string(),pdf);
            std::ifstream in(path,std::ios::binary);
            std::string saved((std::istreambuf_iterator<char>(in)),{});
            require(saved==pdf,"Atomic replacement and Unicode destination");
            in.close(); rejected=false;
            try {navbook::save(dir.u8string(),pdf);} catch(const std::exception &) {rejected=true;}
            require(rejected && std::filesystem::is_directory(dir),"Failed install preserves destination");
            require(std::distance(std::filesystem::directory_iterator(dir),std::filesystem::directory_iterator{})==1,
                    "Failed install removes temporary file");
        } catch(...) {std::filesystem::remove_all(dir);throw;}
        std::filesystem::remove_all(dir);
        std::puts("Annual book numerical, PDF and LaTeX structure checks passed.");
    } catch(const std::exception &e) {std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}
}
