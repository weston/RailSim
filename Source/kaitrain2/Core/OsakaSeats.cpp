#include "Osaka400.h"
#include "Ginza.h"

namespace rail::osaka400 {
namespace {
void guard(Model& m,double x,int k){
    // At the door end the folded tube becomes a grab rail and closes
    // around the bottom of the glass splash screen.
    auto p=[&](double y,double z){return V{x,y*k,z};};
    constexpr int N=16;
    auto lower=[&](int i){
        double a=.5*pi*i/N;
        return p(1.473-.732*std::sin(a),1.439+.228*(1-std::cos(a)));
    };
    auto upper=[&](int i){
        double t=double(i)/N;
        return p(1.473-.732*std::sin(.5*pi*t),2.468-.49*t);
    };
    for(int i=0;i<N;i++){
        V a=lower(i),b=lower(i+1),c=upper(i+1),d=upper(i);
        m.quad(Glazing,a,b,c,d);
        m.tube(Alloy,a,b,.017,7);
        m.tube(Alloy,c,d,.021,8);
    }
    m.tube(Alloy,lower(N),upper(N),.021,8);
    V t=upper(N);
    for(int i=1;i<=9;i++){
        double u=i/9.;
        V b=p(.741-.096*std::sin(u*pi),t.z+(3.091-t.z)/(10-i));
        m.tube(Silver,t,b,.02,9);
        t=b;
    }
    m.tube(Silver,t,p(1.438,3.132),.019,8);
    m.box(Silver,p(1.468,2.456),{.05,.062,.047});
}

void hooks(Model& m,double x,double width,int k,int n,bool blue){
    double bar=blue?3.054:3.141;
    for(double y:{.791,.997,1.176,1.384})
        m.tube(Alloy,{x-width*.5,k*y,bar},{x+width*.5,k*y,bar},y<.8?.023:.014,8);
    for(int j=-1;j<=1;j++){
        double d=x+.469*width*j;
        m.tube(Silver,{d,k*1.469,bar},{d,k*.779,bar},.019,9);
        m.beam(Alloy,{d,k*1.378,bar},{d,k*1.47,bar+.123},.033,.047);
    }
    for(int j=0;j<n;j++)ginza::handle(m,{x+((j+.5)/n-.5)*width,.793*k,bar-.309},blue?Yellow:Linen,false);
}

void bay(Model& m,int k,double center,double width){
    auto p=[&](double x,double y,double z){return V{x+center,y*k,z};};
    m.box(Paint,p(0.,1.052,floor+.005),{width,.856,.008});
    m.box(CabBlue,p(.314,1.487,1.792),{.193,.034,.356});
    m.box(Seal,p(.314,1.463,1.803),{.152,.018,.169});
    m.box(Carmine,p(.314,1.445,1.727),{.132,.026,.04});
    for(double z:{1.928,2.165}){
        double w=width*.452;
        m.tube(Alloy,p(-w,1.429,z),p(w,1.429,z),.023,10);
        for(int i:{-1,1})m.tube(Silver,p(w*i,1.429,z),p(w*i,1.495,z),.024,10);
    }
    // White wheelchair and pushchair symbols on the green floor.
    auto symbol=[&](double x,double y){return p(x,y,floor+.013);};
    auto stroke=[&](double x,double y,double u,double v){m.beam(Shell,symbol(x,y),symbol(u,v),.009,.034);};
    for(int j=0;j<17;j++){
        double a=pi*(.476+j*.098),b=a+.098*pi;
        stroke(-.281+.171*std::cos(a),1.069+.2*std::sin(a),-.281+.171*std::cos(b),1.069+.2*std::sin(b));
    }
    auto dot=[&](double x,double y,double w){
        V c=symbol(x,y);
        m.tube(Linen,c,c+V{0,0,.004},w,16);
    };
    dot(-.34,1.341,.067);
    stroke(-.331,1.269,-.319,1.052);
    stroke(-.319,1.052,-.112,1.052);
    stroke(-.114,1.064,-.029,.873);
    stroke(-.33,1.199,-.18,1.193);
    dot(.276,1.357,.061);
    stroke(.276,1.273,.276,1.063);
    for(double x:{.19,.361})stroke(.276,1.075,x,.868);
    stroke(.276,1.224,.443,1.113);
    stroke(.443,1.113,.384,.939);
    stroke(.384,.939,.578,.939);
    stroke(.587,.939,.617,1.03);
    dot(.406,.874,.036);dot(.552,.874,.036);
}

void bench(Model& m,double x,int k,int n,bool blue,Seating* seats){
    constexpr double pitch=.47;
    const double w=n*pitch;
    m.box(Seal,{x,k*1.147,1.568},{w-.086,.58,.113});
    for(int r:{-1,1}){
        m.beam(Alloy,{x+w*.351*r,k*1.454,1.324},{x+w*.351*r,k*.858,1.579},.083,.078);
        guard(m,x+r*(w*.5+.027),k);
    }
    for(int j=0;j<n;j++){
        double d=x+(j+.5-n*.5)*pitch;
        // Alternating upholstery colours suggest one place per person.
        const Surface cloth=blue?(j%2?LilacWeave:IndigoWeave):
                              j==n/2?RiverWeave:j%2?GoldWeave:SandWeave;
        const double extra=std::min(j,n-j-1)*.023;
        upholster(m,cloth,{d,k*1.134,1.666},{.233,.344,.081},{.038,.079,.06},false);
        upholster(m,cloth,{d,k*1.364,2.004+extra},{.234,.113,.335+extra},{.071,.078,.091});
        if(seats)seats->push_back({{d,k*1.122,1.749},-k*pi*.5});
    }
    if(n==5){
        auto at=[&](double z,double y){return V{x+pitch*.5,k*y,z};};
        V u=at(1.64,.811);
        for(int i=1;i<=11;i++){
            double t=i/11.;
            V v=at(1.64+1.493*t,.811-.084*std::sin(t*pi));
            m.tube(Silver,u,v,.019,8);
            u=v;
        }
        m.tube(Silver,u,at(3.146,.998),.017,7);
        m.box(Alloy,at(1.566,.951),{.058,.319,.087});
    }
    hooks(m,x,w+.044,k,n,blue);
}

// The seats on each wall are fixed facing opposite ways. Each base
// includes a perforated heater box and a single armrest on the aisle.
void transverse(Model& m,double x,int k,Seating* seats){
    const double dir=k;
    auto p=[&](double d,double y,double z){return V{x+dir*d,k*y,z};};
    m.box(Body,p(0.,1.15,1.413),{.449,.551,.334});
    m.box(Iron,p(0.,.872,1.415),{.382,.022,.217});
    m.box(Body,p(0.,.85,1.411),{.386,.024,.044});
    for(int h=-5;h<=5;h++)
        m.box(Alloy,p(h*.033,.859,1.422),{.013,.014,.229});
    m.box(Silver,p(0.,1.149,1.58),{.447,.544,.028});
    upholster(m,CharcoalWeave,p(.021,1.161,1.68),{.243,.311,.102},{.041,.067,.058});
    upholster(m,CharcoalWeave,p(-.212,1.161,2.019),{.102,.312,.373},{.053,.071,.074});
    for(int n:{-1,1}){
        double y=1.161+n*.286;
        m.tube(Console,p(-.234,y,2.227),p(-.234,y,2.412),.014,9);
        m.tube(Console,p(-.234,y,2.412),p(-.234,y-n*.051,2.469),.014,9);
    }
    m.tube(Console,p(-.234,.926,2.469),p(-.234,1.396,2.469),.014,9);
    m.beam(Console,p(.169,.859,1.644),p(.112,.84,1.915),.045,.049);
    upholster(m,Console,p(-.033,.84,1.923),{.181,.043,.039},{.027,.024,.029},false);
    if(seats)seats->push_back({p(.016,1.153,1.784),k>0?0.:pi});
}

void counter(Model& m,double x,int k,double width){
    if(k>0){
        m.box(Shell,{x,k*1.078,2.329},{width,.859,2.161});
        for(int n:{-1,1}){
            V panel{x+width*.219*n,.635,2.317};
            m.box(Iron,panel,{width*.426,.024,1.837});
            m.box(Shell,panel-V{0.,.014,0.},{width*.415,.027,1.816});
            m.box(Alloy,panel+V{n*.196,-.034,-.021},{.057,.039,.105});
            for(int j=0;j<6;j++)m.box(Iron,panel+V{0,-.031,-.629-.032*j},{.433,.014,.009});
        }
        return;
    }
    auto p=[&](double d,double y,double z){return V{x+d,y*k,z};};
    m.box(Shell,p(0,1.225,1.724),{width,.537,.941});
    m.box(Silver,p(0,1.112,2.171),{width+.017,.768,.065});
    m.box(Linen,p(0,1.113,2.206),{width,.766,.015});
    m.box(Shell,p(-.298,1.168,2.259),{.622,.648,.096});
    m.box(Iron,p(-.298,1.238,2.311),{.326,.124,.007});
    for(int i=-1;i<=1;i++){
        V socket=p(-.298+i*.182,.837,2.267);
        m.box(CabSlate,socket,{.116,.018,.072});
        m.box(Seal,socket+V{0,.012,0},{.042,.011,.028});
        m.box(Alloy,socket+V{0,.017,.005},{.037,.005,.006});
        m.box(Seal,p(-.298+i*.182,.957,2.313),{.043,.067,.012});
    }
    for(double y:{.779,1.424})
        m.tube(Silver,p(-width*.5+.103,y,2.231),p(width*.5-.103,y,2.231),.016,10);
    m.tube(Silver,p(-width*.5+.099,.763,2.229),p(-width*.5+.099,.922,3.136),.024,10);
}

}

void seating(Model& m,const Spec& s,int car,int gap,int k,double a,double b,Seating* seats){
    const auto role=roleOf(s,car);
    const double x=-(a+b)*.5,w=b-a;
    if(role!=Car::Coach && gap==4){
        counter(m,x,k,w-.227);
        return;
    }
    if(access(role,gap,k)){
        if(role==Car::Coach){
            bay(m,k,x,w-.154);
            hooks(m,x,1.419,k,3,false);
        }else{
            bench(m,-a-.627,k,2,false,seats);
            bay(m,k,-b+.883,1.606);
            hooks(m,-b+.883,1.606,k,3,false);
        }
        return;
    }
    if(single(car,gap)){
        for(int i=-1;i<=1;i++)transverse(m,x+i*.907,k,seats);
        for(int n:{-1,1})guard(m,x+n*1.384,k);
        hooks(m,x,2.806,k,6,false);
        return;
    }
    bench(m,x,k,gap==0 || gap==4?3:5,priority(role,gap),seats);
}
}
