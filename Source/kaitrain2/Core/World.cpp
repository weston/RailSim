#include "Geometry.h"
#include "Corridor.h"
#include "Company.h"
#include <algorithm>

namespace rail {
namespace {
struct Noise {
    uint32_t seed;
    double operator()(){seed=seed*1664525u+1013904223u;return double(seed>>8)/16777216.;}
};
void house(Model& m,V o,double scale,int style){
    auto at=[&](double x,double y,double z){return o+V{x,y,z}*scale;};
    m.box(style?Plaster:Tile,at(0,0,3),V{9,6,6}*scale);
    for(int side:{-1,1}){
        m.quad(style?Roof:Iron,at(-5.3,0,8),at(-5.3,side*3.91,5.86),at(5.3,side*3.91,5.86),at(5.3,0,8));
        m.beam(Zinc,at(-5.32,side*3.9,5.86),at(5.32,side*3.9,5.86),.14,.17);
        for(int level:{0,1})for(int i=-1;i<=1;i++){
            V p=at(i*2.68,side*3.021,level*2.94+1.65);
            m.box(Seal,p,V{1.97,.06,1.61}*scale);
            m.box(Silver,p+V{0,side*.04,0},V{.067,.04,1.61}*scale);
            m.box(Timber,p+V{0,side*.12,.86}*scale,V{2.32,.43,.09}*scale);
        }
        for(int i=0;i<12;i++)m.box(Plaster,at(side*4.49,0,6.08+i*.158),V{.025,5.93-i*.49,.16}*scale);
    }
    m.tube(Iron,at(-5.31,0,8.03),at(5.31,0,8.03),.14,7);
}
void sugi(Model& m,V p,double h,Noise& rng){
    m.tube(Timber,p,p+V{0,0,h*.85},h*.012,7);
    double spread=h*(.14+rng()*.098);
    double phase=rng()*pi;
    for(int i=0;i<86;i++){
        double t=i/86.,angle=phase+i*2.39996;
        double r=spread*(.29+.9*(1-t))*(.78+.41*rng());
        V trunk=p+V{0,0,h*(.142+t*.813)};
        V tip=trunk+V{r*std::cos(angle),r*std::sin(angle),r*(.65*t-.27+rng()*.44)};
        V lateral=V{-std::sin(angle),std::cos(angle),i%2?.55:-.53}*(r*.545);
        m.quad(Needles,trunk-lateral,trunk+lateral,tip+lateral,tip-lateral);
        auto& data=m.meshes[Needles].vertices;
        size_t start=data.size()-4;
        bool variant=i%3==0;
        for(int k=0;k<4;k++) {
            data[start+k].u=(variant?.618f:.286f)+((k==1||k==2)?.34f:0.f);
            data[start+k].v=(variant?.837f:.779f)-(k>=2?.389f:0.f);
        }
    }
}
// Crowns are arranged in whorls around the branch forks. Keep the
// trunk and ground detail in local coordinates for streaming precision.
void broadleaf(Model& m,V bottom,double h,Noise& rng) {
    double phase=rng()*2*pi;
    const double r=h*(.258+rng()*.109);
    const V stem=bottom+V{h*(rng()-.5)*.08,h*(rng()-.5)*.08,h*.47};
    m.tube(Timber,bottom,stem,h*.021,8);
    m.tube(Timber,stem,stem+V{.15,-.02,h*.345},h*.013,6);
    auto spray=[&](V tip,double scale,int n){
        for(int k=0;k<n;k++){
            double a=phase+(k*2.39996),t=(k+.5)/n;
            double rad=scale*(.79+.24*rng())*std::sqrt(1.-(2*t-1)*(2*t-1));
            V axis{std::cos(a),std::sin(a),0};
            V centre=tip+axis*rad+V{0,0,(t-.5)*scale*1.81};
            double extent=scale*(.36+.17*rng());
            V edge=V{-axis.y,axis.x,rng()*.76-.38}*extent;
            V up=(axis*(.38+.44*rng())+V{0,0,.36+.51*rng()})*extent;
            m.decal(Crown,centre+up-edge,centre-up-edge,centre-up+edge,centre+up+edge,0.,0.,1.,1.);
        }
    };
    for(int i=0;i<10;i++){
        double theta=phase+2.39996*i;
        V along{std::cos(theta),std::sin(theta),0};
        const double by=i*.094;
        V fork=stem+V{0,0,h*(by*.27-.087)};
        V joint=fork+along*(r*(.37-.18*by))+V{0,0,h*.126};
        V tip=joint+along*(r*(.42-.24*by))+V{0,0,h*(.023+by*.128)};
        m.tube(Timber,fork,joint,h*(.011-.004*by),5);
        m.tube(Timber,joint,tip,h*.006,5);
        spray(tip,(.55+rng()*.286)*r,14);
    }
    spray(stem+V{0,0,h*.398},r*.527,17);
}

void meadow(Model& m,V p,double h,double angle){
    // UVs refer to whole clumps in the bottom strip of the grass scan.
    for(int j=0;j<2;j++){
        double theta=angle+j*1.432;
        V side=V{std::cos(theta),std::sin(theta),0}*h*(j?1.18:.98);
        V tip=p+V{.085,.012,h};
        if(j)m.decal(Meadow,tip-side,p-side,p+side,tip+side,.227,.762,.477,.893);
        else m.decal(Meadow,tip-side,p-side,p+side,tip+side,.56,.755,.779,.864);
    }
}
void verge(Model& m,const Corridor& path,double start,int sign,double pad,Noise& rng){
    for(int k=0;k<245;k++){
        double s=start+rng()*160;
        const auto f=path.roadside(s);
        double y=5.05+5.9*rng();
        double height=.18+.45*rng()+.18*std::sin(s*.16+y*.36);
        meadow(m,f.point({0,sign*(pad+y),-.97}),height,rng()*pi);
    }
    // The fence and low foundation break up the long ballast shoulder.
    for(int k=0;k<40;k++){
        auto a=path.roadside(start+4*k),b=path.roadside(start+4*k+4);
        const double y=sign*(pad+5.17);
        m.beam(Concrete,a.point({0,y,-.9}),b.point({0,y,-.9}),.24,.33);
        m.beam(Zinc,a.point({0,y,-.88}),a.point({0,y,.47}),.058,.057);
        for(double z:{.397,.032,-.397})m.beam(Iron,a.point({0,y,z}),b.point({0,y,z}),.032,.031);
    }
}


// Clipped hedges on two shallow terraces. A maintenance track, concrete
// flumes and frost fans break up the blocks along the Shizuoka approach.
void teaPlot(Model& m,const Corridor& line,double start,int sign,double pad,int block,int field){
    auto a=line.roadside(start),b=line.roadside(start+8);
    auto edge=[&](double y){return sign*(pad+y);};
    auto bed=[&](Surface s,double y1,double y2,double z){
        if(sign>0)m.quad(s,a.point({0,edge(y1),z}),b.point({0,edge(y1),z}),
            b.point({0,edge(y2),z}),a.point({0,edge(y2),z}));
        else m.quad(s,b.point({0,edge(y1),z}),a.point({0,edge(y1),z}),
            a.point({0,edge(y2),z}),b.point({0,edge(y2),z}));
    };
    bed(Furrow,11,42,-.79);bed(Furrow,47,78,-.81);
    bed(Concrete,43.5,46.6,-.7);
    for(double y:{10.8,42.,43.,47.1,78.}){
        m.beam(Concrete,a.point({0,edge(y),-.77}),b.point({0,edge(y),-.77}),.165,.43);
    }
    bed(Water,42.,43.,-.82);
    Noise crop{uint32_t(start*2+sign+3701)};
    for(int k=0;k<4;k++){
        if((block*4+k+field*3+4)%40==0)continue;
        auto f=line.roadside(start+1.+2*k);
        std::array<V,12> normal,rim;
        for(int i=0;i<12;i++){
            double t=-.36*pi+i*(1.72*pi/11.);
            rim[i]=f.forward*(.83*std::cos(t))+f.up*(.53*std::sin(t));
            normal[i]=(f.forward*(.53*std::cos(t))+f.up*(.83*std::sin(t))).unit();
        }
        for(int bank=0;bank<2;bank++){
            double from=(bank?47.5:11.14)+.41*crop(),to=(bank?77.73:41.68)-.27*crop();
            const double h=.111*std::sin(.011*start+bank*.7+sign)+.055*crop();
            std::array<V,12> prev{},row;
            uint32_t previousRing=0;
            // Follow the crown of the bed and turn the leaves over the ends.
            for(int j=0;j<=6;j++){
                static constexpr double samples[]={0,.009,.25,.51,.74,.991,1};
                double t=sign>0?samples[j]:1.-samples[j],y=to+(from-to)*t;
                const bool end=!j||j==6;
                V centre=f.point({.24*std::sin(y*.16),edge(y),-.30+h+.06*std::sin(y*.24+start*.048)
                                   +.039*crop()-(end?.115:0.)});
                for(int i=0;i<12;i++)row[i]=centre+rim[i]*((end?.69:.92)+crop()*.102);
                if(!line.course.empty()){
                    // Short rides can reveal several terraces at once. Tea
                    // samples its colour in world space, so neighbouring
                    // faces can share every position and normal on the rim.
                    auto& leaves=m.meshes[Tea];
                    auto ring=uint32_t(leaves.vertices.size());
                    for(uint32_t i=0;i<12;++i){
                        const auto v=row[i],n=normal[i];
                        leaves.vertices.push_back({float(v.x),float(v.y),float(v.z),
                            float(n.x),float(n.y),float(n.z),float(i)/11,float(t)});
                    }
                    if(j)for(uint32_t i=0;i<11;++i){
                        auto a=previousRing+i,b=ring+i;
                        leaves.indices.insert(leaves.indices.end(),{a,a+1,b+1,a,b+1,b});
                    }
                    // The flat, separately shaded caps follow this ring.
                    previousRing=ring;
                }else if(j)for(int i=0;i<11;i++){
                    auto u=normal[i],v=normal[i+1];
                    m.smooth(Tea,prev[i],prev[i+1],row[i+1],row[i],u,v,v,u);
                }
                if(end)for(int i=0;i<5;i++){
                    if(j)m.quad(Tea,row[i],row[i+1],row[10-i],row[11-i]);
                    else m.quad(Tea,row[11-i],row[10-i],row[i+1],row[i]);
                }
                prev=row;
            }
        }
    }
    if(block==((field*3+sign*9+46)%20)){
        V base=a.point({0,edge(46.86),-.9}),top=base+V{0,0,6.91};
        m.tube(Zinc,base,top,.098,9);
        m.tube(Concrete,base,base+V{0,0,.73},.19,10);
        m.box(Plaster,base+V{0,0,1.32},{.29,.33,.39});
        m.tube(Silver,top-a.left*.32,top+a.left*.35,.182,14);
        for(int i=0;i<3;i++){
            const double t=2*pi*i/3+.51*field;
            V blade=top+a.left*.36;
            m.beam(Iron,blade,blade+a.forward*std::cos(t)*.74+a.up*std::sin(t)*.74,.051,.12);
        }
    }
}

// A single irrigation system follows both sides of the embankment.
// The fields change crop in groups. Irrigation ditches, exposed water,
// raised bunds and the service lane interrupt the repeating ground cover.
void paddies(Model& m,Frame a,Frame b,int side,double pad,int section,int index,int seed){
    auto edge=[&](double y){return side*(pad+y);};
    auto strip=[&](Surface mat,double left,double right,double z,double end){
        m.quad(mat,a.point({0,edge(left),z}),b.point({0,edge(left),z}),
           b.point({0,edge(right),end}),a.point({0,edge(right),end}));
    };
    auto beam=[&](Surface mat,double y,double z,double w,double h){
        m.beam(mat,a.point({0,edge(y),z}),b.point({0,edge(y),z}),w,h);
    };
    const int cycle=(section*7+seed*3+side*17+index/5+7890)%6;
    bool flood=cycle==0||cycle==3,flower=cycle==2;
    strip(Grass,8.5,10.,-.931,-.652);
    strip(Grass,10.,10.48,-.652,-.89);
    strip(Water,10.37,11.67,-.848,-.848);
    beam(Concrete,10.41,-.758,.128,.317);
    beam(Concrete,11.62,-.758,.179,.317);
    strip(Grass,11.65,12.,-.69,-.773);
    strip(flood?Water:Field,12.,37.4,-.812,-.812);
    strip(Grass,37.4,38.5,-.723,-.953);
    beam(Grass,37.45,-.82,.47,.28);
    // Cross paths at irrigation gates with a short slab bridge.
    if(index%5==0){
        m.beam(Grass,a.point({0,edge(11.66),-.773}),a.point({0,edge(37.94),-.773}),1.034,.22);
        for(double d:{11.25,37.8}){
            auto q=a.point({0,edge(d),-.88});
            m.tube(Iron,q,q+V{0,0,.95},.056,7);
            m.tube(Rust,q+V{0,0,.88},q+V{0,0,.96},.071,7);
        }
        m.beam(Concrete,a.point({0,edge(9.85),-.629}),a.point({0,edge(11.95),-.629}),1.08,.138);
    }
    if(index%5==4){
        m.beam(Concrete,b.point({-.47,edge(11.67),-.85}),b.point({-.47,edge(37.5),-.85}),.092,.24);
    }
    for(int k=0;k<33;k++){
        double y=12.29+k*.771;
        double z=flood?-.746:flower?-.32:-.455;
        Surface grass=flower?Field:SunLeaf;
        double width=flood?.042:.219;
        strip(grass,y-width,-.06+y,-.774,z);
        strip(Field,-.06+y,y+width,z,-.77);
    }
    strip(Grass,40.,41.4,-.924,-.707);
    strip(Concrete,41.4,44.67,-.707,-.707);
    strip(Grass,44.67,46.1,-.707,-.946);
    for(double y:{41.35,44.69})beam(Iron,y,-.738,.17,.065);
    if(index%4==0){
        V base=a.point({0,edge(45.1),-.81});
        m.tube(Zinc,base,base+V{0,0,8.13},.129,9);
        m.beam(Iron,base+V{0,-.924,7.69},base+V{0,.924,7.69},.08,.13);
        for(double dy:{-.8,0.,.8}){
            V bottom=base+V{0,dy,7.72};
            m.tube(Linen,bottom,bottom+V{0,0,.184},.081,6);
        }
    }
    for(double dy:{-.8,0.,.8}){
        auto pole=[&](int k){return V{0,edge(45.1)+dy,7.12-.52*std::sin(pi*(k%4)/4.)};};
        m.beam(Iron,a.point(pole(index)),b.point(pole(index+1)),.02,.021);
    }
}


void catenary(Model& m,double s,const Corridor* line) {
    Frame f=track(s,line);
    for(double side:{-5.1,9.6}) {
        V foot=f.point({0,side,-.52});
        m.beam(Zinc,foot,foot+V{0,0,8.7},.22,.25);
        m.box(Concrete,foot+V{0,0,.45},{.73,.73,1.3});
    }
    for(double z:{7.35,7.99})m.beam(Iron,f.point({0,-5.32,z}),f.point({0,9.83,z}),.22,.093);
    for(int i=0;i<21;i++){
        double a=-5.1+i*.7;
        m.beam(Alloy,f.point({0,a,i%2?7.99:7.35}),f.point({0,a+.7,i%2?7.35:7.99}),.053,.061);
    }
    m.beam(Iron,f.point({0,-1.,7.39}),f.point({0,-1.,5.48}),.085,.085);
    m.tube(Iron,f.point({0,-1.,5.48}),f.point({0,0,5.3}),.027,6);
    for(int i=0;i<6;i++)m.tube(Linen,f.point({0,0,6.6+i*.094}),f.point({0,0,6.66+i*.094}),.116,8);
    auto cable=[](double x){return 6.64-.53*std::sin(pi*x/40.);};
    for(int i=0;i<40;i+=5){
        auto a=track(s+i,line),b=track(s+i+5,line);
        m.beam(Iron,a.point({0,0,cable(i)}),b.point({0,0,cable(i+5)}),.024,.024);
        m.beam(Iron,a.point({0,0,5.3}),b.point({0,0,5.3}),.031,.024);
        m.beam(Iron,a.point({0,0,5.3}),a.point({0,0,cable(i)}),.016,.016);
    }
}
}
Model buildStation(){
    Model m;
    m.box(Concrete,{-48,5.46,.46},{124,7.32,1.59});
    for(int i=0;i<62;i++){
        double x=13.-2*i;
        m.box(Paving,{x,2.077,1.26},{1.99,.54,.025});
        m.box(Yellow,{x,2.61,1.271},{1.992,.38,.03});
        for(int line=0;line<4;line++)m.box(Yellow,{x,2.485+.085*line,1.291},{1.97,.038,.013});
        m.box(Shell,{x,3.05,1.266},{2,.094,.024});
        m.box(Iron,{x,1.786,1.17},{1.993,.052,.073});
        m.box(Alloy,{x,8.8,1.82},{.06,.06,1.27});
    }
    for(int i=0;i<4;++i)m.tube(Iron,{-110,8.8,1.57+i*.29},{14,8.8,1.57+i*.29},.029);
    m.box(Zinc,{-52,5.46,5.88},{113,8.77,.18});
    for(double y:{1.1,9.81}){
        m.box(Blue,{-52,y,5.83},{113,.146,.39});
        m.box(Shell,{-52,y,5.724},{113,.152,.055});
    }
    for(int i=0;i<113;++i)m.box(Alloy,{4.-i,5.45,5.775},{.033,8.64,.047});
    for(double y:{2.72,4.69,8.1}) {
        m.box(Iron,{-52,y,5.55},{112,.18,.25});
        for(int i=0;i<28;i++)m.box(Light,{2.-4*i,y,5.409},{2.44,.112,.042});
    }
    for(int i=0;i<14;i++){
        double x=-1.-8*i;
        m.box(Zinc,{x,6.38,3.41},{.34,.42,4.26});
        m.box(Iron,{x,6.38,1.53},{.45,.55,.53});
        m.box(Alloy,{x,5.46,5.36},{.256,8.54,.235});
        for(int sign:{-1,1})m.beam(Zinc,{x,6.38,4.15},{x,6.38+sign*2.21,5.36},.164,.18);
        if(i%2==0){
            for(double y:{3.39,5.2})m.box(Iron,{x,y,5.07},{.052,.052,.71});
            m.box(Seal,{x,4.29,4.49},{.128,2.27,.64});
            for(double side:{-1.,1.}){
                double u=x+side*.066,y=4.29;
                m.quad(Board,{u,y+side*1.11,4.80},{u,y-side*1.11,4.80},{u,y-side*1.11,4.18},{u,y+side*1.11,4.18});
                auto& v=m.meshes[Board].vertices;
                v[v.size()-4].u=v[v.size()-1].u=1;
                v[v.size()-3].u=v[v.size()-2].u=0;
                v[v.size()-2].v=v[v.size()-1].v=1;
            }
        }
        if(i%2){
            for(int j=0;j<5;++j)m.box(Oak,{x,7.56+j*.096,1.73},{3.22,.075,.058});
            for(double dx:{-1.,1.})m.box(Iron,{x+dx,7.75,1.5},{.13,.46,.45});
        }
    }
    // Three-bay rolling stock maintenance hall with open truss work and travelling crane.
    m.box(Concrete,{-54,-22,-.18},{124,29,.3});
    for(double y:{-12.,-21.,-30.}){
        for(double delta:{-.75,.75})m.box(Alloy,{-54,y+delta,.012},{121,.082,.12});
        m.box(Yellow,{-57,y+2.13,.002},{116,.116,.01});
        for(int i=0;i<10;++i) {
            double x=-102.+i*10;
            m.box(Iron,{x,y+4.5,5.5},{.37,.32,11.});
            m.beam(Alloy,{x,y-4.53,10.92},{x,y,12.36},.28,.28);
            m.beam(Alloy,{x,y+4.53,10.92},{x,y,12.36},.28,.28);
            m.box(Light,{x,y,10.61},{.16,4.29,.12});
        }
        for(int sign:{-1,1}){
            m.quad(Zinc,{-103,y,12.39},{-5,y,12.39},{-5,y+sign*4.6,10.93},{-103,y+sign*4.6,10.93});
            m.box(Blue,{-5,y+sign*3.96,5.49},{.2,1.06,10.93});
        }
        m.box(Alloy,{-5,y,9.38},{.15,7.,3.15});
        for(int j=0;j<14;j++)m.box(Iron,{-4.9,y,7.95+j*.21},{.052,7.,.017});
    }
    m.box(Zinc,{-54,-7.59,2.23},{98,.12,4.46});
    m.box(Zinc,{-54,-7.59,9.01},{98,.12,3.88});
    m.box(Glazing,{-54,-7.61,5.75},{98,.052,2.62});
    m.box(Blue,{-54,-7.48,3.37},{98,.136,.57});
    for(int i=0;i<=98;i++)m.box(Alloy,{-5.-i,-7.49,5.44},{.095,.097,10.9});
    m.box(Yellow,{-17,-21,8.08},{.69,25,.94});
    m.box(Iron,{-17,-13,7.35},{1.06,1.68,.61});
    m.tube(Iron,{-17,-13,7.3},{-17,-13,3.2},.047);
    // Apron edge markings, guide rails and lift posts make the open maintenance bays readable.
    for(double y:{-12.,-21.,-30.}){
        for(int side:{-1,1}){
            for(int k=0;k<13;k++) {
                double x=-9.-k*7.;
                m.box(Yellow,{x,y+side*2.71,1.57},{.46,.42,3.26});
                m.box(Seal,{x,y+side*2.71,1.79},{.48,.45,.51});
                m.box(Iron,{x,y+side*2.21,1.68},{.47,1.04,.21});
            }
            m.box(Blue,{-54,y+side*3.89,8.3},{97,.31,.52});
        }
    }
    for(double s:{-118.,1287.}){
        auto f=track(s);
        for(double y:{-.75,.75}){
            m.beam(Rust,f.point({-1,y,0}),f.point({0,y,1.13}),.21,.22);
            m.beam(Rust,f.point({1,y,0}),f.point({0,y,1.13}),.21,.22);
        }
        m.beam(RedLight,f.point({0,-1.4,1.1}),f.point({0,1.4,1.1}),.14,.21);
    }
    return m;
}
namespace {
Frame parallel(double s,double offset,const Corridor* path=nullptr){
    if(path){
        auto f=track(s,path);
        if(offset&&path->openSpacing<12.)return path->otherTrack(s,f);
        f.origin=f.point({0,offset,0});
        return f;
    }
    auto f=track(s);f.origin.y+=offset;return f;
}
void railway(Model& m,double start,int span,double offset,const Corridor* path=nullptr,bool instanceTies=false){
    auto line=[&](double d){return parallel(d,offset,path);};
    const auto cell=path?path->section(int(start/160)):Survey{};
    const int overhead=cell.structure;
    for(int i=0;i<span;i+=4) {
        double s=start+i;
        Frame a=line(s),b=line(s+4);
        auto strip=[&](Surface mat,double y1,double z1,double y2,double z2){
            m.quad(mat,a.point({0,y1,z1}),b.point({0,y1,z1}),b.point({0,y2,z2}),a.point({0,y2,z2}));
        };
        // Roadbed UVs are in metres. Let the shader align grime and
        // occlusion with every sleeper without extra shadow geometry.
        auto shoulder=[&](double y,double z,double w,double h){
            m.decal(Roadbed,a.point({0,y,z}),b.point({0,y,z}),b.point({0,w,h}),a.point({0,w,h}),y,i,w,i+4);
        };
        if(slab(cell.bed)||cell.bed==Bed::Direct)foundationStrip(m,a,b,cell.bed);
        else{
            shoulder(-1.53,-.238,1.53,-.238);
            for(int sign:{-1,1}){
                shoulder(sign*1.53,-.238,sign*1.89,-.294);
                shoulder(sign*1.89,-.294,sign*3.38,-.91);
                if(!offset && !path)strip(Grass,sign*3.38,-.91,sign*110.,-1.06);
            }
        }
        for(int sign:{-1,1})railHead(m,a,b,sign*.75);
        if(cell.bed==Bed::DualGauge)railHead(m,a,b,offset?-innerRail:innerRail);
        if(cell.contact!=Contact::Legacy||overhead==2||overhead==inlandSea||overhead==doubleDeck||
           (path&&(path->wetland||(path->provingGround&&s<40))))continue;
        if(i%40==0){
            if(!offset)catenary(m,s,path);
            else{
                m.beam(Zinc,a.point({0,7.15,-1.15}),a.point({0,7.15,7.55}),.24,.24);
                m.beam(Iron,a.point({0,7.15,7.12}),a.point({0,-.72,7.12}),.16,.2);
                m.beam(Alloy,a.point({0,7.15,6.05}),a.point({0,3.3,7.12}),.11,.15);
                m.beam(Zinc,a.point({0,-.52,7.12}),a.point({0,-.52,5.57}),.08,.08);
                m.beam(Iron,a.point({0,-.52,5.57}),a.point({0,0,5.3}),.04,.04);
                for(int k=0;k<5;k++){
                    V q=a.point({0,-.52,6.24+k*.1});
                    m.tube(Linen,q,q+V{0,0,.06},.11,8);
                }
            }
        }
        if(offset){
            double wire=6.64-.53*std::sin(pi*(i%40)/40.);
            double next=6.64-.53*std::sin(pi*((i+4)%40)/40.);
            m.beam(Iron,a.point({0,0,5.3}),b.point({0,0,5.3}),.031,.024);
            m.beam(Iron,a.point({0,0,wire}),b.point({0,0,next}),.024,.024);
            m.beam(Iron,a.point({0,0,wire}),a.point({0,0,5.3}),.016,.016);
        }
    }
    if(!instanceTies){
        const bool panels=path&&path->panels;
        const double pitch=panels?.625:tieSpacing;
        for(int i=0;i<int(span/pitch);i++){
            auto f=line(start+pitch*(i+(panels?.5:0.)));
            supportTie(m,seatFrame(f,offset!=0.,cell.bed),cell.bed);
        }
        if(slab(cell.bed))for(int i=0;i<span;i+=5)
            trackPanel(m,line(start+i+2.5),cell.bed==Bed::FrameSlab);
    }
}
}
Model buildServiceSection(int index,int section){
    Model m;
    double offset=serviceOffset(index);
    bool last=section==lineSections-1;
    railway(m,-120+360*section,last?332:360,offset);
    if(!section || last){
        buildPlatform(m,last?endOfLine:0.,offset,last?Hinode:Midori);
        double s=last?1287.:-116.;
        Frame f=parallel(s,offset);
        for(double y:{-.75,.75})for(double x:{-1.,1.})
            m.beam(Rust,f.point({x,y,0}),f.point({0,y,1.13}),.21,.22);
        m.beam(RedLight,f.point({0,-1.4,1.1}),f.point({0,1.4,1.1}),.14,.21);
    }
    return m;
}
// Build each block once when the arrival threshold is crossed.
Model buildDistrict(int town,int level){
    Model m;
    double s=(town?endOfLine:0.)-95+level*29;
    Noise rng{uint32_t(973+town*114+level)};
    for(double dx:{0.,14.}){
        auto f=track(s+dx);
        house(m,f.point({0,49,-1.13}),.89+.19*rng(),level%2);
        house(m,f.point({0,62,-1.13}),.9+.21*rng(),(level+1)%2);
        m.beam(Tile,f.point({-7,55,-.83}),f.point({7,55,-.83}),3.37,.09);
        m.beam(Concrete,f.point({-7,42,-.86}),f.point({7,42,-.86}),3.8,.18);
        sugi(m,f.point({5.8,46,-1.12}),7.+rng()*3,rng);
    }
    return m;
}
Model buildLandscape(int segment) {
    Model m; Noise rng{uint32_t(segment+17)*399421u};
    if(segment==-1 || segment==8){
        double x=segment==-1?-160.:1440.;
        double sign=segment==-1?-1.:1.;
        for(int i=0;i<25;i++){
            double a=x+sign*i*16,b=a+sign*16;
            m.quad(Grass,{a,-200,-1.14},{b,-200,-1.14},{b,300,-1.14},{a,300,-1.14});
            if(i%4==0)for(int j=-14;j<18;++j)
                sugi(m,{a+rng()*16,j*8.+rng()*5,-1.14},9+rng()*16,rng);
        }
    }
    double start=segment*160.;
    railway(m,start,160,0);
    for(int side:{-1,1}) {
        auto ridge=[&](double x,int layer) {
            double y=side*(76+layer*49+13*std::sin(.027*x+side*layer));
            double z=layer==0?-2.:layer*(24+4*std::cos(x*.018+layer*.31)+10*std::sin(x*.009+side)+.73*std::sin(x*.195));
            return V{x,y+track(x).origin.y,z};
        };
        for(int x=0;x<160;x+=8)for(int level=0;level<9;level++)
            m.quad(level<2?Pine:Moss,ridge(start+x,level),ridge(start+x+8,level),ridge(start+x+8,level+1),ridge(start+x,level+1));
        for(int i=0;i<4;++i){
            double s=start+20.+40*i;
            Frame f=track(s);
            if(s>42. && side<0){
                double y=side*25.;
                m.quad(i%3?Field:Water,f.point({-19,y-15,-.74}),f.point({19,y-15,-.74}),f.point({19,y+15,-.74}),f.point({-19,y+15,-.74}));
                for(int j=0;j<50;j++)m.beam(i%3?SunLeaf:Field,f.point({-19,y-14.7+.59*j,-.71}),f.point({19,y-14.7+.59*j,-.71}),.09,.095);
            }
            if(rng()>.32 && (side<0 || (s>55 && s<1150)))house(m,f.point({0,side*(44.+rng()*12.),-1.12}),.84+.29*rng(),int(rng()>.5));
        }
        for(int i=0;i<91;i++){
            double s=start+rng()*160;
            double far=60+rng()*38;
            if(s>55 && i%6==0)far=side<0?11+rng()*5:41+rng()*3;
            if(side>0 && (s<55 || s>1150))far=72.+rng()*24;
            sugi(m,track(s).point({0,side*far,-1.15}),6+rng()*15,rng);
        }
    }
    return m;
}
}

namespace rail {
namespace {
// Concrete apartment blocks with recessed balconies, rooftop plant, split
// windows, parapets and utility ducts. Growth adds streets and more floors.
void apartment(Model& m,Frame f,int floors,Noise& rng,bool office){
    auto p=[&](double x,double y,double z){return f.point({x,y,z-1.14});};
    const double top=floors*3.26;
    const double tone=rng();
    const Surface wall=tone<.22?Concrete:tone<.49?Plaster:tone<.78?Tile:Roof;
    m.beam(wall,p(-8,0,top*.5),p(8,0,top*.5),12,top);
    m.beam(Concrete,p(-8.3,0,top),p(8.3,0,top),12.52,.43);
    m.beam(Tile,p(-6,2,top+1.66),p(-1,2,top+1.66),4,3.2);
    for(int k=0;k<3;k++)m.box(Zinc,p(4,k*1.65-3,top+.66),{2.6,1.42,1.13});
    for(int side:{-1,1}){
        for(int level=0;level<floors;level++){
            const double z=level*3.26;
            auto band=[&](Surface mat,double y,double height,double w,double h){
                m.beam(mat,p(-7.92,side*y,z+height),p(7.92,side*y,z+height),w,h);
            };
            band(Seal,6.046,1.73,.09,2.36);
            band(Glazing,6.12,1.77,.036,2.31);
            band(Concrete,6.19,3.17,office?.45:1.92,.22);
            if(!office){
                band(Plaster,7.02,.43,.13,.94);
                band(Silver,7.02,1.02,.055,.099);
            }
            for(int j=-3;j<=3;j++){
                double x=j*2.55;
                m.beam(office?Silver:wall,p(x,side*6.17,z+.44),p(x,side*6.17,z+3.12),.18,.23);
                if(level>0&&rng()<.18)
                    m.beam(Linen,p(x+.18,side*6.11,z+1.87),p(x+1.16,side*6.11,z+1.87),.04,1.88);
            }
            m.beam(Seal,p(side*8.04,-3,z+1.88),p(side*8.04,3,z+1.88),.08,1.36);
            for(double y:{-2.,0.,2.})m.beam(wall,p(side*8.13,y,z+1.13),p(side*8.13,y,z+2.64),.17,.18);
        }
        m.beam(Zinc,p(side*8.12,4.1,.3),p(side*8.12,4.1,top),.17,.17);
    }
    if(office){
        Surface fascia=rng()<.45?Blue:rng()<.45?Rust:Moss;
        for(int k:{-1,1}){
            m.beam(fascia,p(-7.,k*6.6,3.2),p(7.,k*6.6,3.2),1.1,.58);
            m.beam(Light,p(-6.,k*6.81,2.84),p(6.,k*6.81,2.84),.22,.063);
            m.beam(fascia,p(6.71,k*6.72,4),p(6.71,k*6.72,std::min(top+.1,11.)),.91,.62);
        }
    }
}
// A new shed and its transfer yard occupy a street frontage for every
// industrial expansion. Keep the loading doors clear of the main road.
void freightYard(Model& m,const Frame& f,int level){
    auto point=[&](double x,double y,double z){return f.point({x,y,z-.86});};
    auto beam=[&](Surface id,double x,double y,double z,double l,double w,double h){
        m.beam(id,point(x-l*.5,y,z),point(x+l*.5,y,z),w,h);
    };
    beam(Zinc,0,-45,4.8,63,27,9.6);
    beam(Concrete,0,-33,.51,65,9,1.15);
    for(int side:{-1,1}){
        double y=-45+side*14.8;
        m.quad(Iron,point(-32,y,9.6),point(32,y,9.6),point(32,-45,12.2),point(-32,-45,12.2));
        for(int i=-31;i<32;i+=2)m.beam(Silver,point(i,y,9.63),point(i,-45,12.25),.11,.098);
    }
    for(int x=-28;x<=28;x+=7){
        beam(Console,x,-31.4,3.48,5.4,.22,5.8);
        for(int i=0;i<18;i++)beam(Alloy,x,-31.24,1.22+i*.265,4.71,.17,.236);
        beam(Light,x,-31.18,6.13,1.34,.169,.16);
        beam(Blue,x,-31.,6.84,7,1.6,.3);
        beam(Glazing,x,-31.48,8.,6.8,.22,1.33);
        for(int sign:{-1,1})beam(Yellow,x+sign*2.42,-30.8,1.66,.171,.17,1.98);
    }
    for(int x:{-54,-44,-34}){
        m.tube(Alloy,point(x,-44,0),point(x,-44,15),3.57,18);
        for(int i=0;i<5;i++)m.tube(i==4?Rust:Zinc,point(x,-44,2+i*3),point(x,-44,2.33+i*3),3.68,18);
        m.tube(Iron,point(x,-44,15),point(x,-44,15.84),1.7);
        m.tube(Silver,point(x,-44,15.6),point(x,-44,17.8),.28);
    }
    beam(Silver,-44,-44,17.8,22,.48,.48);
    for(int i=0;i<4;i++)for(int j=0;j<level;++j){
        const double x=38+i*7.2,z=1.46+2.65*j;
        beam((i+j)%2?Blue:Rust,x,-31,z,6.12,2.5,2.6);
        for(int k=0;k<17;k++)beam((i+j)%2?Roof:Timber,x-2.76+k*.345,-29.72,z,.076,.102,2.43);
        for(int sign:{-1,1})beam(Alloy,x,-29.72,z+sign*1.23,6.12,.11,.137);
    }
}

// White ceramic reflectors
// sit outside the passenger envelope, between the rails and the feeder road.
void equipment(Model& m,const Corridor& path,int segment){
    const double start=160.*segment;
    const auto cell=path.section(segment);
    const bool steep=cell.rightBank==Land::Elevated;
    for(int i=0;i<8;++i){
        if(cell.crossing&&std::abs(20*i-cell.crossing)<8)continue;
        const double s=start+20*i;
        auto f=track(s,&path);
        if(path.loop&&path.returning)f.origin=f.point({0,path.trackSpacing(s),0});
        auto point=[&](double x,double y,double z){return f.point({x,y,z});};
        m.beam(Concrete,point(0,-3.76,-.87),point(0,-3.76,.18),.16,.16);
        m.beam(Linen,point(0,-3.76,.19),point(0,-3.76,.33),.17,.17);
        if(i==3&&!steep){
            m.beam(Concrete,point(-.92,-6.8,-.61),point(.92,-6.8,-.61),1.,.61);
            m.beam(Zinc,point(-.7,-6.8,.342),point(.7,-6.8,.342),.73,1.4);
            for(int j=0;j<7;++j)m.beam(Iron,point(-.51,-6.42,.08+j*.056),point(.51,-6.42,.08+j*.056),.042,.024);
            m.beam(Seal,point(0,-6.42,.2),point(0,-6.42,1.02),.041,.02);
            m.beam(Yellow,point(-.46,-6.42,.78),point(-.21,-6.42,.78),.046,.15);
        }
    }
    // A terminal remains red beyond the stopping point. The runtime can
    // move the separate Display lens to the other sockets for occupied blocks.
    const double end=path.distance+8;
    const bool terminal=start<=end&&end<start+160;
    if(!terminal&&(segment<0||segment%6||start+160>=path.distance))return;
    auto f=track(terminal?end:start+27,&path);
    if(path.loop&&path.returning&&!terminal)f.origin=f.point({0,path.trackSpacing(start+27),0});
    auto p=[&](double x,double y,double z){return f.point({x,y-3.35,z});};
    m.tube(Zinc,p(0,0,-.85),p(0,0,3.96),.1);
    m.tube(Concrete,p(0,0,-.87),p(0,0,.02),.31);
    m.beam(Seal,p(0,0,3.49),p(0,0,4.86),.43,.24);
    for(int n=0;n<3;++n){
        double h=3.77+n*.414;
        m.tube(Iron,p(-.24,0,h),p(0,0,h),.18,14);
        m.tube(n==0&&terminal?RedLight:n==2&&!terminal?Display:Rubber,p(-.27,0,h),p(-.232,0,h),.131,14);
        m.beam(Seal,p(-.49,0,h+.165),p(0,0,h+.165),.4,.04);
    }
}

// Land ends just below rail level, ten metres above the river. Join it to
// the water on the two outer ends of a crossing. Otherwise the distant
// elevation field is visible under the city through the open bank.
void embankment(Model& m,const Frame& f,int inward,int tracks){
    const double mid=tracks>1?6.:0., width=tracks>1?22.:12.;
    auto p=[&](double x,double y,double h){
        const double fall=.0021*std::min(124.,std::abs(y))+.0042*std::max(0.,std::abs(y)-124.);
        const double edge=std::clamp(y,-344.,344.);
        return f.point({inward*x,edge,h-fall})+V{0,y-edge,0};
    };
    for(int y=-720;y<720;y+=8){
        auto strip=[&](Surface mat,double x,double z,double end,double height){
            auto a=p(x,y,z),b=p(end,y,height),c=p(end,y+8,height),d=p(x,y+8,z);
            if(inward>0)m.quad(mat,a,b,c,d);
            else m.quad(mat,d,c,b,a);
        };
        // Return the lip into the slab. The lower face continues below
        // the waterline even on a descending grade.
        // Past the last city lot, turn the bank into the distant ground.
        if(std::abs(y+4.)>320.)strip(Grass,-84.,-28.,-2.,-1.71);
        strip(Concrete,-2.,-1.71,0.,-.86);
        strip(Headwall,0.,-.86,.8,-2.66);
        strip(Paving,.8,-2.66,4.7,-2.7);
        strip(Bank,4.7,-2.7,16.8,-8.34);
        strip(Concrete,16.8,-8.34,19.1,-8.43);
        strip(Headwall,19.1,-8.43,21.6,-12.25);
        if(std::abs(y+4.-mid)<width*.5+3.||std::abs(y+4.)>328.)continue;
        for(double h:{-2.12,-1.68})m.beam(Zinc,p(4.54,y,h),p(4.54,y+8,h),.068,.068);
        for(int j=0;j<8;j+=2)m.beam(Iron,p(4.54,y+j,-2.75),p(4.54,y+j,-1.65),.08,.08);
    }
    m.beam(Concrete,p(.7,mid,-12.3),p(.7,mid,-1.8),width,3.85);
}
void viaduct(Model& m,const Frame& a,const Frame& b,int tracks,int index){
    const double width=tracks>1?20.:10.;
    double mid=tracks>1?6.:0.;
    m.beam(Concrete,a.point({0,mid,-1.38}),b.point({0,mid,-1.38}),width+2,1.05);
    if(index%4==0){
        m.beam(Concrete,a.point({0,mid,-15}),a.point({0,mid,-2}),3.5,width*.65);
        m.beam(Iron,a.point({0,mid,-2.4}),b.point({0,mid,-2.4}),width*.8,.93);
    }
    for(double y:{-4.7,tracks>1?16.7:5.3}){
        for(double z:{-.54,.12,.68})m.beam(Alloy,a.point({0,y,z}),b.point({0,y,z}),.091,.075);
        m.beam(Zinc,a.point({0,y,-.9}),a.point({0,y,.8}),.12,.12);
        m.beam(Blue,a.point({0,y,-.6}),b.point({0,y,-.6}),.42,.58);
        m.beam(Blue,a.point({0,y,9.4}),b.point({0,y,9.4}),.42,.62);
        m.beam(Blue,a.point({0,y,index%2?9.4:-.5}),b.point({0,y,index%2?-.5:9.4}),.27,.33);
    }
    // A 1.2 km transverse strip can cross the centre of a curve. Past
    // the last urban lots keep the two banks and the river parallel to
    // world Y, so triangles on the inside of the bend cannot turn over.
    auto water=[](const Frame& f,double y){
        const double edge=std::clamp(y,-344.,344.);
        return f.point({0,edge,-11})+V{0,y-edge,0};
    };
    for(auto [lo,hi]:{std::pair{-1200.,-344.},std::pair{-344.,344.},std::pair{344.,1200.}})
        m.quad(Water,water(a,lo),water(b,lo),water(b,hi),water(a,hi));
}
}
Model buildCorridor(const Corridor& path,int segment,bool instanceTies){
    Model m;
    const double start=segment*160.,remaining=path.distance-start;
    const auto survey=path.section(segment);
    const bool bridge=survey.structure==1, tunnel=survey.structure==2;
    const int density=remaining>start?path.departure:path.arrival;
    Noise rng{uint32_t(segment+13)*19349663u+uint32_t(path.seed)*73856093u};
    railway(m,start,160,0,&path,instanceTies);
    if(path.provingGround&&segment<1){
        if(segment>=-1){
            for(int j=0;j<20;j++){
                auto a=track(start+j*8,&path),b=track(start+(j+1)*8,&path);
                for(int side:{-1,1}){
                    m.quad(Concrete,a.point({0,side*1.54,-.61}),b.point({0,side*1.54,-.61}),
                           b.point({0,side*23.,-.61}),a.point({0,side*23.,-.61}));
                    m.quad(Grass,a.point({0,side*23.,-.79}),b.point({0,side*23.,-.79}),
                           b.point({0,side*380.,-1.26}),a.point({0,side*380.,-1.26}));
                }
            }
        }
        return m;
    }
    if(path.tracks==2)railway(m,start,160,12,&path,instanceTies);
    if(path.localPair||path.loop)buildLocalLines(m,path,segment,instanceTies);
    if(!path.course.empty())buildPlatformCell(m,path,segment);
    if(survey.contact!=Contact::Legacy)buildLineEquipment(m,path,segment);
    if(survey.structure==inlandSea){
        rigging(m,path,segment);
        return m;
    }
    if(tunnel){
        buildTunnel(m,path,segment);
        return m;
    }
    if(!path.course.empty()&&(bridge||survey.structure==doubleDeck)){
        buildOpenBridge(m,path,segment);
        return m;
    }
    if(path.course.empty()){
        if(segment==0)buildPlatform(m,0.,0.,Midori,&path);
        if(segment==int(path.distance/160))buildPlatform(m,path.distance,0.,Hinode,&path);
    }
    if(path.wetland){
        buildWetland(m,path,segment);
        return m;
    }
    const bool urban=path.urban(segment);
    if(slab(survey.bed)||survey.bed==Bed::Direct)formationDeck(m,path,segment);
    if(!bridge)equipment(m,path,segment);
    if(survey.leftBank>=Land::Grass){
        if(survey.crossing)buildCrossing(m,path,segment);
        buildWayside(m,path,segment);
        return m;
    }
    for(int j=0;j<20;j++){
        const double s=start+j*8;
        auto a=path.roadside(s),b=path.roadside(s+8);
        if(bridge){
            viaduct(m,a,b,path.tracks,j);
            if(j==0&&path.section(segment-1).structure!=1)embankment(m,a,1,path.tracks);
            if(j==19&&path.section(segment+1).structure!=1)embankment(m,b,-1,path.tracks);
            continue;
        }
        for(int side:{-1,1}){
            const double pad=side>0&&path.tracks==2?12.:0.;
            auto strip=[&](Surface mat,double y1,double y2,double low,double high){
                const double l=side*(pad+y1),r=side*(pad+y2);
                m.quad(mat,a.point({0,l,low}),b.point({0,l,low}),b.point({0,r,high}),a.point({0,r,high}));
            };
            strip(urban?Concrete:Grass,-pad,124,-.91,-1.17);
            strip(Gravel,3.37,4.68,-.9,-.85);
            strip(Iron,4.71,4.91,-.82,-.82);
            strip(Concrete,4.73,4.87,-.81,-.81);
            if(survey.contact==Contact::Express)parapet(m,path,side,s,urban);
            if(urban){
                // Two spans across the street and eight between lamps.
                // UV space tracks the road around bends without stretching.
                m.decal(Asphalt,a.point({0,side*(pad+12),-.83}),b.point({0,side*(pad+12),-.83}),
                    b.point({0,side*(pad+21),-.83}),a.point({0,side*(pad+21),-.83}),
                    0,j*2,2,(j+1)*2);
                if(path.cityRenderer)strip(Concrete,119,345,-1.18,-2.15);
                strip(Concrete,21,23,-.72,-.72);
                strip(Linen,12.34,12.51,-.79,-.79);
                if(j%2)strip(Yellow,16.5,16.61,-.8,-.8);
                strip(Linen,20.56,20.69,-.79,-.79);
                strip(Concrete,11.65,12.,-.69,-.79);
                auto p=[&](double x,double y,double z){return a.point({x,side*(pad+y),z});};
                m.beam(Concrete,p(0,10,-.16),b.point({0,side*(pad+10),-.16}),.25,1.63);
                if(j%4==0){
                    m.beam(Zinc,p(0,11,-1),p(0,11,7.4),.13,.13);
                    m.beam(Zinc,p(0,11,7.32),p(0,13.6,7.95),.1,.1);
                    m.beam(Light,p(0,13,7.85),p(0,14.2,7.85),.26,.13);
                }
            }else if(survey.tea){
                teaPlot(m,path,s,side,pad,j,segment);
            }else if(side<0 || (segment+path.seed)%4==0){
                paddies(m,a,b,side,pad,segment,j,path.seed);
            }
            if(urban&&path.cityRenderer)continue;
            auto ridge=[&](double x,int level){
                if(path.cityRenderer){
                    // Reserve the skyline for the distant elevation field.
                    // Adjacent strips agree on heights at the 160 m seams.
                    double phase=x/160.-.5;
                    int at=static_cast<int>(std::floor(phase));
                    double mix=phase-at;
                    mix=mix*mix*(3.-2.*mix);
                    auto relief=[&](int sample){
                        const auto v=path.section(sample);
                        return std::clamp(((side>0?v.left:v.right)-v.height)/1820.,-.017,.13);
                    };
                    const double pitch=(1.-mix)*relief(at)+mix*relief(at+1);
                    const double stretch=52.*level+6.*level*level;
                    const double roll=.61*std::sin(.009*x+level)+.24*std::cos(x*.017-side*level);
                    const double rough=.28*std::sin(x*.137+level)+.46*std::sin(x*.045-side*level);
                    const double z=-2.+stretch*(pitch*(.78+.36*roll)+.009+.008*roll)+rough;
                    return path.roadside(x).origin+V{0,side*(91.+stretch),z};
                }
                const auto t=path.section(int(std::floor(x/160)));
                const double metres=side>0?t.left:t.right;
                const double relief=std::clamp((metres-t.height+48.)*.38,5.,165.);
                const double hills=std::max(8.,relief*.34);
                const double detail=1.8*std::sin(x*.053+level)+1.3*std::sin(x*.165-side*level*3)+.6*std::sin(x*.237+level);
                const double profile=hills*(.91+.4*std::sin(x*.006+side*level)+.21*std::cos(x*.019+level*4));
                const double z=level?(profile+detail)*(.47+level*.91):-2.;
                auto p=path.roadside(x).origin;
                return p+V{0,side*(86.+level*63.),z};
            };
            for(int level=0;level<6;level++){
                auto q=ridge(s,level),r=ridge(s+8,level),u=ridge(s+8,level+1),v=ridge(s,level+1);
                m.quad(level<2?Pine:Moss,q,r,u,v);
                // The browser plants each of these exact patches from its
                // baked tree views. Other targets retain their own canopy.
                if(path.cityRenderer)continue;
                // Layered belts of distant forest follow the sampled mountain
                // profile. The root extends into its slope to close gaps.
                for(int k=0;k<(level<3?4:2);k++){
                    const double dx=12*rng();
                    double t=rng(),p=rng();
                    auto low=q+(r-q)*p,high=v+(u-v)*p;
                    V root=low+(high-low)*t-V{0,0,5.};
                    V up=V{0,0,10.+dx};
                    V edge=V{6.+dx*.4,5.1*(rng()-.5),1.78*(rng()-.5)};
                    m.decal(Crown,root+up-edge,root-edge,root+edge,root+up+edge,0.,0.,1.,1.);
                }
            }
        }
    }
    if(!bridge)for(int side:{-1,1}){
        double pad=path.tracks==2&&side>0?12.:0.;
        auto shade=[&](const Frame& f,double y,double radius){
            if(!path.cityRenderer)return;
            const auto p=[&](double x,double v){
                return f.point({x,side*(pad+y+v),-.875-.26*(y+v+pad)/(124.+pad)});
            };
            m.decal(Shade,p(-radius,radius),p(-radius,-radius),
                p(radius,-radius),p(radius,radius),0,0,1,1);
        };
        int industry=path.industry[remaining>start?0:1];
        const int block=remaining>start?segment:int(path.distance/160)-segment;
        if(!urban && survey.tea){
            verge(m,path,start,side,pad,rng);
            if((segment+side)%3==0){
                auto f=path.roadside(start+36+rng()*75.);
                house(m,f.point({0,side*(pad+87.),-1.05}),.73+.24*rng(),int(rng()>.46));
            }
            for(int i=0;i<12;i++){
                auto f=path.roadside(start+rng()*160.);
                auto p=f.point({0,side*(pad+81.+rng()*16.),-1.15});
                broadleaf(m,p,4.+rng()*5.,rng);
            }
            continue;
        }
        // Leave the frontage by the platform for an operating steel mill.
        int yard=block-(path.works[remaining>start?0:1]?2:0);
        if(side<0 && urban && yard>=0 && yard<industry){
            freightYard(m,path.roadside(start+80),industry);
            continue;
        }
        const int rows=urban?(path.cityRenderer?0:std::min(3,1+density/2)):1;
        for(int row=0;row<rows;row++)for(int j=0;j<6;j++){
            auto f=path.roadside(start+14+j*26);
            f.origin=f.point({0,side*(pad+(urban?34:54)+row*24),0});
            if(urban&&rng()<.44+density*.1){
                int floors=2+int(rng()*(2+density*2));
                apartment(m,f,floors,rng,rng()>.55);
            }else if(urban||rng()<.38)house(m,f.origin+V{0,0,-1.15},.78+rng()*.48,int(rng()>.43));
        }
        if(!urban){
            bool orchard=side>0 && (segment+path.seed)%4!=0;
            if(segment>0 && remaining>320)verge(m,path,start,side,pad,rng);
            for(int i=0;i<(orchard?16:9);i++){
                const double x=start+3+i*(154./(orchard?16:9))+rng()*3;
                double gap=orchard?14.+rng()*18:61.+rng()*8;
                const V origin=path.roadside(x).point({0,side*(gap+pad),-1.18});
                const double height=(orchard?4.:6.)+rng()*5.;
                broadleaf(m,origin,height,rng);
                shade(path.roadside(x),gap,height*.62);
            }
        }
        for(int i=0;i<(urban?10:58);i++){
            if(path.cityRenderer && !urban){
                // Clumps and clearings span segment boundaries. Keep tall
                // cedars behind the orchard, with open views of the slopes.
                const double s=start+rng()*160.;
                const double density=.31+.24*std::sin(s*.016+side*1.47)+.15*std::sin(s*.06-side*2.74);
                if(rng()>density)continue;
                bool thicket=rng()<.16;
                double y=thicket?39.1+rng()*1.3:64.+rng()*32.;
                auto p=path.roadside(s).point({0,side*(pad+y),-1.16});
                shade(path.roadside(s),y,thicket?3.1:6.1);
                if(rng()<.48||thicket)broadleaf(m,p,(thicket?2.:5.)+rng()*6.,rng);
                else sugi(m,p,8.+11.*rng(),rng);
                continue;
            }
            Frame a=path.roadside(start+rng()*160);
            const double y=urban?23.+rng()*2:((i%4)?66+rng()*32:38.6+rng()*1.3);
            auto origin=a.point({0,side*(pad+y),-1.15});
            if(urban && i%3) broadleaf(m,origin,4+rng()*3.8,rng);
            else sugi(m,origin,urban?5+rng()*5:8+rng()*14,rng);
        }
    }
    return m;
}
}
