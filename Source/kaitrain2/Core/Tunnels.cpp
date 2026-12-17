#include "Geometry.h"
#include "Corridor.h"
#include <algorithm>

namespace rail {
namespace {
// All distances in metres. Use the same arch in the lining, headwall and
// roof hangers so the contact wire fits both one- and two-track corridors.
constexpr int panels=28;
constexpr double spring=2.92, vault=6.05, hood=16.;
struct Tube {
    double centre,radius;
    V edge(const Frame& f,int n,double offset=0)const{
        const double t=pi*n/panels;
        return f.point({0,centre+(radius+offset)*std::cos(t),spring+(vault+offset)*std::sin(t)});
    }
    V inward(const Frame& f,int n)const{
        const double t=pi*n/panels;
        return (f.left*(-vault*std::cos(t))+f.up*(-radius*std::sin(t))).unit();
    }
    double ceiling(double y)const{
        return spring+vault*std::sqrt(std::max(0.,1.-std::pow((y-centre)/radius,2)));
    }
};

// The lining's U coordinate measures rail distance within the 160 m
// chunk. V follows the wall then the arch. Seams and lights wrap in U.
void lining(Model& m,const Frame& a,const Frame& b,const Tube& arch,int x){
    auto surface=[&](V p,V q,V r,V s,V u,V v,V w,V z,double start,double stop){
        m.smooth(Lining,p,q,r,s,u,v,w,z);
        auto& verts=m.meshes[Lining].vertices;
        auto* row=verts.data()+verts.size()-4;
        row[0].u=row[3].u=float(x);
        row[1].u=row[2].u=float(x+8);
        row[0].v=row[1].v=float(start);
        row[2].v=row[3].v=float(stop);
    };
    for(int side:{-1,1}){
        int n=side<0?panels:0;
        auto p=arch.edge(a,n),q=arch.edge(b,n);
        V low=p-a.up*(spring+1.2),bottom=q-b.up*(spring+1.2);
        auto u=arch.inward(a,n),v=arch.inward(b,n);
        if(side>0)surface(low,bottom,q,p,u,v,v,u,-1.2,spring);
        else surface(p,q,bottom,low,u,v,v,u,spring,-1.2);
    }
    // Match both sides at the crown. Mirror the texture along its axis.
    auto height=[](int i){return spring+std::min(i,panels-i)*pi*vault/panels;};
    for(int n=0;n<panels;n++){
        surface(arch.edge(a,n),arch.edge(b,n),arch.edge(b,n+1),arch.edge(a,n+1),
            arch.inward(a,n),arch.inward(b,n),arch.inward(b,n+1),arch.inward(a,n+1),height(n),height(n+1));
    }
}

void overhead(Model& m,const Frame& f,const Frame& b,double y,double end,double roof,bool hanger){
    auto p=[&](double lateral,double height){return f.point({0,y+lateral,height});};
    for(double z:{5.3,5.77})m.beam(Iron,p(0,z),b.point({0,end,z}),.029,.023);
    m.beam(Seal,p(0,5.77),p(0,5.3),.014,.014);
    if(!hanger)return;
    for(int sign:{-1,1}){
        const double off=sign*.46;
        m.beam(Iron,p(off,roof+.36),p(off,6.32),.086,.079);
        m.beam(Alloy,p(off,6.36),p(0,roof-.1),.049,.049);
    }
    m.beam(Iron,p(-.72,6.34),p(.72,6.34),.116,.154);
    m.beam(Iron,p(0,5.77),p(0,6.34),.051,.051);
    m.beam(Iron,p(.46,6.34),p(.21,5.31),.053,.048);
    m.beam(Alloy,p(.21,5.31),p(0,5.3),.033,.037);
    for(int i=0;i<5;i++)m.tube(Linen,p(0,5.86+i*.072),p(0,5.895+i*.072),.098,7);
}


// Recessed luminaires, trunking, walkways, conduits and refuge equipment.
void fittings(Model& m,const Frame& f,const Frame& b,const Tube& arch,int x,bool entry,Surface trim){
    m.quad(Gravel,f.point({0,arch.centre-arch.radius-2,-.93}),b.point({0,arch.centre-arch.radius-2,-.93}),
           b.point({0,arch.centre+arch.radius+2,-.93}),f.point({0,arch.centre+arch.radius+2,-.93}));
    for(int side:{-1,1}){
        const double y=arch.centre+side*arch.radius;
        auto p=[&](double shift,double depth,double z){return f.point({shift,y-depth*side,z});};
        auto run=[&](Surface s,double depth,double z,double width,double thick){
            m.beam(s,p(0,depth,z),b.point({0,y-depth*side,z}),width,thick);
        };
        run(Headwall,.93,-.32,1.93,1.23);
        run(Iron,.37,.33,.56,.078);
        run(Concrete,1.07,.35,.76,.109);
        run(trim,1.59,.325,.073,.05);
        run(Iron,1.8,.224,.091,.12);
        run(Seal,.13,1.79,.25,.45);
        run(Zinc,.125,1.52,.30,.076);
        for(double z:{.91,1.17,1.717,1.84,1.952,2.41,4.3}){
            run(z<1.?Rust:Iron,z>4?.28:.294,z,.07,z>2?.086:.069);
        }
        for(int i:{1,5}){
            m.beam(Alloy,p(i,.365,.62),p(i,.365,2.57),.065,.058);
            for(double z:{1.17,1.517,2.41})m.beam(Iron,p(i,-.06,z),p(i,.41,z),.17,.08);
        }
        if(x%16==0){
            const double z=3.48;
            m.beam(Iron,p(.23,.12,z),p(2.84,.12,z),.37,.3);
            for(int i=0;i<2;i++){
                const double from=.31+i*1.232;
                m.beam(StripLamp,p(from,.334,z),p(from+1.192,.334,z),.22,.141);
            }
            for(double d:{.3,1.54,2.77}){
                m.beam(Alloy,p(d,.42,z-.101),p(d,.42,z+.106),.03,.045);
                m.beam(Iron,p(d,.07,z+.04),p(d,.25,4.3),.04,.05);
            }
        }
        if(!entry && ((x+side*16+160)%80==0)){
            m.beam(Seal,p(2,.22,1.69),p(3.67,.22,1.69),.53,2.43);
            m.beam(Alloy,p(2.08,.382,1.64),p(3.59,.382,1.64),.271,2.17);
            m.beam(Rust,p(2.16,.533,1.65),p(3.51,.533,1.65),.071,2.02);
            m.beam(trim,p(2.16,.58,2.17),p(3.51,.58,2.17),.028,.13);
            m.beam(Seal,p(2.86,.585,.63),p(2.86,.585,2.65),.015,.023);
            m.beam(StripLamp,p(2.54,.61,2.91),p(3.14,.61,2.91),.158,.076);
        }
    }
}

// A short rectangular entrance hood wraps the transition from an open
// cutting to the circular bore. The side openings are real gaps.
void entrance(Model& m,const Corridor& line,double start,int direction,const Tube& arch){
    double r=arch.radius+.91;
    auto at=[&](double d){return line.roadside(start+direction*d);};
    auto pt=[&](double x,double y,double z){return at(x).point({0,arch.centre+y,z});};
    auto beam=[&](Surface s,double l,double h,double y,double z,double w,double depth){
        m.beam(s,pt(l,y,z),pt(h,y,z),w,depth);
    };
    for(int k=0;k<4;k++){
        double a=k*4.,b=a+4.;
        beam(Headwall,a-.037,b+.037,0,9.805,r*2+1.09,1.04);
        for(int side:{-1,1}){
            double y=side*r;
            beam(Headwall,a-.019,b+.019,y,1.74,1.05,5.72);
            beam(Headwall,a-.019,b+.019,y,8.05,1.05,2.62);
            beam(Headwall,a-.01,a+.82,y,5.67,1.05,2.22);
            beam(Headwall,a+3.33,b+.01,y,5.67,1.05,2.22);
            beam(Concrete,a+.8,a+3.36,y,4.62,1.16,.15);
            for(double h:{5.21,5.71,6.21})beam(Iron,a+.78,a+3.41,y,h,.052,.063);
            beam(Seal,a-.04,b+.04,side*(r-.61),9.12,.13,.16);
            beam(Headwall,a-.031,b+.03,side*(r-.51),1.75,.21,5.65);
        }
    }

    // Square shoulders close the ring to the earth bank. Project each
    // segment onto a larger half ellipse to avoid a slit at the spring line.
    auto f=at(hood);
    for(int i=0;i<panels;i++){
        const auto top=[&](int n){
            auto v=arch.edge(f,n,.06);
            return v+f.up*(11.34-spring-(vault+.06)*std::sin(pi*n/panels));
        };
        m.quad(Headwall,arch.edge(f,i),arch.edge(f,i+1),top(i+1),top(i));
        m.beam(Concrete,arch.edge(f,i,.171),arch.edge(f,i+1,.171),.37,.35);
    }
    for(int side:{-1,1}){
        beam(Headwall,hood-.18,hood+.47,side*(r-.08),5.03,1.68,12.38);
        beam(Headwall,-.69,.5,side*r,4.52,1.448,11.24);
        beam(Concrete,-.805,-.695,side*r,4.71,1.32,10.48);
        beam(Seal,-.878,-.802,side*(r-.49),4.66,.043,10.36);
        beam(Iron,-.885,hood+.04,side*(r-.79),8.97,.103,.177);
        beam(Iron,-.755,hood+.14,side*(r+.762),10.17,.14,.151);
        for(int i=0;i<=8;i++){
            auto x=1.97*i;
            m.beam(Iron,pt(x,side*(r+.43),10.02),pt(x,side*(r+.43),11.28),.052,.052);
        }
        for(double z:{10.64,11.23})beam(Zinc,-.09,hood,side*(r+.43),z,.046,.04);
        // Raised service shoulders and raking walls either side of the mouth.
        for(int i=0;i<8;i++){
            double a=r+.51+i*1.51,b=a+1.52;
            auto point=[&](double off,double x,double z){
                return pt(off+(x-r)*.69,side*x,z);
            };
            double z=8.7-i*.95,q=z-.95;
            m.quad(Headwall,point(0,a,-1.09),point(0,b,-1.09),point(0,b,q),point(0,a,z));
            m.quad(Headwall,point(0,a,z),point(0,b,q),point(1,b,q),point(1,a,z));
            m.quad(Bank,point(.97,a,z-.08),point(.97,b,q-.08),point(5,b,-.93),point(5,a,-.93));
            m.beam(Concrete,point(-.07,a,z),point(-.07,b,q),.34,.25);
            m.beam(Concrete,point(-.07,a,-.91),point(-.07,a,z),.33,.32);
        }
    }
    beam(Headwall,-.69,.56,0,9.996,2*r+1.42,1.58);
    beam(Concrete,-.887,.51,0,10.79,2*r+1.73,.247);
    beam(Iron,-.86,-.789,0,10.581,2*r+1.54,.08);
    beam(Seal,-.93,-.66,0,9.94,4.76,.93);
    m.decal(PortalName,pt(-.958,direction*1.96,10.38),pt(-.958,direction*1.96,9.52),
        pt(-.958,-direction*1.96,9.52),pt(-.958,-direction*1.96,10.38),0,0,1,1);
    for(int side:{-1,1})beam(StripLamp,-.947,-.924,side*2.18,9.95,.15,.14);
}


// Slope down to the open cutting at each end. Interior chunks agree at
// the 160 m seams. No hill triangles or trees may cross the hood opening.
void mantle(Model& m,const Corridor& line,double start,const Tube& arch,bool first,bool last){
    auto depth=[&](double x){return std::min(first?x:160.,last?160.-x:160.);};
    const double r=arch.radius;
    const double steps[]={0.,r+1.48,r+6.5,r+13.,r+23.,r+41.,r+66.,r+97.,r+151.,r+217.,r+310.,r+440.};
    auto ground=[&](double x,int side,int i){
        double w=steps[i],d=depth(x),s=start+x;
        const double y=w*side;
        double edge=std::clamp((d-hood)/(96.+w*.28),0.,1.);
        // Only the earth directly over the lining has to rise within
        // one hood length. Let the shoulders climb over a longer run.
        const double flank=std::clamp((w-r-8.)/67.,0.,1.);
        double roof=std::clamp((d-1.)/(hood-1.+flank*120.),0.,1.);
        double width=std::min(1.,w/67.);
        const bool local=!line.course.empty();
        const double t=local?line.chainage(s):s,bank=local&&line.returning?-y:y;
        double detail=std::sin(.048*t+.089*bank)+.6*std::sin(.137*t-.096*bank)+
            .4*std::cos(.18*bank+.235*t)+.37*std::sin(t*.93+bank*.129);
        double swell=std::cos(t*.016-.027*bank)+.53*std::cos(t*.041+.016*bank);
        double skirt=roof*std::clamp((w-r)*.083,0.,1.);
        const double taper=std::clamp((w-132.)/274.,0.,1.);
        double peak=std::min(1.,edge*1.2)*(.91-.32*flank)*(1.-taper*taper*(3.-2.*taper));
        double z=-1.13+roof*12.2+skirt*(3.8+5.2*width+detail*2.03)
            +peak*(62.+swell*18.+detail*4.2+width*(25.+swell*11.));
        if(d<hood && i==1)z=std::min(z,4.64);
        // Far outside the portal, back the shoulders with wooded slopes.
        if(w>r+14.){
            double shoulder=std::clamp((w-r-14.)*.017,0.,1.)*roof;
            z+=shoulder*(20.+8.*swell+detail*2.55);
            z+=taper*taper*(3.-2.*taper)*(-1.13-z);
        }
        const auto f=line.roadside(s);
        if(local && w>r+13.){
            // A portal seen across open water needs a wooded headland,
            // with a saddle along its outer edge. Stay clear of the hood.
            const double spread=std::clamp((w-r-13.)/54.,0.,1.);
            const double shore=std::clamp((w-93.)/287.,0.,1.);
            const double rise=d*(.72+.17*swell+.069*detail);
            z+=spread*(std::min(z, rise-1.13)-z);
            z+=shore*shore*(3.-2.*shore)*(-1.13-z);
            // Parallel strips beyond 315 m cannot fold over a sharp bend.
            const double u=std::clamp((w-70.)/245.,0.,1.);
            const double mix=u*u*(3.-2.*u);
            return f.point({0,arch.centre+y,z})+(V{0,1,0}-f.left)*(mix*y);
        }
        return f.point({0,arch.centre+y,z});
    };
    for(int side:{-1,1}){
        for(int j=0;j<20;j++){
            double a=j*8.,b=a+8.,d=depth(a+4);
            for(int i=0;i<11;i++){
                if(!i && d<hood)continue;
                auto surface=(i<3&&d<21)||d>112?Bank:i<8?Pine:Moss;
                m.quad(surface,ground(a,side,i),ground(b,side,i),
                      ground(b,side,i+1),ground(a,side,i+1));
            }
        }
    }
}
}

void buildTunnel(Model& m,const Corridor& line,int segment){
    Tube arch=line.tracks==2?Tube{6.,11.93}:Tube{0.,5.94};
    const double start=segment*160.;
    bool first=line.section(segment-1).structure!=2,last=line.section(segment+1).structure!=2;
    // Use the tunnel-lit enamel on short rides. Outdoor plaster would
    // fade the edge of the walkway into the distant sky.
    const Surface trim=line.course.empty()?Plaster:Shell;
    if(first)entrance(m,line,start,1,arch);
    if(last)entrance(m,line,start+160,-1,arch);
    mantle(m,line,start,arch,first,last);
    for(int x=0;x<160;x+=8){
        auto a=line.roadside(start+x),b=line.roadside(start+x+8);
        bool entry=(x<hood && first)||(x>=160-hood && last);
        if(!entry)lining(m,a,b,arch,x);
        fittings(m,a,b,arch,x,entry,trim);
        if(line.section(segment).contact==Contact::Open)continue;
        for(int lane=0;lane<line.tracks;lane++){
            const auto at=[&](double s){return arch.centre+(lane-.5)*line.trackSpacing(s);};
            const double y=at(start+x);
            overhead(m,a,b,y,at(start+x+8),entry?9.3:arch.ceiling(y),x%16==0);
        }
    }
}
}
