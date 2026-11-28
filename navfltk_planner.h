/* SPDX-License-Identifier: MIT */
#ifndef NAVFLTK_PLANNER_H
#define NAVFLTK_PLANNER_H
#include "navplanner.h"
#include "navbook.h"
#include <FL/Fl_Group.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Check_Button.H>
#include <FL/Fl_Native_File_Chooser.H>
#include <FL/fl_draw.H>
#include <functional>
#include <memory>
#include <ctime>
class PlannerCanvas:public Fl_Widget {
public:
    navplanner::Document document;size_t page=0;
    PlannerCanvas(int x,int y,int w,int h):Fl_Widget(x,y,w,h){}
    void draw()override{
        fl_push_clip(x(),y(),w(),h());fl_color(fl_rgb_color(218,224,226));fl_rectf(x(),y(),w(),h());
        double s=std::min((w()-16)/612.,(h()-16)/792.);double ox=x()+(w()-612*s)/2,oy=y()+8;
        auto X=[&](double v){return int(std::lround(ox+v*s));};auto Y=[&](double v){return int(std::lround(oy+v*s));};
        fl_color(FL_WHITE);fl_rectf(X(0),Y(0),int(612*s),int(792*s));
        if(page<document.pages.size())for(const auto &c:document.pages[page].commands){
            fl_color(fl_rgb_color((c.color>>16)&255,(c.color>>8)&255,c.color&255));
            fl_line_style(c.dashed?FL_DASH:FL_SOLID,std::max(1,int(std::lround(c.weight*s))));
            if(c.type==navplanner::Command::Text){fl_font(c.bold?FL_HELVETICA_BOLD:FL_HELVETICA,std::max(5,int(std::lround(c.size*s))));fl_draw(c.text.c_str(),X(c.x),Y(c.y));}
            else if(c.type==navplanner::Command::Line)fl_line(X(c.x),Y(c.y),X(c.w),Y(c.h));
            else if(c.type==navplanner::Command::Box){if(c.fill)fl_rectf(X(c.x),Y(c.y),int(c.w*s),int(c.h*s));else fl_rect(X(c.x),Y(c.y),int(c.w*s),int(c.h*s));}
            else if(c.type==navplanner::Command::Circle)fl_arc(X(c.x-c.w),Y(c.y-c.w),int(2*c.w*s),int(2*c.w*s),0,360);
            else if(c.type==navplanner::Command::Path){fl_begin_line();for(auto p:c.points)fl_vertex(X(p.x),Y(p.y));fl_end_line();}
        }
        fl_line_style(FL_SOLID);fl_pop_clip();
    }
};
class SightPlannerPanel:public Fl_Group {
public:
    Fl_Input *date,*lat,*lon,*times;Fl_Choice *body,*page;Fl_Check_Button *ups_only;
    PlannerCanvas *canvas;Fl_Box *summary;
    std::function<void(const std::string&,bool)> notify;
    std::function<void()> load_almanac;
    std::vector<std::unique_ptr<std::function<void()>>> callbacks;
    void bind(Fl_Widget *w,std::function<void()> f){callbacks.push_back(std::make_unique<std::function<void()>>([this,f]{try{f();}catch(const std::exception &e){if(notify)notify(e.what(),true);}}));w->callback([](Fl_Widget*,void*p){(*static_cast<std::function<void()>*>(p))();},callbacks.back().get());}
    Fl_Input *entry(int y,int width,const char *label){auto *e=new Fl_Input(36,y,width,28,label);e->align(FL_ALIGN_TOP_LEFT);e->labelsize(12);e->textsize(14);e->when(FL_WHEN_CHANGED);bind(e,[this]{invalidate();});return e;}
    void invalidate(){canvas->document={};canvas->redraw();page->clear();summary->copy_label("Inputs changed. Preview again to see the new pack.");}
    navplanner::Options options(){navplanner::Options o;o.date=date->value();o.moon=body->value()==1;o.latitude=navplanner::parse_angle(lat->value(),true);o.longitude=navplanner::parse_angle(lon->value(),false);o.ups_only=ups_only->value();if(!o.ups_only)o.hours=navplanner::parse_times(times->value());return o;}
    void preview(){auto doc=navplanner::generate(options());canvas->document=std::move(doc);canvas->page=0;page->clear();for(size_t i=0;i<canvas->document.pages.size();i++)page->add((std::to_string(i+1)+": "+canvas->document.pages[i].title).c_str());page->value(0);canvas->redraw();summary->copy_label("Ready. Print the PDF at Actual Size / 100%. Check the 50 mm ruler before using dividers.");}
    void save_to(const std::string &path){preview();navbook::save(path,canvas->document.pdf());if(notify)notify("Saved Sight Planner PDF: "+path,false);}
    void save(){preview();Fl_Native_File_Chooser f;f.title("Print Sight Pack — save PDF");f.filter("PDF\t*.pdf");f.type(Fl_Native_File_Chooser::BROWSE_SAVE_FILE);f.options(Fl_Native_File_Chooser::SAVEAS_CONFIRM);f.preset_file("NavAlm-sight-pack.pdf");if(!f.show()){std::string path=f.filename();if(path.size()<4||path.substr(path.size()-4)!=".pdf")path+=".pdf";navbook::save(path,canvas->document.pdf());if(notify)notify("Saved Sight Planner PDF: "+path,false);}}
    SightPlannerPanel():Fl_Group(16,130,1148,672,"Sight Planner"){
        begin();date=entry(174,166,"UTC date · YYYY-MM-DD");
        body=new Fl_Choice(220,174,140,28,"Object");body->align(FL_ALIGN_TOP_LEFT);body->add("Sun|Moon");body->value(0);bind(body,[this]{invalidate();});
        lat=entry(234,324,"ALAT · degrees or DD MM.m (S negative)");lat->value("34");
        lon=entry(294,324,"Window-centre ALON (W negative)");lon->value("-120");
        times=entry(354,324,"Alarms · 1–4 UTC times, comma separated");times->value("17:00,18:30,20:30,22:00");
        auto *load=new Fl_Button(36,402,156,30,"Use Almanac inputs");load->labelsize(12);bind(load,[this]{if(load_almanac)load_almanac();});
        ups_only=new Fl_Check_Button(204,402,156,30,"UPS only");ups_only->labelsize(12);bind(ups_only,[this]{invalidate();});
        auto *view=new Fl_Button(36,450,126,34,"Preview");bind(view,[this]{preview();});
        auto *save_button=new Fl_Button(176,450,184,34,"Print Sight Pack…");bind(save_button,[this]{save();});
        page=new Fl_Choice(36,528,324,30,"Preview page");page->align(FL_ALIGN_TOP_LEFT);bind(page,[this]{if(page->value()>=0)canvas->page=page->value();canvas->redraw();});
        summary=new Fl_Box(36,578,324,68,"Choose inputs, then Preview. PDFs need no TeX.");summary->align(FL_ALIGN_WRAP|FL_ALIGN_LEFT|FL_ALIGN_INSIDE);summary->labelsize(13);
        auto *help=new Fl_Box(36,654,324,128,"Use ALAT throughout the printed pack.\nActual UTC + your chosen ALON give LHA.\nCompare fully corrected Ho with Hc vertically.\nTransfer the opening directly to the UPS.\nMoon: interpolate the printed UTC curves.\nALON centres each window; it is not a route.");help->align(FL_ALIGN_WRAP|FL_ALIGN_LEFT|FL_ALIGN_INSIDE);help->labelsize(12);
        canvas=new PlannerCanvas(384,146,760,640);resizable(canvas);end();
        std::time_t t=std::time(nullptr);char stamp[20];std::strftime(stamp,sizeof stamp,"%Y-%m-%d",std::gmtime(&t));date->value(stamp);
    }
};
#endif
