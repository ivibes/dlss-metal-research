#pragma once
// Synthetic test scene for temporal upscalers. All positions and widths below are output pixels.
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <string_view>

namespace wires {
constexpr int W=1920,H=1080,frames=144,discard=24,snap=24,sw=480,sh=72;
constexpr double bg=.8, ink=.025, slope=.065;
constexpr double widths[3]={.75,1.,1.5};
inline bool oneOf(std::string_view v, std::initializer_list<std::string_view> keys) {
    return std::find(keys.begin(),keys.end(),v)!=keys.end();
}
inline float halton(int i, int b) {
    double f=1,r=0;
    while(i>0){ f/=b; r+=f*(i%b); i/=b; }
    return float(r-.5);
}
inline uint16_t halfBits(float v) { return std::bit_cast<uint16_t>(static_cast<_Float16>(v)); }
struct Point {float x,y;};
struct Setup {
    int iw,ih;
    std::string scene,control;
    bool vertical;
    Setup(int w,int h,std::string s,std::string c) :iw(w),ih(h),scene(s),control(c),vertical(s=="pan-x"||s=="object-x") {
        if(!((w==1110&&h==624)||(w==1284&&h==722))) throw std::invalid_argument("unsupported input shape");
        if(!oneOf(scene,{"object","pan","pan-x","object-x","fast","parallax","reverse","still"}))
            throw std::invalid_argument("unsupported scene");
        if(!oneOf(control,{"aligned","legacy","flip-x","flip-y","no-jitter","mv-zero","mv-negate","mv-output","mv-half","mv-twice","phase18","phase32","mv-jitter","mv-dilate","flat-depth","reset-each"}))
            throw std::invalid_argument("unsupported control");
    }
    int length() const { return vertical?H:W; }
    int axis() const { return vertical?W:H; }
    int span() const { return length()-192; }
    Point sample(int i) const {
        int period=control=="phase18"?18:control=="phase32"?32:24;
        return {halton(1+i%period,2),halton(1+i%period,3)};
    }
    // Raster samples are at pixel center + J. The ray at center hits input index center*ratio - .5 - J.
    Point metadata(int i) const {
        auto j=sample(i);
        if(control=="no-jitter") return {0,0};
        return {control=="legacy"||control=="flip-x"?j.x:-j.x,
                control=="legacy"||control=="flip-y"?j.y:-j.y};
    }
    bool object() const { return scene=="object"||scene=="object-x"; }
    double travel(int i) const {
        if(scene=="still") return 0;
        if(scene=="fast") { int t=i%48; return 1.25*(t<24?t:48-t); }
        return .31*(scene=="reverse"?frames-1-i:i);
    }
    double anchor(int b) const {return vertical?144.+b*288.:93.+b*170.;}
    double center(int b,double along,int i) const {
        return anchor(b)+slope*(along-length()*.5)+(b<3&&object()?0:travel(i));
    }
    int closest(double along,double across,int i) const {
        double origin=anchor(0)+slope*(along-length()*.5);
        if(!object()) origin+=travel(i);
        return std::clamp(int(std::round((across-origin)/(anchor(1)-anchor(0)))),0,5);
    }
    // Backward, unjittered vectors in input pixels. Pan uses a fully coherent flow.
    Point flow(int i,bool covered,int band,double distance) const {
        auto delta=i?travel(i-1)-travel(i):travel(0)-travel(1);
        if(object() && band<3) delta=-0.;
        const double step=vertical?double(W)/iw:double(H)/ih;
        if(control=="mv-dilate" && distance<widths[band%3]*.5+step) covered=true;
        if(!covered && object()) delta=0.;
        if(!covered && scene=="parallax") delta*=.4;
        if(control=="mv-zero") delta=0;
        if(control=="mv-negate") delta*=-1;
        if(control=="mv-half") delta*=.5;
        if(control=="mv-twice") delta*=2;
        double v=control=="mv-output"?delta:delta/step;
        Point p=vertical?Point{float(v),0}:Point{0,float(v)};
        if(control=="mv-jitter"&&i>0){
            auto now=sample(i), prev=sample(i-1);
            p.x+=now.x-prev.x; p.y+=now.y-prev.y;
        }
        return p;
    }
    void fill(int i,uint16_t* rgb,uint16_t* mv,float* depth) const {
        const auto j=sample(i);
        const auto white=halfBits(float(bg)), dark=halfBits(float(ink)), one=halfBits(1);
        const double d=travel(i);
        const double origin=anchor(0)+(object()?0:d), spacing=anchor(1)-anchor(0);
        const double dilate=control=="mv-dilate"?(vertical?double(W)/iw:double(H)/ih):0.;
        const bool flat=control=="flat-depth";
        uint16_t vector[6][2][2];
        for(int b=0;b<6;++b) for(int t=0;t<2;++t) {
            auto p=flow(i,t,b,t?0.:9999.);
            vector[b][t][0]=halfBits(p.x);vector[b][t][1]=halfBits(p.y);
        }
        for (int y=0;y<ih;y++) {
            const double Y=(y+.5+j.y)*H/ih;
            for (int x=0;x<iw;x++) {
                const double X=(x+.5+j.x)*W/iw;
                const double shift=slope*((vertical?Y:X)-length()*.5);
                const double across=vertical?X:Y;
                const int b=std::clamp(int(std::round((across-origin-shift)/spacing)),0,5);
                const double distance=std::abs(across-(anchor(b)+shift+(b<3&&object()?0:d)));
                const bool on=distance<widths[b%3]*.5;
                const auto v=vector[b][distance<widths[b%3]*.5+dilate];
                const size_t at=size_t(y)*iw+x;
                rgb[4*at]=rgb[4*at+1]=rgb[4*at+2]=on?dark:white;
                rgb[4*at+3]=one;
                mv[2*at]=v[0]; mv[2*at+1]=v[1];
                depth[at]=on&&!flat?.65f:.2f;
            }
        }
    }
    size_t index(int along,int across) const {
        return vertical?size_t(along)*W+across:size_t(across)*W+along;
    }
    int cropTop(int b) const {
        return int(std::round(anchor(b)+(object()&&b<3?0:travel(132)))) - sh/2;
    }
};
// Exact mean coverage of a tilted rectangle across a unit pixel, integrated along the scan direction.
inline double rampPrimitive(double x) {
    if (x<=0) return 0;
    if (x>=1) return x-.5;
    return x*x*.5;
}
inline double integrated(double x) {
    return (rampPrimitive(x+.5*slope)-rampPrimitive(x-.5*slope))/slope;
}
inline double coverage(double center,int y,double width) {
    const double x=center-y;
    return std::clamp(integrated(x+width*.5)-integrated(x-width*.5),0.,1.);
}
inline double ideal(double center,int y,double width) {return bg-(bg-ink)*coverage(center,y,width);}
// A moving analytic wire has constant coverage in each column. Compare
// consecutive frames after recentering each cross-section on the same wire.
struct History {
    std::array<double,W> width{};
    std::array<bool,W> gap{};
    int frame=-1;
};
struct Row {
    int n=0,g55=0,g60=0,g65=0;
    double absErr=0,bleed=0,peak=0,coverageSum=0;
    double widthChange=0;
    int gapChanges=0;
    void record(const Setup& s,int band,int i,const uint8_t* rgba, History* prior=nullptr) {
        const double width=widths[band%3];
        for(int a=96;a<s.length()-96;++a){
            const double c=s.center(band,a+.5,i);
            int m=int(std::floor(c)),low=255;
            double measured=0;
            for(int y=m-4;y<=m+4;y++){
                const int v=rgba[4*s.index(a,y)];
                if(std::abs(y-m)<=2)low=std::min(low,v);
                const auto target=ideal(c,y,width);
                const double error=std::abs(v/255.-target);
                absErr+=error;
                if(std::abs((y+.5)-c)>1.5) bleed+=error;
                measured+=(bg-v/255.)/(bg-ink);
            }
            coverageSum+=measured;
            if(prior) {
                if(prior->frame>=0 && prior->frame==i-1) {
                    widthChange+=std::abs(measured-prior->width[a]);
                    gapChanges+=((low>153)!=prior->gap[a]);
                }
                prior->width[a]=measured;
                prior->gap[a]=low>153;
            }
            ++n; g55+=low>140;g60+=low>153;g65+=low>165;
            peak+=bg-low/255.;
        }
        if(prior) prior->frame=i;
    }
    void write(FILE* file,int i,int b,double latency) const {
        fprintf(file,"%d,%d,%d,%d,%d,%d,%.9f,%.9f,%.9f,%.9f,%.6f,%.9f,%d\n",
            i,b,n,g55,g60,g65,absErr/(9*n),bleed/n,peak/n,coverageSum/n,latency,
            widthChange/n,gapChanges);
    }
};
}
