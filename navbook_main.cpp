/* SPDX-License-Identifier: MIT */
#include "navbook.h"
#include "navups.h"
#include <cstdlib>
#include "navplanner.h"
#include "nav_version.h"
extern "C" {
#include "nav_engine.h"
}
#include <cstdio>
#include <stdexcept>
#include <string>

int main(int argc, char **argv) {
    try {
        navbook::Options o; navplanner::Options planner; bool sight_pack=false,has_date=false,traditional=false,ups_a4=false,ups_labels=false,ups_svg=false,ups_has_lat=false;
        std::string output;
        for(int i=1;i<argc;++i) {
            std::string a=argv[i];
            auto value=[&]() { if(++i>=argc) throw std::runtime_error("Missing value for "+a); return std::string(argv[i]); };
            if(a=="--help") {
                std::puts("NAVALM annual practice-book builder (" NAVALM_VERSION ")\n"
                  "Usage: navalm-book --year YYYY --output PATH [options]\n"
                  "Traditional blank UPS: --traditional-ups --latitude 15 [--longitude -47]\n"
                  "  --paper letter|a4 --format pdf|svg --output sheet.pdf\n"
                  "  Whole-degree latitude -70..70; omit longitude for handwritten labels.\n"
                  "Sight Planner: --sight-pack --date YYYY-MM-DD --body sun|moon\n"
                  "  --latitude DEGREES --longitude DEGREES --times HH:MM,HH:MM --output pack.pdf\n"
                  "  Angles: decimal degrees or quoted degrees/minutes; south/west negative.\n"
                  "  One to four increasing UTC times; --ups-only prints only the plotting sheet.\n"
                  "  --format pdf|latex  (latex writes editable .tex source)\n"
                  "  --shade-rows  (light gray alternating hourly and reference rows)\n"
                  "  --engine precise|classic   --ephemeris FILE\n"
                  "  --no-sun-moon --no-planets --no-stars --no-events\n"
                  "  --no-increments --no-corrections\n"
                  "  --reduction both|ageton|formulas|none\n"
                  "  --ageton-only  (standalone compact table booklet)\n"
                  "The concise formula guide is not the NAO Concise lookup tables."); return 0;
            } else if(a=="--traditional-ups") traditional=true;
            else if(a=="--paper"){auto v=value();if(v!="letter"&&v!="a4")throw std::runtime_error("Choose letter or a4.");ups_a4=v=="a4";}
            else if(a=="--sight-pack") sight_pack=true;
            else if(a=="--ups-only") {sight_pack=true;planner.ups_only=true;}
            else if(a=="--date") {planner.date=value();has_date=true;}
            else if(a=="--body") {auto b=value();if(b!="sun"&&b!="moon")throw std::runtime_error("Choose sun or moon.");planner.moon=b=="moon";}
            else if(a=="--latitude") {planner.latitude=navplanner::parse_angle(value(),true);ups_has_lat=true;}
            else if(a=="--longitude") {planner.longitude=navplanner::parse_angle(value(),false);ups_labels=true;}
            else if(a=="--times") planner.hours=navplanner::parse_times(value());
            else if(a=="--year") {
                auto s=value(); size_t n=0; o.year=std::stoi(s,&n);
                if(n!=s.size()) throw std::runtime_error("Year must be a whole number.");
            } else if(a=="--output") output=value();
            else if(a=="--shade-rows") o.shade_rows=true;
            else if(a=="--format") {
                auto f=value();ups_svg=false;
                if(f=="svg")ups_svg=true;
                else if(f=="pdf") o.format=navbook::Format::Pdf;
                else if(f=="latex") o.format=navbook::Format::Latex;
                else throw std::runtime_error("Choose pdf or latex format.");
            }
            else if(a=="--engine") { if(nav_engine_select(value().c_str())) throw std::runtime_error("Unknown engine."); }
            else if(a=="--ephemeris") nav_engine_set_ephemeris_path(value().c_str());
            else if(a=="--no-sun-moon") o.sun_moon=false;
            else if(a=="--no-planets") o.planets=false;
            else if(a=="--no-stars") o.stars=false;
            else if(a=="--no-events") o.events=false;
            else if(a=="--no-increments") o.increments=false;
            else if(a=="--no-corrections") o.corrections=false;
            else if(a=="--ageton-only") {
                o.sun_moon=o.planets=o.stars=o.events=o.increments=o.corrections=false;
                o.reduction=navbook::Reduction::Ageton;
            } else if(a=="--reduction") {
                auto v=value();
                if(v=="both") o.reduction=navbook::Reduction::Both;
                else if(v=="ageton") o.reduction=navbook::Reduction::Ageton;
                else if(v=="formulas") o.reduction=navbook::Reduction::Formulas;
                else if(v=="none") o.reduction=navbook::Reduction::None;
                else throw std::runtime_error("Choose both, ageton, formulas, or none.");
            } else throw std::runtime_error("Unknown option: "+a);
        }
        if(output.empty()) throw std::runtime_error("Specify --output book.pdf; use --help for options.");
        if(traditional){
            if(!ups_has_lat)throw std::runtime_error("Traditional UPS requires --latitude.");
            if(sight_pack||o.format==navbook::Format::Latex)throw std::runtime_error("Traditional UPS uses PDF or SVG and cannot be combined with a sight pack.");
            size_t n;char err[512];char *data=navups_export(nullptr,nullptr,0,nullptr,planner.latitude,ups_labels?planner.longitude:0,ups_labels,ups_a4,!ups_svg,0,&n,err,sizeof err);
            if(!data)throw std::runtime_error(err);std::string content(data,n);std::free(data);navbook::save(output,content);return 0;
        }
        if(ups_svg)throw std::runtime_error("SVG format requires --traditional-ups.");
        if(sight_pack){
            if(!has_date)throw std::runtime_error("Sight Planner requires --date YYYY-MM-DD.");
            if(o.format!=navbook::Format::Pdf)throw std::runtime_error("Sight packs use PDF format.");
            auto doc=navplanner::generate(planner);navbook::save(output,doc.pdf());
            std::fprintf(stderr,"100%% Saved sight pack (%zu pages): %s\n",doc.pages.size(),output.c_str());
            nav_engine_shutdown();return 0;
        }
        int last=-1;
        auto pdf=navbook::generate(o,[&last](int pct,const std::string &part) {
            if(pct/10!=last/10 || last<0 || pct==100) {
                std::fprintf(stderr,"%3d%% %s\n",pct,part.c_str()); last=pct;
            }
            return true;
        });
        navbook::save(output,pdf);
        std::fprintf(stderr,"Saved %s (%zu bytes)\n",output.c_str(),pdf.size());
        nav_engine_shutdown(); return 0;
    } catch(const std::exception &e) {
        std::fprintf(stderr,"Book: %s\n",e.what()); nav_engine_shutdown(); return 2;
    }
}
