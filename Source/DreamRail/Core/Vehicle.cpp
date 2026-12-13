#include "Geometry.h"
#include <algorithm>
namespace rail {
namespace {
double ease(double x){x=std::clamp(x,0.,1.);return x*x*(3-2*x);}
double rounded(double x){return std::copysign(std::pow(std::abs(x),.575),x);}
// Loft the fairing from a narrow oval coupler cover into a full-width pressure body.
// The shoulder broadens ahead of the sloped glass. Each strip has its own material.
V loft(double L,double t,double a) {
    double cap=std::sqrt(std::max(0.,1.-std::pow(std::max(0.,1-t/.165),2)));
    double upper=1.38+cap*(.57+.51*ease(t/.83)+1.35*ease((t-.485)/.515));
    double lower=1.38-cap*(.71+.38*ease(t/.62));
    double shoulder=1.38+.57*ease(t/.95);
    double width=cap*(.84+.81*ease(t/.67));
    double z=rounded(-std::cos(a));
    double y=rounded(std::sin(a))*width;
    if(z>0)y*=1-.22*z*ease((t-.43)/.32)*(1-ease((t-.78)/.22));
    return {-L*t,y,shoulder+z*(z>0?upper-shoulder:shoulder-lower)};
}
void fairing(Model& m,double L,bool rear) {
    auto normal=[&](double t,double a){
        if(t<.001)return V{1,0,0};
        return (loft(L,t+.0001,a)-loft(L,t-.0001,a)).cross(loft(L,t,a+.0001)-loft(L,t,a-.0001)).unit();
    };
    constexpr int rings=100,slices=96;
    for(int i=0;i<rings;i++)for(int j=0;j<slices;j++){
        double t=i/double(rings),u=(i+1)/double(rings);
        auto arc=[](double t,int k) {
            double a=k*2*pi/slices;
            if(t<.64 || t>.98 || std::abs(a-pi)>.95)return a;
            double width=.35+.36*std::sin(pi*(t-.64)/.34);
            double da=a-pi;
            if(std::abs(da)<.07)da*=.29;
            return pi+da*(1+(width/.6545-1)*std::min(1.,(.95-std::abs(da))/.28));
        };
        double a=arc(t,j),b=arc(t,j+1),c=arc(u,j),e=arc(u,j+1);
        int d=std::abs(2*j+1-slices);
        Surface s=d<48?Paint:Shell;
        if(d==47 && i>=28)s=Stripe;
        if(d>77 && i>22)s=Alloy;
        int edge=20;
        if(i>=64 && i<98 && d<=edge)s=(i==64||i==97||d>edge-2||d==1)?Seal:Glazing;
        if(i>=58 && i<65 && d>=21 && d<=29)s=i==58||i==64||d==29||d==21?Seal:(rear?RedLight:Light);
        m.smooth(s,loft(L,t,a),loft(L,u,c),loft(L,u,e),loft(L,t,b),
            normal(t,a),normal(u,c),normal(u,e),normal(t,b));
    }
    for(double t:{.095,.245,.98}) for(int j=0;j<slices;++j) {
        double a=j*2*pi/slices,b=(j+1)*2*pi/slices;
        m.tube(t==.095?Iron:Alloy,loft(L,t,a),loft(L,t,b),.007,5);
    }
    for(int sign:{-1,1}){
        for(int i=0;i<10;++i){
            auto at=[&](int k){double a=pi+sign*(.125+.032*k);return loft(L,.68+.007*k,a)+normal(.68+.007*k,a)*.019;};
            m.tube(Rubber,at(i),at(i+1),.014,6);
        }
        for(int i=31;i<100;++i) {
            double a=sign*1.07;
            m.tube(Alloy,loft(L,i*.01,a),loft(L,(i+1)*.01,a),.008,5);
        }
    }
}
// A continuous panel with radiused seal and an actual glazed aperture.
void window(Model& m,double x,double y,double width,double z,double h,double span,Surface surround) {
    constexpr int n=32;
    double side=y>0?1:-1;
    auto edge=[&](int i,double offset,double out) {
        double a=2*pi*i/n;
        return V{x+(width*.5+offset)*std::copysign(std::pow(std::abs(std::cos(a)),.39),std::cos(a)),y+out*side,
                 z+(h*.5+offset)*std::copysign(std::pow(std::abs(std::sin(a)),.39),std::sin(a))};
    };
    auto outside=[&](int i) {
        double a=2*pi*i/n,scale=std::max(std::abs(std::cos(a)),std::abs(std::sin(a)));
        return V{x+span*.5*std::cos(a)/scale,y,z+.57*std::sin(a)/scale};
    };
    for(int i=0;i<n;++i){
        m.quad(surround,outside(i+1),outside(i),edge(i,.055,0),edge(i+1,.055,0));
        m.quad(Seal,edge(i+1,.055,0),edge(i,.055,0),edge(i,0,-.026),edge(i+1,0,-.026));
    }
    for(int i=0;i<n/2;i++) {
        m.quad(Glazing,edge(i,0,-.026),edge(i+1,0,-.026),edge(n-i-1,0,-.026),edge(n-i,0,-.026));
    }
}
void sidePanel(Model& m,double front,double back,int sign,bool windows) {
    double span=back-front,x=-(front+back)/2,y=sign*1.65;
    if(span<.001)return;
    auto sheet=[&](Surface s,double z,double h){
        m.box(s,{x,y-sign*.027,z},{span,.054,h});
    };
    sheet(Shell,1.61,.68);sheet(Stripe,1.994,.088);
    sheet(Paint,2.054,.032);sheet(Paint,3.265,.11);
    if(windows){
        int count=std::max(1,int(span/1.45));
        for(int i=0;i<count;++i)window(m,-front-(i+.5)*span/count,y,std::min(1.12,span/count-.22),2.64,.76,span/count,Paint);
    } else sheet(Paint,2.64,1.14);
}
void seat(Model& m,double x,double y) {
    m.box(Iron,{x,y,1.49},{.31,.19,.41});
    m.box(Fabric,{x,y,1.735},{.49,.49,.14});
    m.tube(Fabric,{x+.236,y-.238,1.74},{x+.236,y+.238,1.74},.065,12);
    m.beam(Fabric,{x-.22,y,1.71},{x-.33,y,2.54},.49,.135);
    m.tube(Fabric,{x-.33,y-.195,2.535},{x-.33,y+.195,2.535},.084,12);
    m.box(Linen,{x-.248,y,2.48},{.032,.33,.21});
    for(int side:{-1,1})m.box(Oak,{x,y+side*.25,1.93},{.43,.045,.064});
}
void cockpit(Model& m,double L) {
    m.box(Console,{-L+1.56,0,1.965},{.96,2.59,1.53});
    m.box(Iron,{-L+1.51,0,2.74},{.91,2.45,.089});
    m.box(Console,{-L+1.14,0,2.68},{.29,2.33,.382});
    m.box(Rubber,{-L+1.184,0,2.884},{.46,2.39,.031});
    m.box(Alloy,{-L+.93,0,2.455},{.63,2.42,.042});
    const V gauge{-L+.937,.22,2.736};
    m.tube(Silver,gauge+V{.01,0,0},gauge+V{.07,0,0},.142,64);
    m.tube(Rubber,gauge+V{.007,0,0},gauge+V{.012,0,0},.134,64);
    for(int mark=0;mark<=40;mark++){
        double angle=speedAngle(mark*5./3.6);
        V radial{0,std::sin(angle),std::cos(angle)};
        V center=gauge+V{.004,0,0};
        m.beam(mark>33?RedLight:Light,center+radial*(mark%4?.114:.099),center+radial*.126,.003,.003);
    }
    for(double y:{-.785,-.267,.715}){
        double dx=-L+.973;
        m.box(Rubber,{dx,y,2.708},{.042,.461,.287});
        m.box(Blue,{dx-.022,y,2.708},{.005,.414,.233});
        for(int j=0;j<14;j++){
            double value=.046+.05*(.5+.5*std::sin(y*9+j*.57));
            m.box(j>11?Yellow:Display,{dx-.027,y+.162-.025*j,2.645+value*.5},{.005,.013,value});
        }
        m.box(Linen,{dx-.028,y,2.78},{.005,.35,.009});
        for(int j=0;j<5;j++){
            V key{-L+.853,y+.08*j-.147,2.478};
            m.tube(Rubber,key,key+V{0,0,.016},.029);
            m.tube(j==3?RedLight:Silver,key+V{0,0,.016},key+V{0,0,.022},.019);
        }
    }
    for(int k:{-1,1}){
        m.box(Seal,{-L+.8,k*1.042,2.502},{.32,.19,.08});
        m.tube(Iron,{-L+.8,k*1.042,2.53},{-L+.66,k*1.042,2.813},.023);
        m.tube(Rubber,{-L+.66,k*1.042-.102,2.813},{-L+.66,k*1.042+.102,2.813},.038);
    }
    seat(m,-L+.29,0);
}
void pantograph(Model& m){
    for(int i:{-1,1}){
        double y=.46*i;
        m.tube(Linen,{-13,y,3.8},{-13,y,4.05},.07);
        m.tube(Iron,{-13,y,4.05},{-10.68,y,4.65},.043);
        m.tube(Iron,{-10.68,y,4.65},{-12.78,y,5.24},.035);
        m.tube(Alloy,{-12.8,y,4.05},{-10.72,y,4.54},.022);
        m.tube(Iron,{-12.8,.79*i,5.255},{-12.8,1.02*i,5.14},.024);
    }
    m.box(Alloy,{-13,0,4.03},{.68,1.22,.105});
    m.tube(Iron,{-12.8,-.8,5.26},{-12.8,.8,5.26},.04);
}
}
Model buildDoor(){
    Model m;
    m.box(Shell,{0,1.64,1.62},{1.25,.065,.7});
    m.box(Stripe,{0,1.64,1.996},{1.25,.065,.052});
    m.box(Paint,{0,1.64,2.046},{1.25,.065,.048});
    window(m,0,1.67,.58,2.64,.78,1.25,Paint);
    m.box(Paint,{0,1.64,3.264},{1.25,.065,.108});
    for(double x:{-.615,.615})m.box(Seal,{x,1.67,2.29},{.02,.018,2.04});
    m.box(Silver,{.499,1.681,2.13},{.046,.032,.28});
    return m;
}
Model buildPointer(){
    Model m;
    m.box(RedLight,{0,0,.044},{.003,.008,.129});
    m.tube(Silver,{-.007,0,0},{.004,0,0},.014,18);
    return m;
}
Model buildAxle(){
    Model m;
    m.tube(Iron,{0,-1.04,0},{0,1.04,0},.106,18);
    for(double s:{-1.,1.}){
        m.tube(Alloy,{0,s*.652,0},{0,s*.796,0},.43,48);
        m.tube(Iron,{0,s*.64,0},{0,s*.66,0},.452,48);
        m.tube(Iron,{0,s*.798,0},{0,s*.831,0},.349,36);
        for(int k=0;k<8;++k) {
            V p{.24*std::sin(pi*k/4),s*.83,.24*std::cos(pi*k/4)};
            m.tube(Silver,p,p+V{0,.03*s,0},.024,7);
        }
    }
    return m;
}
Model buildCar(Spec spec,Car role){
    Model m;double L=role==Car::Coach?0.:spec.nose();
    double span=length-L,x=-L-span/2;
    if(L)fairing(m,L,role==Car::Tail);
    // Roof and lower extrusion end at the true side wall. Keep thresholds level.
    for(int j=0;j<96;++j){
        double a=2*pi*j/96,b=2*pi*(j+1)/96;
        V p=loft(1,1,a),q=loft(1,1,b);
        auto snap=[](V v) {
            if(v.z>=1.27 && v.z<=3.32)v.y=std::copysign(1.65,v.y);
            return v;
        };
        p=snap(p);q=snap(q);
        if(p.z>=1.27 && q.z>=1.27 && p.z<=3.32 && q.z<=3.32)continue;
        p.x=q.x=-L;
        if(p.z>1.27 && p.z<1.95)p.z=1.27;
        if(q.z>1.27 && q.z<1.95)q.z=1.27;
        if(p.z<3.32 && p.z>=1.95)p.z=3.32;
        if(q.z<3.32 && q.z>=1.95)q.z=3.32;
        V extension{-span,0,0};
        m.quad(p.z>2?Paint:Shell,p,p+extension,q+extension,q);
    }
    m.box(Carpet,{x,0,1.219},{span,3.25,.102});
    m.box(Linen,{x,0,3.43},{span,2.78,.059});
    for(int k:{-1,1}){
        bool door=role==Car::Lead && k==1;
        sidePanel(m,L,L+.97,k,false);
        if(!door)sidePanel(m,L+.97,L+2.23,k,false);
        sidePanel(m,L+2.23,24.8,k,true); sidePanel(m,24.8,25,k,false);
        m.box(Light,{x,k*.65,3.39},{span,.076,.023});
        m.box(Oak,{x,k*1.31,3.16},{span,.46,.033});
        m.box(Silver,{x,k*1.09,3.2},{span,.024,.07});
        for(double offset=L+3.25;offset<24.2;offset+=1.19){
            seat(m,-offset,k*.68);seat(m,-offset,k*1.235);
        }
        for(double pos=7.5;pos<18.;pos+=1.55){
            m.box(Alloy,{-pos,k*1.518,.896},{1.52,.025,.49});
            for(int j=0;j<6;j++)m.box(Iron,{-pos,k*1.536,.807+j*.045},{1.12,.014,.016});
        }
        for(double centerX:{-4.7,-20.3}){
            m.box(Iron,{centerX,k*.99,.59},{3.08,.18,.24});
            for(double dx:{-1.15,1.15}){
                m.tube(Alloy,{centerX+dx,k*.96,.43},{centerX+dx,k*1.136,.43},.166,20);
                for(int j=0;j<5;j++)m.tube(Rubber,{centerX+.58*dx,double(k),.62+.067*j},{centerX+.58*dx,double(k),.669+.067*j},.14);
            }
        }
    }
    if(L)cockpit(m,L);
    else pantograph(m);
    m.box(Linen,{-24.95,0,2.27},{.08,3.12,2.37});
    m.box(Console,{-24.9,0,2.27},{.04,1.02,2.03});
    if(!L)m.box(Linen,{-.06,0,2.27},{.08,3.12,2.37});
    if(role!=Car::Tail){
        m.box(Iron,{-25.28,0,.79},{.7,.45,.33});
        for(int i=0;i<9;++i)m.box(Rubber,{-25.028-.062*i,0,2.33},{.051,2.43+(i%2)*.16,2.62});
    }
    if(role==Car::Tail) for(auto& pair:m.meshes) for(auto& v:pair.second.vertices){
        v.x=-25-v.x;v.y=-v.y;v.nx=-v.nx;v.ny=-v.ny;
    }
    return m;
}
}
