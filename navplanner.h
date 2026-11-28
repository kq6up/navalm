/* SPDX-License-Identifier: MIT */
#ifndef NAVPLANNER_H
#define NAVPLANNER_H
#include <string>
#include <vector>
namespace navplanner {
struct Options {
    std::string date="2026-11-28";
    bool moon=false, ups_only=false;
    double latitude=34, longitude=-120; // east positive; only centres the LHA windows
    std::vector<double> hours{17,18.5,20.5,22}; // UTC, decimal hours
};
struct Point {double x,y;};
struct Command {
    enum Type {Text,Line,Box,Circle,Path} type;
    double x=0,y=0,w=0,h=0,size=8,weight=.5;
    unsigned color=0x253740;
    bool bold=false,dashed=false,fill=false;
    std::string text;
    std::vector<Point> points;
};
struct Page {std::string title;std::vector<Command> commands;};
struct Correction {
    double ha=0,refr=0,sd=0,par=0,sum=0; // degrees in; signed arcminutes out, lower limb
};
struct Window {
    double hour=0,gha=0,dec=0,lha=0,hc=0,zn=0,low_lha=0,high_lha=0,low_hc=0;
    double time_error_minutes=0;
    bool time_curves=false;
    std::vector<Correction> corrections;
};
struct Document {
    std::vector<Page> pages;
    std::vector<Window> windows;
    double scale_mm_per_nm=1.5;
    std::string pdf() const;
};
// Shared engine is not reentrant: call on one thread, as with the book builder.
Document generate(const Options &);
double parse_angle(const std::string &,bool latitude);
std::vector<double> parse_times(const std::string &);
}
#endif
