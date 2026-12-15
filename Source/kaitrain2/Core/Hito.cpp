#include "Hito.h"
#include "CoachWindow.h"
#include "NumberPlate.h"
#include "Janney.h"
#include "Bogie.h"

namespace rail::hito {
namespace {
constexpr double threshold=1.139,top=3.197;
struct Side {
    Model& m;
    Plan p;
    int k;

    V at(double d,double z,double offset=0)const{return {-d,k*(half+offset),z};}
    V read()const{return {-double(k),0,0};}
    V out()const{return {0,double(k),0};}
    void shell(double a,double b,double lo=1.018,double hi=hip)const{
        if(b<=a || lo>=hi)return;
        auto patch=[&](Surface paint,double v,double z1,double z2){
            if(z1>=z2)return;
            m.quad(paint,at(a,z1,v),at(a,z2,v),at(b,z2,v),at(b,z1,v));
        };
        patch(Body,0.,lo,hi);
        patch(p.wood(),-.126,std::max(lo,floor),hi);
        patch(PersimmonWood,-.131,std::max(lo,floor),std::min(hi,1.339));
    }
    void window(double d,double width,bool lounge=false,bool crew=false)const{
        double a=d-width*.5,b=d+width*.5;
        double lo=crew?2.193:lounge?1.997:sill,hi=crew?2.998:lounge?3.065:lintel;
        shell(a,b,1.018,lo);
        shell(a,b,hi,hip);
        heritage::inset(m,at(d,(lo+hi)*.5),read(),out(),width,hi-lo,crew?.061:.036,Body,
                        lounge?Bronze:Seal,Glazing,.04);
        for(double v:{a,b}){
            m.box(p.wood(),at(v,(lo+hi)*.5,-.096),{.034,.116,hi-lo});
            m.box(Iron,at(v,(lo+hi)*.5,.004),{.035,.038,hi-lo+.029});
        }
        for(double z:{lo,hi}){
            m.box(PersimmonWood,at(d,z,-.107),{width+.037,.138,.047});
            m.box(Iron,at(d,z,.004),{width+.033,.036,.037});
            m.box(Bronze,at(d,z-.012,-.179),{width+.031,.008,.009});
        }
        if(crew){
            for(double t:{-.296,.296})m.box(Seal,at(d+t,2.156),{.035,.024,2.101});
            for(double z:{1.094,3.196})m.box(Seal,at(d,z),{.626,.024,.029});
            m.box(Alloy,at(d+.217,2.106,.038),{.114,.052,.039});
            m.tube(Silver,at(d+.369,1.411,.053),at(d+.369,2.126,.053),.018,7);
        }else{
            if(!lounge){
                m.box(Seal,at(d,2.517,-.023),{width,.031,.051});
                m.box(Alloy,at(d,2.523,-.042),{width,.046,.019});
                m.box(CabSlate,at(d,2.477,-.039),{.111,.035,.021});
            }
            m.box(p.wood(),at(d,lo-.031,-.179),{width+.056,.102,.044});
            m.box(Silver,at(d,lo-.012,.015),{width+.026,.032,.017});
        }
    }
    void entrance(Doors* doors)const{
        Model& leaf=doors && k==1?(*doors)[0]:m;
        const double d=p.door(),w=p.entryWidth(),r=w*.5;
        shell(d-r,d+r,top,hip);
        const double lo=2.056,hi=2.954;
        auto panel=[&](double x,double a,double b,double breadth){
            leaf.box(Body,at(x,(a+b)*.5,-.047),{breadth,.037,b-a});
            leaf.box(p.wood(),at(x,(a+b)*.5,-.074),{breadth,.017,b-a});
        };
        panel(d,threshold,lo,w);
        panel(d,hi,top,w);
        const int n=p.buffet()?2:1;
        double pitch=w/n;
        for(int j=0;j<n;j++){
            double x=d+(j-.5*(n-1))*pitch;
            double rim=p.buffet()?.071:.132;
            for(double v:{-1.,1.}){
                panel(x+v*(pitch-rim)*.5,lo,hi,rim);
                if(n==2)leaf.box(Seal,at(x+v*pitch*.5,2.211,-.043),{.022,.063,1.985});
            }
            heritage::inset(leaf,at(x,(lo+hi)*.5,-.028),read(),out(),pitch-2*rim,hi-lo,
                            p.buffet()?.089:.111,Body,Alloy,Glazing,.033);
        }
        for(double i:{-1.,1.}){
            m.box(Seal,at(d+r*i,2.169,-.03),{.024,.063,2.071});
            m.box(p.wood(),at(d+(r+.018)*i,2.205,-.142),{.065,.078,2.012});
            m.tube(Bronze,at(d+(r+.018)*i,1.659,-.209),at(d+(r+.018)*i,2.466,-.209),.021,8);
        }
        for(double z:{1.188,1.963})leaf.box(Alloy,at(d,z,-.017),{w-.031,.023,.027});
        m.box(Iron,at(d,1.021,-.105),{w+.048,.177,.242});
        m.box(BoilerBlack,at(d,.976,.012),{w-.061,.063,.138});
        m.box(Silver,at(d,.906,-.06),{w,.217,.044});
        m.box(Yellow,at(d,threshold,-.088),{w,.161,.036});
        double num=d+(r+.217)*(p.leading()?-1.:1.);
        numberPlate(m,at(num,2.927,.012),out(),read(),std::to_string(p.car),.107,Stripe,Body,false);
        m.box(CabSlate,at(num,2.15,.021),{.116,.037,.168});
        m.tube(Seal,at(num,2.15,.035),at(num,2.15,.062),.044,10);
        m.tube(Midori,at(num,2.15,.063),at(num,2.15,.077),.034,10);
    }
    void build(Doors* doors)const{
        double from=.036;
        auto light=[&](double d,double w,bool lounge=false,bool crew=false){
            shell(from,d-w*.5);
            window(d,w,lounge,crew);
            from=d+w*.5;
        };
        auto entry=[&]{
            shell(from,p.door()-p.entryWidth()*.5);
            entrance(doors);
            from=p.door()+p.entryWidth()*.5;
        };
        if(p.leading()){
            light(.578,.924,true);light(1.605,.969,true);light(2.708,.82,true);
            for(int j=0;j<8;j++)light(3.899+j*1.488,1.139);
            entry();
            light(19.001,.451,false,true);
        }else if(p.buffet()){
            entry();
            light(2.488,.793);
            for(int j=0;j<8;j++)light(3.879+j*1.486,1.141);
            if(k>0)light(15.669,.852);
        }else{
            light(.49,.446,false,true);
            entry();
            for(int j=0;j<8;j++)light(5.116+j*1.485,1.139);
            if(k>0)light(16.967,.796,true);
            light(18.002,.948,true);light(18.971,.87,true);
        }
        shell(from,19.467);
        for(double d:{.041,19.459}){
            m.tube(Body,at(d,1.017,-.043),at(d,hip,-.043),.049,12);
            m.box(Body,at(d,2.169,-.065),{.092,.113,2.305});
        }
        m.box(Seal,at(9.75,1.018,-.037),{19.439,.07,.038});
        m.box(Body,at(9.75,hip,.008),{19.446,.036,.046});
        m.box(Silver,at(9.75,hip+.029,.012),{19.453,.052,.015});
        paintSide(m,p,k);
    }
};

// A double roof with tall clerestory lights, eaves and a separate inner
// barrel vault. Leave the observation glazing unobstructed above the seats.
V arch(double d,int i,bool inside=false){
    double t=(i-16)/16.,y=(inside?1.299:half)*t;
    double t2=t*t,t4=t2*t2;
    return {-d,y,(inside?3.653:3.76)-.146*t2-.331*t4*t4};
}
void roof(Model& m,Plan p){
    for(int i=0;i<32;i++)for(bool inside:{false,true}){
        m.quad(inside?Linen:Iron,arch(.021,i,inside),arch(19.479,i,inside),
               arch(19.479,i+1,inside),arch(.021,i+1,inside));
    }
    for(int k:{-1,1}){
        for(int i=0;i<32;i++){
            const double d=k>0?.021:19.479;
            m.triangle(Body,{-d,0,hip},arch(d,i),arch(d,i+1));
        }
        double y=k*.761;
        m.box(BoilerBlack,{-9.75,y,3.801},{18.065,.094,.167});
        m.box(CabBlue,{-9.75,y+k*.038,3.81},{18.04,.028,.116});
        for(int i=0;i<=24;i++)m.box(Iron,{-.748-i*.751,y+k*.049,3.821},{.047,.041,.162});
        double x=k>0?-.735:-18.765;
        m.box(Iron,{x,0,3.78},{.147,1.489,.175});
        m.beam(CabSlate,{x,0,3.883},{x+k*.454,0,3.601},1.63,.07);
        m.tube(Iron,{-.074,k*1.308,3.469},{-19.426,k*1.308,3.469},.023,8);
    }
    m.box(CabSlate,{-9.75,0,3.895},{18.103,1.691,.059});
    for(int i=0;i<=15;i++){
        const double x=-.784-i*1.197;
        m.box(Iron,{x,0,3.924},{.022,1.647,.024});
        if(i>0 && i<15 && i%3==0){
            m.box(Seal,{x,0,3.962},{.339,.709,.059});
            for(int j=0;j<6;j++)m.box(CabSlate,{x+.059*j-.148,0,3.993},{.026,.685,.026});
        }
    }
    // Slim timber ribs on alternate bays.
    for(double d=.177;d<19.474;d+=p.buffet()?1.19:1.129)
        for(int j=0;j<32;j+=2)m.beam(p.wood(),arch(d,j,true),arch(d,j+2,true),.047,.048);
}
void end(Model& m,Plan p,int k){
    double d=k>0?0.:19.5;
    V n{double(k),0,0},r{0,double(k),0};
    auto at=[&](double y,double z,double dx=0.){return V{-d+dx*k,y,z};};
    const bool view=p.rear()?k<0:p.leading() && k>0;
    m.box(Iron,at(0,1.115,-.037),{.123,2.735,.214});
    if(view){
        for(int j=-1;j<=1;j++){
            double y=.879*j;
            m.box(Body,at(y,1.269,-.044),{.103,.953,.286});
            m.box(Body,at(y,3.215,-.042),{.114,.953,.228});
            for(int t=0;t<2;t++){
                double low=t?2.086:1.396,high=t?3.132:2.021;
                heritage::inset(m,at(y,(low+high)*.5,.004),r,n,.771,high-low,.034,
                                Body,Bronze,Glazing,.055);
            }
            m.box(Body,at(y,2.053,-.046),{.122,.805,.079});
            m.box(p.wood(),at(y,2.053,-.114),{.055,.842,.08});
            for(int t:{-1,1}){
                m.box(Body,at(y+t*.425,2.279,-.037),{.116,.09,2.094});
                m.box(p.wood(),at(y+t*.415,2.273,-.102),{.046,.089,2.058});
            }
            numberPlate(m,at(y,3.243,.034),n,r,j?(p.rear()?"3":"1"):"SL HITOYOSHI",
                        j?.096:.061,Stripe,Body,j==0);
            m.box(Stripe,at(y,3.129,.021),{.019,.784,.017});
        }
        for(int j:{-1,1}){
            V c=at(j*1.114,1.233,.023);
            m.tube(Body,c,c+n*.112,.151,20);
            m.tube(Iron,c+n*.089,c+n*.124,.116,18);
            m.tube(p.rear()?RedLight:Carmine,c+n*.122,c+n*.136,.086,16);
            if(p.rear())m.lamps.push_back({c+n*.136,.086,n});
            m.tube(CabSlate,at(.665*j,1.137),at(.665*j,.937,.138),.041);
        }
        trainPipe(m,-d,k,-.522);
    }else{
        for(int j:{-1,1}){
            m.box(Body,at(.913*j,2.193,-.043),{.118,.969,2.277});
            m.box(p.wood(),at(.922*j,2.24,-.114),{.05,.951,2.071});
            for(int i=0;i<8;i++){
                double x=.043+.026*i;
                m.box(i%2?Seal:Rubber,at(.504*j,2.259,x),{.027,i%2?.115:.089,2.143});
                m.box(i%2?Seal:Rubber,at(.259*j,3.274,x),{.027,.541,i%2?.128:.099});
            }
            m.box(Iron,at(.402*j,2.171,.021),{.139,.084,2.114});
        }
        m.box(Body,at(0,3.189,-.029),{.123,1.153,.273});
        m.box(PersimmonWood,at(0,1.615,.051),{.065,.796,.817});
        m.box(PersimmonWood,at(0,3.052,.051),{.065,.796,.12});
        for(int j:{-1,1})m.box(PersimmonWood,at(.354*j,2.569,.051),{.065,.114,1.037});
        heritage::inset(m,at(0,2.516,.084),r,n,.612,1.018,.047,PersimmonWood,Seal,Glazing,.032);
        m.box(Bronze,at(.351,2.133,-.008),{.064,.031,.166});
        m.box(CabSlate,at(0,1.164,.112),{.276,.967,.08});
    }
    knuckle(m,-d+.25*k,k,view);
}
void frame(Model& m,Model& trucks,const Spec& s,Plan p){
    const auto role=roleOf(s,p.car);
    const auto a=axles(s,role,p.car);
    for(int j:{0,2}){
        double x=(a[j]+a[j+1])*.5;
        truckFrame(trucks,s,role,x,(a[j]-a[j+1])*.5,p.car);
        for(int k:{-1,1})for(int i:{-1,1}){
            double y=k*1.148;
            auto spring=[&](double v){return V{x+.328*i,y,v};};
            trucks.tube(Seal,spring(.482),spring(.873),.122,10);
            for(int n=0;n<6;n++)trucks.tube(Iron,spring(.471+n*.068),spring(.511+n*.068),.14,12);
            trucks.box(CabSlate,{x+i*.246,y,.454},{.514,.288,.068});
        }
    }
    m.box(Iron,{-9.75,0,1.11},{19.42,2.66,.171});
    m.box(p.wood(),{-9.75,0,1.201},{19.449,2.69,.037});
    for(int k:{-1,1}){
        double y=.883*k;
        m.box(Iron,{-9.75,y,.945},{19.353,.111,.157});
        m.tube(BoilerBlack,{-.176,y*1.127,.939},{-19.324,y*1.127,.939},.036,7);
        for(int i=0;i<5;i++){
            double d=(p.buffet()?5.636:5.296)+1.759*i;
            if((k>0?1:3)==i){
                m.tube(Iron,{-d+.833,y,.671},{-d-.833,y,.671},.261,16);
                for(int j:{-1,1})m.tube(Seal,{-d+j*.551,y,.671},{-d+j*.612,y,.671},.273,16);
                continue;
            }
            V c{-d,y,.708};
            m.box(Iron,c,{1.486,.683,.576});
            m.box(Seal,c+V{0,k*.347,0},{1.347,.018,.477});
            for(int j:{-1,1}){
                V t=c+V{j*.324,k*.378,0};
                m.box(CabSlate,t,{.624,.062,.446});
                m.box(BoilerBlack,t+V{-.218,k*.044,0},{.064,.061,.14});
                for(int b=0;b<4;b++)m.box(Iron,t+V{.049,k*.033,.081-.054*b},{.324,.025,.027});
            }
        }
    }
}
}

Model coach(const Spec& s,int car,Seating* seats,Model* trucks,Doors* doors){
    Model m;
    Plan p{car};
    for(int k:{-1,1}){
        Side{m,p,k}.build(doors);
        end(m,p,k);
    }
    roof(m,p);
    frame(m,trucks?*trucks:m,s,p);
    interior(m,p,seats);
    if(p.buffet())shop(m,p);
    else lounge(m,p);
    return m;
}
}
