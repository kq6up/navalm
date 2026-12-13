/* SPDX-License-Identifier: MIT */
#include "navups.h"
#include "navfltk_plot.h"
#include <locale>
namespace {
std::string winansi(const std::string &s){std::string r;for(size_t i=0;i<s.size();i++){if((unsigned char)s[i]==0xc2&&i+1<s.size()&&(unsigned char)s[i+1]==0xb0){r+=char(0xb0);i++;}else if((unsigned char)s[i]<128)r+=s[i];else throw std::runtime_error("Unsupported planner text character.");}return r;}
double textwidth(const std::string &text,double size,bool bold){
    // Numeric and prose spacing use Adobe core-font metrics, not guessed average widths.
    static const int normal[]={278,278,355,556,556,889,667,191,333,333,389,584,278,333,278,278,556,556,556,556,556,556,556,556,556,556,278,278,584,584,584,556,1015,667,667,722,722,667,611,778,722,278,500,667,556,833,722,778,667,778,722,667,611,722,667,944,667,667,611,278,278,278,469,556,333,556,556,500,556,556,278,556,556,222,222,500,222,833,556,556,556,556,333,500,278,556,500,722,500,500,500,334,260,334,584};
    static const int strong[]={278,333,474,556,556,889,722,238,333,333,389,584,278,333,278,278,556,556,556,556,556,556,556,556,556,556,333,333,584,584,611,611,975,722,722,722,722,667,611,778,722,278,556,722,611,833,722,778,667,778,722,667,611,722,667,944,667,667,611,333,278,333,584,556,333,556,611,556,611,556,333,611,611,278,278,556,278,889,611,611,611,611,389,556,333,611,556,778,556,556,500,389,280,389,584};
    double n=0;for(unsigned char c:winansi(text))n+=c==0xb0?400:(c>=32&&c<=126?(bold?strong:normal)[c-32]:0);return n*size/1000;
}
std::string pdf(const desktop::Sheet &d){
 std::ostringstream body;body.imbue(std::locale::classic());body<<std::fixed<<std::setprecision(5);
 auto color=[&](const std::string &s,bool fill){unsigned r=0,g=0,b=0;std::sscanf(s.c_str(),"#%02x%02x%02x",&r,&g,&b);body<<r/255.<<' '<<g/255.<<' '<<b/255.<<(fill?" rg\n":" RG\n");};
 for(auto item:d.order){
  body<<"q\n";int clip=item.first?d.captions[item.second].clip:d.marks[item.second].clip;
  if(clip>=0){auto b=d.clips[clip];body<<b.x<<' '<<d.page_height-b.y-b.h<<' '<<b.w<<' '<<b.h<<" re W n\n";}
  if(item.first){auto &t=d.captions[item.second];color(t.color,true);double angle=-t.rotation*M_PI/180,co=std::cos(angle),si=std::sin(angle);
   double offset=t.anchor=="middle"?-textwidth(t.text,t.size,t.bold)/2:t.anchor=="end"?-textwidth(t.text,t.size,t.bold):0;
   std::string value;for(char c:winansi(t.text)){if(c=='('||c==')'||c=='\\')value+='\\';value+=c;}
   body<<"BT /F"<<(t.bold?1:0)<<' '<<t.size<<" Tf "<<co<<' '<<si<<' '<<-si<<' '<<co<<' '<<t.point.x+offset*co<<' '<<d.page_height-t.point.y+offset*si<<" Tm ("<<value<<") Tj ET\n";
  }else{auto &m=d.marks[item.second];if(!m.points.empty()){
   if(m.ink.stroke!="none")color(m.ink.stroke,false);if(m.ink.fill!="none")color(m.ink.fill,true);
   body<<m.ink.width<<" w ["<<m.ink.dash<<"] 0 d\n";
   for(size_t i=0;i<m.points.size();i++)body<<m.points[i].x<<' '<<d.page_height-m.points[i].y<<(i?" l\n":" m\n");
   if(m.closed)body<<"h\n";
   body<<(m.ink.fill=="none"?"S":m.ink.stroke=="none"?"f":"B")<<'\n';
  }}body<<"Q\n";
 }
 std::string b=body.str();std::vector<std::string> objects={"<< /Type /Catalog /Pages 2 0 R >>","<< /Type /Pages /Count 1 /Kids [5 0 R] >>","<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica /Encoding /WinAnsiEncoding >>","<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold /Encoding /WinAnsiEncoding >>","<< /Type /Page /Parent 2 0 R /MediaBox [0 0 "+std::to_string(d.page_width)+" "+std::to_string(d.page_height)+"] /Resources << /Font << /F0 3 0 R /F1 4 0 R >> >> /Contents 6 0 R >>","<< /Length "+std::to_string(b.size())+" >>\nstream\n"+b+"endstream"};
 std::ostringstream out;out.imbue(std::locale::classic());out<<"%PDF-1.4\n";std::vector<long long> offsets{0};
 for(size_t i=0;i<objects.size();i++){offsets.push_back((long long)out.tellp());out<<i+1<<" 0 obj\n"<<objects[i]<<"\nendobj\n";}
 auto at=out.tellp();out<<"xref\n0 7\n0000000000 65535 f \n";for(size_t i=1;i<offsets.size();i++)out<<std::setw(10)<<std::setfill('0')<<offsets[i]<<" 00000 n \n";
 out<<"trailer\n<< /Size 7 /Root 1 0 R >>\nstartxref\n"<<at<<"\n%%EOF\n";return out.str();
}
}
extern "C" char *navups_export(const Sight *s,const Reduction *r,size_t n,const FixResult *f,double lat,double lon,int labels,int a4,int format,int centroid,size_t *length,char *err,size_t errn){
 try{
  desktop::Overlay o;
  if(n){if(!s||!r||!f||n<2||n>16)throw std::runtime_error("Invalid UPS sight data.");o=desktop::overlay(std::vector<Sight>(s,s+n),std::vector<Reduction>(r,r+n),*f);}
  o.traditional=true;o.blank=!n;o.sheet_lat=lat;o.sheet_lon=lon;o.longitude_labels=labels;o.a4=a4;o.centroid=centroid;
  if(o.blank){o.lat=lat;o.lon=lon;o.grid_lat=lat;}
  bool visible[]={true,true,true,true};auto data=format?pdf(desktop::make_sheet(o)):desktop::svg(o,visible,1);
  char *out=(char*)std::malloc(data.size()+1);if(!out)throw std::bad_alloc();std::memcpy(out,data.data(),data.size());out[data.size()]=0;*length=data.size();return out;
 }catch(const std::exception &e){std::snprintf(err,errn,"%s",e.what());return nullptr;}
}
