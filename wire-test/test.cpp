// This executable has no graphics API dependency.
#include "wires.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
using namespace wires;
namespace fs=std::filesystem;
static void check() {
    static_assert(std::endian::native==std::endian::little);
    assert(halfBits(1)==0x3c00 && halfBits(-1)==0xbc00);
    for(auto w:widths) for(int phase=-500;phase<500;++phase) {
        const double c=10.+.001*phase;
        double total=0;
        for(int y=0;y<20;y++) total+=coverage(c,y,w);
        assert(std::abs(total-w)<1.e-11);
    }
    for(int quality:{0,1})for(auto scene:{"object","object-x","pan","pan-x","reverse","fast","parallax","still"}) {
        Setup a(quality?1284:1110,quality?722:624,scene,"aligned");
        for(int i=0;i<frames;i++) {
            auto j=a.sample(i), m=a.metadata(i);
            assert(j.x==-m.x && j.y==-m.y);
            for(int b=0;b<6;b++){
                for(int x:{96,a.length()-97}){
                    auto c=a.center(b,x+.5,i);
                    assert(c>=5&&c<a.axis()-5);
                    auto v=a.flow(i,true,b,0);
                    if(i)assert(std::abs(c+(a.vertical?v.x*W/a.iw:v.y*H/a.ih)-a.center(b,x+.5,i-1))<1.e-5);
                }
                if(i>=frames-snap){
                    auto y=a.cropTop(b);
                    assert(y>=0&&y+sh<=a.axis());
                    for(int sign:{-1,1}) {
                        auto c=a.center(b,a.length()*.5+sign*sw*.5,i);
                        assert(c-y>=2&&c-y<sh-2);
                    }
                }
            }
        }
    }
    Setup a(1110,624,"object","aligned"), o(1110,624,"object","legacy");
    const int n=a.iw*a.ih;
    std::vector<uint16_t> c(4*n),m(2*n),d(4*n),v(2*n);
    std::vector<float> z(n),q(n);
    for(int i:{0,23,24,71,143}) {
        a.fill(i,c.data(),m.data(),z.data()); o.fill(i,d.data(),v.data(),q.data());
        assert(c==d&&m==v&&z==q);
        auto s=o.sample(i);
        for(int y=0;y<o.ih;++y)for(int x=0;x<o.iw;++x){
             double X=(x+.5+s.x)*W/o.iw, Y=(y+.5+s.y)*H/o.ih;
             int b=std::clamp((int)std::round((Y-93-.065*(X-W/2))/170),0,5);
             double dy=b<3?0:.31;
             bool on=std::abs(Y-(93+b*170+.065*(X-W/2)+dy*i))<widths[b%3]*.5;
             size_t at=y*o.iw+x;
             assert(c[4*at]==halfBits(on?.025f:.8f)&&m[2*at+1]==halfBits(on?-dy*o.ih/H:0));
             assert(z[at]==(on?.65f:.2f));
        }
    }
    std::vector<uint8_t> pixels(W*H*4,204);
    for(int x=0;x<W;++x){
        const auto p=a.center(4,x+.5,52);
        for(int y=int(p)-4;y<=int(p)+4;++y)pixels[4*(y*W+x)]=uint8_t(std::round(255*ideal(p,y,1)));
    }
    History prev;
    Row r;r.record(a,4,52,pixels.data(),&prev);
    assert(r.n==1728&&r.g55==0&&r.g60==0&&r.g65==0&&r.absErr/(r.n*9)<.0006);
    std::fill(pixels.begin(),pixels.end(),204);
    assert(r.gapChanges==0 && r.widthChange==0);
    for(int x=0;x<W;++x){
        const auto p=a.center(4,x+.5,53);
        for(int y=int(p)-4;y<=int(p)+4;++y)pixels[4*(y*W+x)]=uint8_t(std::round(255*ideal(p,y,1)));
    }
    Row following;following.record(a,4,53,pixels.data(),&prev);
    assert(following.gapChanges==0 && following.widthChange/following.n<.01);
    std::fill(pixels.begin(),pixels.end(),204);
    Row r2;r2.record(a,4,54,pixels.data(),&prev);assert(r2.g60==r2.n);
    assert(r2.gapChanges==r2.n && std::abs(r2.widthChange/r2.n-1)<.01);
    Row again;again.record(a,4,55,pixels.data(),&prev);assert(again.gapChanges==0&&again.widthChange==0);
    puts("PASS moving analytic wire, disappearance and stable absence over adjacent pairs");
    puts("PASS pixel coverage, camera/object vectors, 8 scenes, 2 scales, crops, signs, old input parity and scoring");
}
int main(int argc,char**argv){
    if(argc==1){check();return 0;}
    if(argc!=7||std::string(argv[1])!="--export"){
        fprintf(stderr,"Usage: fixture-test --export balanced|quality scene control frame-count new-directory\n");return 2;}
    const std::string mode=argv[2];
    if(!oneOf(mode,{"balanced","quality"}))return 2;
    Setup s(mode=="quality"?1284:1110,mode=="quality"?722:624,argv[3],argv[4]);
    int n=std::stoi(argv[5]);
    if(n<1||n>frames)return 2;
    fs::path path=argv[6];
    if(!fs::create_directory(path))return 3;
    std::ofstream meta(path/"frames.csv");
    meta<<"frame,iw,ih,ow,oh,jitter_x,jitter_y,mv_scale_x,mv_scale_y,depth_reversed,pre_exposure,reset\n";
    meta.precision(10);
    size_t count=(size_t)s.iw*s.ih;
    std::vector<uint16_t> color(count*4),motion(count*2);std::vector<float> depth(count);
    for(int i=0;i<n;++i) {
        auto j=s.metadata(i); s.fill(i,color.data(),motion.data(),depth.data());
        auto write=[&](const auto& data,const char* ext) {
            std::ofstream o(path/(std::to_string(i)+ext),std::ios::binary);
            o.write((const char*)data.data(),data.size()*sizeof(data[0]));o.close();
            if(!o)throw std::runtime_error("failed writing fixture file");
        };
        write(color,".rgba16f"); write(motion,".rg16f"); write(depth,".r32f");
        meta<<i<<','<<s.iw<<','<<s.ih<<','<<W<<','<<H<<','<<j.x<<','<<j.y<<",1,1,1,1,"<<(i==0||s.control=="reset-each")<<'\n';
    }
    meta.close();return meta?0:4;
}
