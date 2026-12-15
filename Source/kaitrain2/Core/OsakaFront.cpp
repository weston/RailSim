#include "Osaka400.h"
#include "CabDetail.h"
#include "NumberPlate.h"

namespace rail::osaka400 {
V glassPoint(double y,double z,double gap){
    return {-.0125*y*y-.022*(z-1.21)+gap,y,z};
}

namespace {
V mix(V a,V b,double t){return a*(1-t)+b*t;}

// Interpolate from the rim back to the broad shoulders. Each pocket
// uses its own normal. The rear LEDs point away from the train too.
struct Fairing {
    V a,b,c,d;
    V operator()(double u,double v,double depth=0.)const{
        V p=mix(mix(a,b,u),mix(d,c,u),v);
        return depth?p+normal(u,v)*depth:p;
    }
    V normal(double u,double v)const{
        V h=mix(b-a,c-d,v),w=mix(d-a,c-b,u);
        V n=h.cross(w).unit();
        return n.x<0?n*(-1.):n;
    }
};

void lamps(Model& m,Fairing f,bool rear){
    // The black lens is let into a cast frame with four rounded corners.
    auto edge=[&](int i,double gap){
        const double u=i/4==1 || i/4==2?.779:.223,v=i>=8?.771:.231;
        double rad=(i/4-2.)*pi*.5+(i%4)*pi/6;
        return f(u+(.107+gap)*std::cos(rad),v+(.101+gap)*std::sin(rad),.019-gap*.07);
    };
    m.quad(Body,f.a,f.b,f.c,f.d);
    // A moulded rear cover hides the LED driver bodies from the cab.
    auto rearFace=[&](double u,double v){return f(u,v,-.088);};
    m.quad(Console,rearFace(0,0),rearFace(1,0),rearFace(1,1),rearFace(0,1));
    for(double n:{0.,1.}){
        m.quad(Console,f(n,0),f(n,1),rearFace(n,1),rearFace(n,0));
        m.quad(Console,f(0,n),f(1,n),rearFace(1,n),rearFace(0,n));
    }
    V mid=f(.5,.5,.027);
    for(int j=0;j<16;j++){
        V a=edge(j,.0),b=edge((j+1)%16,0.);
        m.triangle(Seal,mid,a,b);
        m.quad(Iron,a,b,edge((j+1)%16,.032),edge(j,.032));
    }
    for(int j=0;j<4;j++){
        for(int r=0;r<2;r++){
            const double u=.232+j*.178,v=r?.643:.347;
            const V p=f(u,v,.03),n=f.normal(u,v);
            const bool lit=rear?r==1 && (j==0 || j==3):r==0;
            Surface lens=lit?(rear?RedLight:Light):r==0?Alloy:Console;
            m.tube(Iron,p-n*.027,p+n*.006,.041,14);
            m.tube(Silver,p+n*.005,p+n*.012,.035,14);
            m.tube(lens,p+n*.011,p+n*.019,.029,14);
            if(lit)m.lamps.push_back({p+n*.019,.028,n});
        }
    }
    for(double t:{.194,.806}){
        V p=f(.5,t,.029),n=f.normal(.5,t);
        m.tube(Alloy,p-n*.01,p+n*.002,.012,8);
    }
}

void wing(Model& m,Fairing f) {
    // Trapezoidal quarter light. Both the outside skin and cab liner
    // end at its rubber seal, leaving the side view open.
    const int sections=5;
    auto edge=[&](int i,double gap) {
        const int corner=i/sections;
        const double a=(corner-2.)*pi/2.+(i%sections)*pi/(2*(sections-1));
        const double u=(corner==1 || corner==2?.894:.106)+(.049+gap*.284)*std::cos(a);
        const double v=(corner>=2?.779:.192)+(.105+gap)*std::sin(a);
        return f(u,v,gap>0?.004:.0);
    };
    const V ends[]={f.a,f.b,f.c,f.d};
    for(int j=0;j<4*sections;j++){
        int next=(j+1)%(4*sections);
        V a=edge(j,0.),b=edge(next,0.),c=edge(next,.033),d=edge(j,.033);
        m.triangle(Glazing,a,b,f(.5,.5,-.006));
        m.quad(Seal,a,b,c,d);
        m.triangle(Body,ends[j/sections],d,c);
        if(next/sections!=j/sections)m.triangle(Body,ends[j/sections],c,ends[next/sections]);
    }
}

void visor(Model& m,int k,bool rear){
    auto p=[&](double y,double z,double gap=0.){return glassPoint(k*y,z,gap);};
    // The pairs are the inner and outer edges of the green extrusion.
    const V outline[]={p(0,1.062),p(.91,1.062),p(1.241,1.378),p(1.241,3.17),p(.919,3.519),p(0,3.554)};
    const V rim[]={p(0,1.001),p(.944,1.001),p(1.312,1.343),p(1.312,3.206),p(.946,3.582),p(0,3.617)};
    auto back=[&](double y,double z){return V{-.746,y*k,z};};
    V shoulder[]={back(0,.938),back(1.309,.938),back(1.65,1.214),back(1.65,3.45),back(1.263,3.773),back(0,3.81)};
    // Keep the lamps facing the track. The cab widens behind them
    // instead of putting them on the receding side surfaces.
    V cheek[]={{-.094,0,.938},{-.104,1.375*k,.938},{-.221,1.615*k,1.162},
               {-.262,1.615*k,3.426},{-.161,1.36*k,3.748},{-.124,0,3.792}};
    for(int i=0;i<5;i++){
        V a=outline[i],b=outline[i+1],c=rim[i+1],d=rim[i];
        m.quad(Paint,a,b,c,d);
        m.beam(Alloy,d,c,.009,.009);
        m.beam(Seal,a,b,.007,.011);
        V back1=cheek[i+1],back0=cheek[i];
        m.quad(Body,back0,back1,shoulder[i+1],shoulder[i]);
        if(i%2)lamps(m,{d,c,back1,back0},rear);
        else if(i==2)wing(m,{d,c,back1,back0});
        else m.quad(Body,d,c,back1,back0);
    }
    // The lower part of the black mask carries the car number and wiper pivots.
    V base[]={p(0,1.925),p(.91,1.925),p(1.241,1.925)};
    for(int j=0;j<2;j++)m.quad(Seal,outline[j],outline[j+1],base[j+1],base[j]);
    const double divider=.057;
    V top[]={base[0],p(divider,1.925),p(divider,3.552),outline[5]};
    m.quad(Seal,top[0],top[1],top[2],top[3]);
    m.beam(Iron,p(.008,1.061,.005),p(.008,3.554,.005),.012,.013);
    const V outer[]={top[1],base[2],outline[3],outline[4],top[2]};
    const V window[]={p(.101,1.971),p(1.196,1.971),p(1.196,3.147),p(.887,3.476),p(.101,3.505)};
    for(int i=0;i<5;i++){
        int j=(i+1)%5;
        m.quad(Seal,outer[i],outer[j],window[j],window[i]);
        m.beam(Iron,window[i],window[j],.009,.01);
        m.triangle(Glazing,window[i],window[j],p(.616,2.663,-.006));
    }
}

void skin(Model& m,const Spec& s,int k){
    auto b=[&](double y,double z){return V{-.746,k*y,z};};
    // Recessed crew door and its own roll-down pane.
    const double length=s.nose();
    auto at=[&](double d,double h){return V{-d,1.65*k,h};};
    double tail=length-.192,start=tail-.758;
    auto band=[&](Surface mat,double a,double c,double z,double t){
        m.quad(mat,at(a,z),at(c,z),at(c,t),at(a,t));
    };
    band(Body,.746,start,.938,3.45);
    band(Body,tail,length,.938,3.45);
    band(Body,start,tail,.938,2.218);
    band(Body,start,tail,3.158,3.45);
    band(Body,start,start+.184,2.218,3.158);
    band(Body,tail-.184,tail,2.218,3.158);
    band(Glazing,start+.184,tail-.184,2.218,3.158);
    for(double a:{start,tail}){
        m.beam(Iron,at(a,1.131),at(a,3.284),.013,.012);
        double edge=a+(a==start?.184:-.184);
        m.beam(Seal,at(edge,2.218),at(edge,3.158),.028,.032);
        m.tube(Silver,at(a,1.624)+V{0,k*.049,0},at(a,2.373)+V{0,k*.049,0},.023,10);
        for(double h:{1.624,2.373})m.box(Alloy,at(a,h)+V{0,k*.023,0},{.046,.079,.064});
    }
    for(double h:{2.218,3.158})m.box(Seal,at(.5*(start+tail),h),{.403,.036,.029});
    for(double h:{1.131,3.284})m.box(Iron,at(.5*(start+tail),h),{tail-start,.012,.014});
    m.box(Seal,at(start+.092,1.898),{.102,.056,.206});
    m.box(Alloy,at(start+.092,1.898)+V{0,.036*k,0},{.079,.039,.177});
    m.box(Alloy,at(.5*(start+tail),1.108),{.795,.18,.041});
    m.box(Iron,at(.5*(start+tail),1.068),{.811,.131,.044});
    m.triangle(Body,b(1.309,.938),b(1.65,1.214),b(1.65,.938));
    m.quad(Iron,b(0,.938),b(1.65,.938),{-length,k*1.65,.938},{-length,0,.938});
    // Blend the faceted cab shoulder into the smooth carriage arch.
    for(int j=0;j<28;j++){
        auto edge=[&](int i,bool loft){
            double y=i<=12?1.263*i/12.:1.263+.387*std::sin((i-12)*pi/32.);
            if(loft)return V{-length,y*k,3.45+.36*std::sqrt(std::max(0.,1-std::pow(y/1.65,6)))};
            return b(y,y<=1.263?3.81-.037*y/1.263:3.773-.323*(y-1.263)/.387);
        };
        m.quad(Body,edge(j,false),edge(j+1,false),edge(j+1,true),edge(j,true));
    }
    // Sill, anti-climber channel, splash plates, hose drops and brackets.
    m.box(Iron,{-.496,.691*k,.877},{.46,1.363,.078});
    m.box(Seal,{-.52,1.009*k,.731},{.417,.442,.211});
    m.box(Body,{-.281,.753*k,.709},{.198,.16,.423});
    m.beam(Alloy,{-.207,1.449*k,.948},{-.446,1.449*k,.628},.131,.133);
    m.beam(Body,{-.427,1.458*k,.611},{-1.088,1.458*k,.868},.134,.137);
    m.box(Body,{-.427,1.46*k,.62},{.126,.184,.087});
    for(double x:{-.896,-.168}){
        m.tube(Rubber,{x,.848*k,.851},{x+.01,.976*k,.414},.021,9);
        m.tube(Alloy,{x+.01,.976*k,.414},{x+.011,.981*k,.382},.037,10);
    }
    for(int j=0;j<5;j++){
        V air=at(length-.094,3.071-j*.038)+V{0,.006*k,0};
        m.box(Iron,air,{.113,.012,.017});
    }
}
}

void front(Model& m,const Spec& s,bool rear){
    for(int k:{-1,1}){
        visor(m,k,rear);
        skin(m,s,k);
    }
    drawgear(m,s);
    m.box(Iron,{-.443,0,.489},{.606,1.499,.075});
    m.box(Seal,{-.264,0,.722},{.071,1.316,.445});
    m.box(Body,{-.094,0,.454},{.244,1.647,.038});
    numberPlate(m,glassPoint(-.598,1.621,.017),{1,0,0},{0,1,0},rear?"406-02":"409-02",.105,Shell,Seal,false);
    auto board=headboard(s);
    m.box(Seal,board.center-V{.139,0,0},{.128,.852,.258});
    m.box(Iron,board.center-V{.077,0,0},{.017,.804,.211});
    m.box(Seal,board.center-V{.063,0,0},{.007,.789,.205});
    destination(m,"OSAKA",board.center.x-.057,board.center.z,.021,board.center.y);
    m.box(Console,{-1.34,0,3.555},{1.596,2.551,.12});
    for(double t:{-.45,.45})m.box(Iron,{-.975,t,3.49},{.799,.672,.021});
    m.box(CabSlate,{-.34,.028,3.418},{.086,.072,.207});
    m.box(Console,board.center-V{.21,0,0},{.073,.878,.266});
    for(int j=0;j<8;j++){
        m.box(Iron,board.center+V{-.251,.038*j-.135,.032},{.012,.021,.13});
    }
    for(double y:{.271,.998}){
        m.box(CabSlate,{-.209,y,3.472},{.078,.059,.179});
        m.box(Silver,{-.283,y,3.348},{.017,.046,.044});
    }
    for(double y:{.278,1.011}){
        V c={-.186,y,3.096};
        m.box(Seal,c,{.126,.111,.123});
        m.box(Body,c+V{.064,0,0},{.007,.074,.078});
    }
}
}
