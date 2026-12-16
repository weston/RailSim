#include "Engines.h"
#include "NumberPlate.h"
#include "Swallow.h"
#include <algorithm>

namespace rail {
namespace {
using enum Series;
const char* identity(Series id){
    switch(id){
        case D51:return "D51 1";
        case Gunma:return "D51 498";
        case Yamaguchi:return "D51 200";
        case C62:return "C62 2";
        case C11:return "C11 171";
        case C57:return "C57 1";
        case Hitoyoshi:return "58654";
        case Paleo:return "C58 363";
        case Ginga:return "C58 239";
        case C58:return "C58 1";
        case Mogul:return "8630";
        case Consolidation:return "9633";
        default:return "";
    }
}

// Spun covers and fittings. A band uses one open ring, with no hidden
// end caps between successive changes of radius.
void spin(Model& m,Surface mat,V start,V end,double r,double s,int n=24){
    V axis=(end-start).unit();
    V u=(std::abs(axis.z)>.8?V{1,0,0}:V{0,0,1}).cross(axis).unit();
    V v=axis.cross(u);
    auto at=[&](int j){return u*std::cos(2*pi*j/n)+v*std::sin(2*pi*j/n);};
    auto normal=[&](V radial){return (radial*(end-start).norm()+axis*(r-s)).unit();};
    for(int j=0;j<n;j++){
        V a=at(j),b=at(j+1),na=normal(a),nb=normal(b);
        m.smooth(mat,start+a*r,start+b*r,end+b*s,end+a*s,na,nb,nb,na);
    }
}
void bolt(Model& m,V p,V n,double r=.017){
    m.tube(Iron,p,p+n*(r*1.18),r*1.25,6);
    m.tube(Alloy,p+n*(r*1.18),p+n*(r*1.37),r*.884,6);
}
void lantern(Model& m,V p,double r,bool brass){
    V axis{1,0,0};
    m.box(Paint,p-V{.081,0,r+.045},{.284,r*.85,.168});
    m.tube(Iron,p-axis*.298,p-axis*.113,r*.857,24);
    spin(m,Paint,p-axis*.235,p-axis*.114,r*.926,r*1.252);
    m.tube(Paint,p-axis*.115,p,r*1.248,36);
    m.tube(brass?Stripe:Alloy,p,p+axis*.028,r*1.282,36);
    m.tube(Seal,p+axis*.028,p+axis*.039,r*1.157,36);
    spin(m,Silver,p+axis*.04,p+axis*.009,r*1.096,r*.81,36);
    m.tube(Light,p+axis*.041,p+axis*.047,r*.906,32);
    m.lamps.push_back({p+axis*.047,r*.906});
    for(double y:{-r,r})m.tube(Iron,p+V{-.034,y,0},p+V{-.037,y*1.42,0},r*.117,9);
    m.tube(Paint,p+V{-.127,0,r},p+V{-.127,0,r*1.43},r*.31,10);
}

void smokebox(Model& m,const Spec& s,double h,double r){
    const bool early=s.bodySeries()==Mogul||s.series==Consolidation;
    auto barrel=[&](Surface mat,double from,double to,double radius){
        m.tube(mat,{-from,0,h},{-to,0,h},radius,56);
    };
    barrel(Paint,1.207,s.nose()+.13,r);
    barrel(Iron,1.174,1.243,1.018*r);
    barrel(Paint,1.126,1.197,r*.956);
    barrel(Rubber,1.113,1.127,.852*r);
    // Dished circular door with working-clearance hinge dogs, catch
    // straps, the small wheel and the T handle behind the wheel.
    for(int i=0;i<9;i++){
        auto depth=[](double t){return -1.115+.164*std::sqrt(1.-t*t*.991);};
        double a=i/9.,b=(i+1)/9.;
        spin(m,Paint,{depth(b),0,h},{depth(a),0,h},b*r*.816,a*r*.816,56);
    }
    for(int j=0;j<40;j++){
        double a=j*pi/20.;
        V p{-1.14,.909*r*std::cos(a),h+.909*r*std::sin(a)};
        m.tube(Iron,p,p+V{.037,0,0},.013,6);
        if(j%5==0 && std::sin(a)<.5){
            double y=r*std::cos(a),z=r*std::sin(a);
            m.beam(Iron,{-1.107,y*.975,h+z*.975},{-.972,y*.749,h+z*.749},.051,.036);
            bolt(m,{-.974,y*.744,h+z*.744},{1,0,0},.016);
        }
    }
    for(int side:{-1,1}){
        double z=h+.359*side*r;
        m.tube(Iron,{-1.025,.756*r,z-.111},{-1.025,.756*r,z+.111},.047,10);
        m.beam(Paint,{-.968,.486*r,z},{-1.013,.903*r,z},.075,.058);
        for(double y:{.51,.844})bolt(m,{y<.6?-.944:-.978,y*r,z},{1,0,0});
    }
    for(int i=0;i<28;i++){
        auto bar=[&](int j){double a=.203+j*(pi-.406)/28.;return V{-1.052,r*.909*std::cos(a),h+r*.909*std::sin(a)};};
        m.tube(early?Stripe:s.degoichi()?Silver:Alloy,bar(i),bar(i+1),s.degoichi()?.021:.016,6);
        if(i%7==0)m.tube(Iron,bar(i)-V{.079,0,0},bar(i),.019,6);
    }
    V center{-.84,0,h};
    m.tube(Iron,center-V{.143,0,0},center,.055,14);
    for(int i=0;i<32;i++){
        auto rim=[&](int j){double a=j*pi/16;return center+V{0,.116*std::cos(a),.116*std::sin(a)};};
        m.tube(Stripe,rim(i),rim(i+1),.014,6);
        if(i%8==4)m.tube(Stripe,center,center+(rim(i)-center)*1.641,.013,7);
    }
    m.tube(Alloy,center-V{.036,0,0},center+V{.034,0,0},.038,8);
    if(s.series==Gunma){
        for(V lever: {V{-.892,0,h-.313},V{-.892,-.214,h-.244}}){
            m.tube(Stripe,{-.896,0,h},lever,.016);
            m.tube(Stripe,lever,lever+V{.051,0,0},.026);
        }
    }else m.tube(Silver,{-.879,0,h-.006},{-.896,0,h-.331},.023);
    bool red=s.series==Consolidation || s.series==Yamaguchi;
    if(s.degoichi()){
        // Cast plate with the small works line below the engine number.
        const V centre{-.955,0,h+.446};
        m.box(Iron,centre,{.089,.668,.327});
        m.box(Stripe,centre+V{.052,0,0},{.021,.644,.311});
        m.box(Rubber,centre+V{.065,0,0},{.013,.617,.281});
        numberPlate(m,centre+V{.073,0,.032},{1,0,0},{0,1,0},"D511",.149,Stripe,Rubber,false);
        numberPlate(m,centre+V{.073,0,-.09},{1,0,0},{0,1,0},"1936",.031,Stripe,Rubber,false);
        for(double y:{-.513,.513}){
            m.tube(Iron,{-1.023,y,h-.108},{-.946,y,h-.108},.022,8);
            m.tube(Iron,{-1.023,y,h+.108},{-.946,y,h+.108},.022,8);
            m.tube(Paint,{-.946,y,h-.108},{-.946,y,h+.108},.015,9);
        }
        // Power lead to the smaller lamp on the driver's side.
        m.tube(Paint,{-1.206,-.697,h+.594},{-1.206,-.697,h+r+.121},.022,8);
        m.tube(Paint,{-1.206,-.697,h+r+.121},{-1.206,-.369,h+r+.121},.022,8);
    }else numberPlate(m,{-.933,0,h+.374},{1,0,0},{0,1,0},identity(s.series),
        s.series==C11 || s.series==Gunma || s.bodySeries()==C58 || s.series==Yamaguchi?.123:.139,
        Stripe,red?Carmine:Rubber);
    lantern(m,{-.914,0,h+r+.186},early?.184:.159,s.bodySeries()==Mogul);
    if(s.series!=Yamaguchi && (s.bodySeries()==D51||s.series==C62||red))lantern(m,{-1.032,-.35,h+r+.181},red?.136:.108,false);
    if(s.series==Gunma || s.series==Yamaguchi){
        // Curved hood over the main lamp, clear of the smaller backup.
        auto edge=[&](double a,double x){
            return V{x+.096*std::sin(a),.218*std::cos(a),h+r+.186+.218*std::sin(a)};
        };
        for(int j=0;j<18;j++){
            double a=.193+j*.153,b=a+.153;
            m.quad(Paint,edge(a,-1.064),edge(a,-.875),edge(b,-.875),edge(b,-1.064));
            m.tube(Iron,edge(a,-.875),edge(b,-.875),.009,5);
        }
    }
    if(s.series==Consolidation){
        for(int k:{-1,1}){
            m.tube(Paint,{-.701,k*1.234,1.551},{-.701,k*1.234,2.408},.03,8);
            m.box(Iron,{-.681,k*1.234,2.373},{.06,.236,.113});
            for(int i=-2;i<=2;i++)
                m.box(i%2?Linen:Carmine,{-.645,k*1.234+.043*i,2.373},{.014,.042,.061});
        }
    }
}


// A streamlined fairing is a rounded longitudinal capsule. Its feet are
// buried in the boiler jacket to avoid a flat slab between the domes.
void bonnet(Model& m,double x,double floor,double span,double width,double height){
    // Build each hemispherical end separately and join the straight
    // flanks. The ends share the same slope as the centre section.
    auto rim=[&](int k,double a,int sign){
        double u=k*pi/32.;
        return V{x+sign*((span-width)*.5+width*.5*std::sin(a)*std::sin(u)),
                 width*.5*std::sin(a)*std::cos(u),floor+height*std::cos(a)};
    };
    auto norm=[&](int k,double a,int sign){
        return V{sign*height*std::sin(a)*std::sin(k*pi/32.),
                 height*std::sin(a)*std::cos(k*pi/32.),width*.5*std::cos(a)}.unit();
    };
    for(int k:{-1,1})for(int j=0;j<12;j++){
        double a=j*pi/24.,b=(j+1)*pi/24.;
        for(int i=0;i<32;i++){
            int p=k>0?i+1:i,q=k>0?i:i+1;
            m.smooth(Paint,rim(p,a,k),rim(p,b,k),rim(q,b,k),rim(q,a,k),
                     norm(p,a,k),norm(p,b,k),norm(q,b,k),norm(q,a,k));
        }
        int north=k>0?0:32;
        V n0=norm(north,a,1),n1=norm(north,b,1);
        m.smooth(Paint,rim(north,a,-k),rim(north,a,k),rim(north,b,k),rim(north,b,-k),n0,n0,n1,n1);
    }
    m.box(Paint,{x,0,floor-.172},{span-width,width,.346});
    for(int k:{-1,1}){
        V p{x+k*(span-width)*.5,0,floor};
        m.tube(Paint,p-V{0,0,.345},p,width*.5,32);
        m.tube(Iron,p-V{0,0,.18},p-V{0,0,.155},width*.506,32);
        m.box(Iron,{x,k*width*.501,floor-.167},{span-width,.02,.038});
    }
}

void stackAndDomes(Model& m,const Spec& s,double h,double r){
    bool early=s.bodySeries()==Mogul||s.series==Consolidation;
    double L=s.nose();
    // The lip follows the emission point used by the exhaust renderer.
    auto shaft=[&](Surface metal,double base,double z,double low,double high){
        spin(m,metal,{-2.28,0,base},{-2.28,0,z},low,high,36);
    };
    double collar=early?.222:s.series==C62?.306:.273;
    double base=h+r-.082;
    shaft(Paint,base-.19,base+.083,collar*1.77,collar*1.071);
    shaft(Iron,base+.08,base+.142,collar*1.173,collar*1.173);
    shaft(Paint,base+.142,4.072,collar,collar*.962);
    shaft(Paint,4.068,4.18,collar*.962,collar*1.262);
    shaft(early || s.series==Yamaguchi?Stripe:Iron,4.158,4.21,collar*1.284,collar*1.284);
    shaft(Paint,4.204,4.242,collar*1.239,collar*1.125);
    shaft(Rubber,4.241,4.238,collar*1.124,collar*.842);
    shaft(Iron,4.238,3.978,collar*.842,collar*.806);
    m.tube(Shadow,{-2.28,0,3.953},{-2.28,0,3.976},collar*.806,32);
    if(s.series==D51){
        bonnet(m,-L*.513,base+.336,L*.776,.882,.259);
        if(s.degoichi()){
            // Section joints over the longitudinal feedwater heater
            // and the broad inspection plates on the sand box.
            for(double d:{3.048,5.248,7.778}){
                auto edge=[&](int j){
                    double t=j*pi/26.;
                    return V{-d,.443*std::cos(t),base+.335+.262*std::sin(t)};
                };
                for(int j=0;j<26;j++)m.tube(Iron,edge(j),edge(j+1),.009,6);
                for(double y:{-.445,.445})m.tube(Iron,{-d,y,base+.012},{-d,y,base+.338},.01,6);
            }
            for(double d:{5.775,7.067}){
                const V a{-d,0,base+.513};
                m.tube(Iron,a,a+V{0,0,.103},.214,24);
                m.tube(Paint,a+V{0,0,.101},a+V{0,0,.13},.237,24);
                m.box(Alloy,a+V{0,0,.141},{.133,.023,.022});
            }
        }
        for(int side:{-1,1}){
            double y=.443*side;
            for(int i=0;i<21;i++){
                V p{-L*.224-.257*i,y,base+.156};
                m.tube(Iron,p,p+V{0,side*.024,0},.012,5);
            }
        }
    }else if(s.series==Gunma || s.series==Yamaguchi){
        // On the standard D51, the heater sits transversely ahead of
        // the stack. Leave clear daylight up to the separate sand dome.
        const V heater{-1.565,0,h+r+.086};
        const V side{0,1,0};
        m.tube(Paint,heater-side*.784,heater+side*.784,.224,36);
        for(double k:{-1.,1.}){
            V dir=side*k;
            m.tube(Iron,heater+dir*.727,heater+dir*.761,.239,36);
            m.tube(Stripe,heater+dir*.662,heater+dir*.711,.229,36);
            m.tube(Iron,heater+dir*.766,heater+dir*.812,.211,36);
            m.tube(Paint,heater+dir*.811,heater+dir*.824,.183,36);
            for(int i=0;i<12;i++){
                double a=pi*i/6.;
                bolt(m,heater+dir*.812+V{.193*std::cos(a),0,.193*std::sin(a)},dir,.011);
            }
            V joint=heater+dir*.83;
            m.tube(Iron,joint-dir*.029,joint+dir*.082,.092,16);
            m.tube(Iron,joint+dir*.069,{-1.776,k*.939,h+.404},.057,12);
            m.tube(Paint,{-1.776,k*.939,h+.404},{-2.56,k*.889,h+.252},.064,12);
            m.box(Paint,{heater.x,.472*k,base+.018},{.334,.137,.319});
        }
        double cx=-L*.554;
        bonnet(m,cx,base+.336,2.433,.934,.259);
        for(double x:{cx-.51,cx+.51}){
            m.tube(Iron,{x,0,base+.503},{x,0,base+.608},.186,24);
            m.tube(Paint,{x,0,base+.602},{x,0,base+.625},.204,24);
        }
        for(double k:{-1.,1.})for(int i=0;i<4;i++){
            const V p{cx+.493-.173*i,k*.455,base+.264};
            m.tube(Iron,p,p+V{0,k*.086,0},.052,12);
            m.tube(Stripe,p+V{0,k*.055,0},p+V{0,k*.071,0},.053,12);
        }
    }else if(early||s.series==C11){
        double u=s.series==Consolidation?.468:.406;
        bonnet(m,-L*.45,base+.252,u*2.13,u*2.,s.bodySeries()==Mogul?.34:.327);
        bonnet(m,-L*.685,base+.221,.797,.715,.299);
        if(early){
            m.tube(Stripe,{-L*.45,0,base+.012},{-L*.45,0,base+.058},u+.008,28);
            m.tube(Stripe,{-L*.685,0,base+.018},{-L*.685,0,base+.047},.363,28);
        }
    }else{
        double span=s.series==C62?2.75:s.series==C57?2.249:1.912;
        double floor=base+(s.series==C62?.219:.338);
        bonnet(m,-L*.564,floor,span,.794,s.series==C62?.224:.307);
        for(int k:{-1,1}){
            double t=-L*.564+k*(span*.5-.439);
            m.tube(Iron,{t,0,floor+.174},{t,0,floor+.307},.145,16);
            m.tube(Paint,{t,0,floor+.307},{t,0,floor+.345},.164,20);
        }
    }
    for(double y:{-.13,.13}){
        V p{-L+.831,y,h+r};
        m.tube(Iron,p-V{0,0,.063},p+V{0,0,.231},.106,14);
        m.tube(Stripe,p+V{0,0,.218},{p.x,y,4.022},.061,14);
        m.tube(Stripe,{p.x,y,3.934},{p.x,y,4.044},.087,14);
    }
    for(double x=1.561;x<L;x+=1.31){
        Surface metal=((s.series==C57||s.bodySeries()==Mogul) && x>2.6)?Stripe:Iron;
        spin(m,metal,{-x,0,h},{-x-.047,0,h},r+.017,r+.017,48);
    }
}


// A pair of thin plates with a turned edge. The small swept plates on
// the C57 leave the compressor visible underneath.
// Cast phoenixes fitted at Umekoji. The neck is always towards the
// smokebox. A narrow ridge on every feather catches a moving highlight.
void phoenix(Model& m,int side){
    V bird{-2.52,side*1.271,2.58},out{0,double(side),0};
    auto plume=[&](V a,V b,V c,V d,double width){
        auto point=[&](double t){
            double u=1.-t;
            V p=a*(u*u*u)+b*(3.*u*u*t)+c*(3.*u*t*t)+d*(t*t*t);
            return bird+V{p.x,0,p.y};
        };
        V left{},ridge{},right{};
        for(int j=0;j<=16;j++){
            double t=j/16.;
            V p=point(t),dp=(point(t+.001)-point(t-.001)).unit();
            V v=V{dp.z,0,-dp.x}*(width*(.185+.9*std::pow(std::sin(t*pi),.51)));
            V q=p+out*(.006+.37*v.norm());
            if(j){
                m.quad(Stripe,left,p+v,q,ridge);
                m.quad(Stripe,ridge,q,p-v,right);
                for(int k:{-1,1}){
                    V a0=k<0?right:left,b0=p+v*k;
                    m.quad(Bronze,a0,b0,b0-out*.048,a0-out*.048);
                }
            }
            left=p+v;right=p-v;ridge=q;
        }
    };
    for(int j=0;j<4;j++){
        plume({-.06,.024-j*.052},{-.25-.027*j,.3-j*.083},
              {-.278-.126*j,-.285-j*.223},{-.553-.149*j,.142-.121*j},.033);
        plume({-.08+.054*j,.023},{-.042+.048*j,.185},
              {-.353+.059*j,.278+j*.075},{-.211+.093*j,.435+j*.065},.029);
        plume({.106-.034*j,-.044},{.107-.051*j,-.123},
              {.218-.092*j,-.152-.049*j},{.341-.103*j,-.115-.084*j},.025);
    }
    plume({.07,-.029},{.326,.019},{.054,.433},{.299,.492},.042);
    plume({.246,.471},{.293,.543},{.343,.486},{.394,.442},.026);
    for(int i=0;i<3;i++)plume({.278,.51},{.24,.53},{.25,.59},{.204+.038*i,.57+.022*i},.012);
    for(int i=-2;i<=2;i++){
        V p=bird+V{.041*i,0,-.008-.008*std::abs(i)};
        m.tube(i%2?Bronze:Stripe,p-out*.009,p+out*.033,.047,10);
    }
    V eye=bird+V{.302,0,.494};
    m.tube(BoilerBlack,eye+out*.018,eye+out*.027,.009,9);
}

void deflectors(Model& m,Series id,int side,bool ceremonial){
    if(id==Mogul || id==Consolidation)return;
    const double front=id==C58?-1.76:id==C57?-1.375:id==Gunma?-.883:-1.24;
    const double rear=id==C11?-3.264:id==C58?-3.69:id==C62?-4.322:-4.044;
    const double low=id==C57?2.314:id==C11?2.19:1.763;
    const double high=id==C62?3.798:id==C11?3.297:id==D51?3.657:id==Gunma?3.762:3.537;
    const double y=side*1.224;
    V a{front-.151,y,low},b{front,y,low+.218},c{front,y,high-.394};
    V d{front-.377,y,high},e{rear,y,high},f{rear,y,low};
    if(id==Paleo){
        // Short, floating smoke deflectors. Two thin legs carry each
        // rolled plate, leaving the steam pipe and the valve gear in view.
        V root{-1.278,y,2.51},top{-1.629,y,3.565},aft{-3.896,y,3.565};
        const V hem{-3.622,y,2.455},lip{0,-side*.126,.121};
        const V toe{-1.221,y,2.649},nose{-1.221,y,3.145};
        m.quad(Paint,root,toe,nose,top);
        m.quad(Paint,root,top,aft,hem);
        m.quad(Iron,top,top+lip,aft+lip,aft);
        V border[]={root,toe,nose,top,top+lip,aft+lip,aft,hem,root};
        for(int j=0;j<8;j++)m.tube(Iron,border[j],border[j+1],.019,8);
        for(double x:{-1.74,-3.136}){
            m.beam(Paint,{x+.127,y,1.742},{x,y,2.537},.084,.054);
            m.beam(Iron,{x,y,3.415},{x-.105,y*.407,3.32},.037,.048);
            for(double z:{2.56,2.645})m.tube(Alloy,{x,y,z},{x,y+.034*side,z},.019,8);
        }
        for(int j=0;j<18;j++){
            auto p=top+(aft-top)*((j+.5)/18.)-V{0,0,.051};
            m.tube(Iron,p,p+V{0,side*.021,0},.011,7);
        }
        return;
    }
    if(id==Gunma){
        // Folded head and swept bottom edge. There is no square
        // maintenance hatch over the cylinder on these plates.
        a.z=1.519;b.z=1.635;c.z=high-.556;d.x-=.223;
        V g{front-1.023,y,low+.335};
        m.quad(Paint,a,b,c,d);m.triangle(Paint,a,d,g);m.quad(Paint,g,d,e,f);
        V up{0,-.101*side,.162};
        m.quad(Iron,d,d+up,e+up,e);
        V path[]={a,b,c,d,d+up,e+up,e,f,g,a};
        for(int j=0;j<9;j++)m.tube(Iron,path[j],path[j+1],.017,8);
        for(double x:{front-.689,rear+.211}){
            m.beam(Iron,{x,y,high-.151},{x,.685*side,3.048},.041,.041);
            m.beam(Paint,{x,y,low+.344},{x,side*1.191,1.754},.07,.063);
        }
        for(int i=0;i<16;i++){
            V p=d+(e-d)*((i+.5)/16.);
            p.z-=.037;
            m.tube(Iron,p,p+V{0,.019*side,0},.011,6);
        }
        return;
    }
    if(id==C57){
        f.x+=.28;d.x-=.032;c.x-=.146;
        f.z+=.338;
    }
    m.quad(Paint,a,b,c,d);m.quad(Paint,a,d,e,f);
    V path[]={a,b,c,d,e,f,a};
    for(int i=0;i<6;i++)
        m.tube(i<4 && id==C57?Silver:Iron,path[i],path[i+1],i==3?.031:.021,8);
    for(int i=0;i<17;i++){
        V p=a+(f-a)*((i+.5)/17.);
        p.z+=.049;
        m.tube(Alloy,p,p+V{0,side*.023,0},.012,6);
    }
    for(double x:{rear+.254,front-.548}){
        m.beam(Iron,{x,y,low+.073},{x,side*1.267,1.751},.056,.044);
        m.beam(Iron,{x,y,high-.29},{x,side*.609,3.024},.043,.043);
    }
    m.beam(Iron,{rear,y+side*.011,high-.502},{front-.021,y+side*.011,high-.502},.023,.027);
    if(id==C62){
        swallow::emblem(m,side,y);
    }else if(ceremonial){
        phoenix(m,side);
        for(double x:{front-.062,rear+.067})
            m.tube(Silver,{x,y+.033*side,low+.074},{x,y+.033*side,high-(x>front-.1?.428:.081)},.016,8);
    }else if(id==D51 || id==C58){
        double x=(front+rear)*.5;
        m.box(Iron,{x,y+.016*side,2.256},{.648,.019,.449});
        m.box(Paint,{x,y+.032*side,2.256},{.584,.016,.396});
        m.box(Alloy,{x,y+.056*side,2.342},{.147,.042,.026});
        for(double u:{-.229,.229})m.box(Iron,{x+u,y+.041*side,2.048},{.101,.041,.061});
    }
}


// A ceremonial pair of Japanese flags. The white fabric and the disc
// are sampled on one rippled surface, with the poles crossing below.
void parade(Model& m){
    for(int k:{-1,1}){
        V a{-.507+.024*k,.986*k,1.337},b{-.65+.024*k,-.972*k,3.762};
        m.tube(Silver,a,b,.018,10);
        m.tube(Stripe,b,b+(b-a)*.027,.037,12);
        V ball=b+(b-a)*.029;
        m.tube(Stripe,ball-V{.027,0,0},ball+V{.036,0,0},.051,18);
        for(double v:{.027,.145,.268}){
            V p=b+(a-b)*v;
            m.tube(Stripe,p,p+(a-b)*.009,.029,9);
        }
        auto flag=[&](double u,double v,double offset){
            return b+(a-b)*(.027+.248*v)+V{.074*u*std::sin(9*u+2*v)+offset,-k*(.29+.166*v)*u,-.751*u-.042*std::sin(pi*u)};
        };
        for(int i=0;i<24;i++)for(int j=0;j<6;j++){
            double u=i/24.,v=j/6.;
            m.quad(Shell,flag(u,v,0),flag(u+1./24,v,0),flag(u+1./24,v+1./6,0),flag(u,v+1./6,0));
        }
        auto emblem=[&](int i,double r){
            double t=i*pi/16.;
            return flag(.5+.23*r*std::cos(t),.5+.281*r*std::sin(t),.009);
        };
        for(int i=0;i<32;i++){
            m.triangle(Carmine,emblem(i,0),emblem(i,.5),emblem(i+1,.5));
            m.quad(Carmine,emblem(i,.5),emblem(i,1),emblem(i+1,1),emblem(i+1,.5));
        }
    }
    const V center{-.363,0,1.929},forward{1,0,0};
    m.tube(Bronze,center-forward*.197,center,.234,48);
    for(int j=0;j<16;j++){
        double a=j*pi/8.;
        V v{0,std::cos(a),std::sin(a)},n{0,-v.z,v.y};
        auto tip=[&](int i){
            double t=pi*i/8.;
            return center+v*(.231+.044*std::sin(t))+n*(.044*std::cos(t));
        };
        V root=center+v*.021,ridge=center+v*.217+forward*.032;
        m.triangle(Stripe,root,tip(0),ridge);
        m.triangle(Stripe,root,ridge,tip(8));
        for(int k=0;k<8;k++){
            V a0=tip(k),b0=tip(k+1);
            m.triangle(Stripe,ridge,a0,b0);
            m.quad(Bronze,a0,b0,b0-forward*.047,a0-forward*.047);
        }
    }
    m.tube(Bronze,center,center+forward*.036,.072,20);
    for(int j=0;j<5;j++){
        double t=pi*.5+j*pi*.4;
        V c=center+V{.032,.036*std::cos(t),.036*std::sin(t)};
        m.tube(Stripe,c,c+forward*.019,.027,14);
    }
    m.tube(Bronze,center+forward*.032,center+forward*.059,.021,12);
}
} // namespace

void steamBoiler(Model& m,const Spec& s){
    const double r=steamLayout(s.series).barrel,h=2.425+r*.25;
    smokebox(m,s,h,r);
    stackAndDomes(m,s,h,r);
    if(!s.yamaguchi() && s.series!=Yamaguchi)for(int side:{-1,1})deflectors(m,s.series==Ginga?C58:s.series==Hitoyoshi?Mogul:s.series,side,s.series==C58);
    if(s.series==Series::C58)parade(m);
}
namespace {
void bunker(Model& m,const Spec& s,Model& frame){
    const auto gear=steamLayout(s.series);
    double start=s.nose()+2.908;
    double length=s.length()-.166,span=length-start;
    double mid=-(start+length)*.5;
    const bool early=s.bodySeries()==Series::Mogul||s.series==Series::Consolidation;
    const double crown=s.series==Series::C62?3.636:s.bodySeries()==Series::D51?3.477:early?3.084:3.298;
    // A flared coal space over the forward part of the water tank.
    frame.box(Iron,{mid,0,.983},{span+.083,2.717,.162});
    m.box(Paint,{mid,0,2.698},{span,2.546,.113});
    for(int k:{-1,1}){
        double y=k*1.352;
        V a{-start,y,2.832},b{-start-.143,y,crown-.226},c{-start-.67,y,crown};
        V d{-start-span*.665,y,crown},e{-length+.455,y,2.839};
        m.quad(Paint,a,b,c,d);m.triangle(Paint,a,d,e);
        m.beam(Iron,a,b,.066,.053);
        for(auto edge:{std::pair{b,c},std::pair{c,d},std::pair{d,e}})
            m.beam(Paint,edge.first,edge.second,.093,.077);
        m.box(Iron,{mid,y,2.846},{span,.063,.062});
        m.box(Paint,{mid,y,1.091},{span,.111,.14});
        for(int i=0;i<=4;i++){
            double x=-start-.127-(span-.254)*i/4.;
            m.box(Paint,{x,y,1.782},{.071,.062,1.195});
            for(int j=0;j<6;j++)m.tube(Iron,{x,y,1.238+j*.216},{x,y+k*.043,1.238+j*.216},.019,6);
        }
        // Bearings, journal covers and the twin trolley spring packs
        // sit over the centres of the independent tender wheelsets.
        for(double axle:gear.tenderX(s)){
            frame.box(Iron,{axle,k*1.038,.581},{.336,.251,.347});
            frame.tube(Seal,{axle,k*.839,gear.tenderRadius},{axle,k*1.162,gear.tenderRadius},.185,15);
            frame.tube(Iron,{axle,k*1.162,gear.tenderRadius},{axle,k*1.192,gear.tenderRadius},.129,12);
            frame.box(Paint,{axle,k*1.201,.441},{.171,.051,.119});
            for(int j=0;j<4;j++){
                V p{axle,k*1.112,.693+j*.047};
                double half=.414-.041*j;
                for(int v:{-1,1})frame.beam(Iron,p,p+V{v*half,0,.047},.108,.028);
            }
        }
        if(s.series==Series::Hitoyoshi || s.umekoji() || s.kyuroku()){
            frame.box(Iron,{mid,k*1.057,.783},{span-.151,.164,.187});
            for(double axle:gear.tenderX(s))for(int dir:{-1,1}){
                V anchor{axle+.267*dir,k*1.127,.845};
                frame.beam(Iron,anchor,{axle+.173*dir,k*1.127,.275},.068,.107);
                frame.tube(Seal,anchor,anchor+V{0,k*.086,0},.06);
            }
        }else for(double center:{-s.nose()-4.17,-s.length()+1.64}){
            frame.box(Iron,{center,k*.973,.749},{2.31,.25,.151});
            frame.box(Alloy,{center,k*1.104,.782},{2.064,.025,.02});
            for(int side:{-1,1}){
                double x=center+side*.348;
                frame.beam(Iron,{center,k*1.091,.321},{x,k*1.091,.55},.119,.11);
                frame.tube(Iron,{x,k*1.091,.546},{x,k*1.091,.751},.116,10);
            }
        }
        m.tube(Silver,{-length+.117,y,2.316},{-length+.117,y,3.152},.024,7);
    }
    // Sloping coal bed under the loose top layer. The after end of the
    // deck remains clear for the water hatch and access ladder.
    for(int i=0;i<8;i++){
        auto p=[&](int j,int side){
            double a=j*.125-.5;
            return V{mid+span*(.074+a*.816),side*1.334,crown-.24-.97*a*a};
        };
        m.quad(Rubber,p(i,-1),p(i,1),p(i+1,1),p(i+1,-1));
    }
    for(double x:{mid+span*.482,mid-span*.334}){
        double top=crown-.482;
        m.box(Paint,{x,0,(2.653+top)*.5},{.118,2.658,std::max(.04,top-2.653)});
    }
    // Raised coal load. Brighter facets alternate with splintered pieces.
    for(int i=0;i<137;i++){
        double a=(i*47%139)/138.-.5,b=(i*31%139)/138.-.5;
        V p{mid+span*(.074+a*.747),b*2.131,crown-.173-.55*b*b-.634*a*a};
        m.tube(i%9==0?Iron:Rubber,p,p+V{.088*std::sin(i),.061*std::cos(i),.173},.133+(i%5)*.027,5);
    }
    m.box(Paint,{-length+.096,0,2.726},{.142,2.659,.448});
    numberPlate(m,{-length-.019,0,2.49},{-1,0,0},{0,-1,0},identity(s.series),.128);
    for(double y:{-.964,-.521})m.tube(Iron,{-length-.042,y,1.072},{-length-.042,y,3.051},.028,8);
    for(int j=0;j<9;j++)
        m.tube(Alloy,{-length-.048,-.965,1.169+j*.202},{-length-.048,-.519,1.169+j*.202},.023,8);
    m.tube(Paint,{-length+.631,0,2.733},{-length+.631,0,2.938},.298,24);
    m.tube(Alloy,{-length+.631,0,2.938},{-length+.631,0,2.978},.316,24);
}


void cabRoof(Model& m,const Spec& s){
    double L=s.nose(),half=s.halfWidth()+.133;
    bool early=s.bodySeries()==Series::Mogul || s.series==Series::Consolidation;
    double front=-L+(early?.52:.279),rear=-L-(early?2.972:2.758);
    auto arc=[&](double x,int j,double down){
        double y=(j-16.)/16.;
        return V{x,half*y,4.239-.175*y*y-down};
    };
    for(int j=0;j<32;j++){
        for(double down:{0.,.085})m.quad(Paint,arc(front,j,down),arc(rear,j,down),arc(rear,j+1,down),arc(front,j+1,down));
        for(double x:{rear,front})m.quad(Iron,arc(x,j,0.),arc(x,j,.085),arc(x,j+1,.085),arc(x,j+1,0.));
        for(double t:{front-.174,rear+.142}){
            V a=arc(t,j,-.007),b=arc(t,j+1,-.007);
            m.beam(Iron,a,b,.032,.014);
        }
    }
    for(int k:{-1,1}){
        m.tube(Iron,{front,k*half,4.029},{rear,k*half,4.029},.057,10);
        m.tube(Iron,{rear+.169,k*(half-.111),4.029},{rear+.169,k*(half-.111),1.27},.035,8);
        for(double z:{1.332,2.269,3.383,3.972}){
            int count=z>3.?19:7;
            for(int i=0;i<count;i++){
                V p{-L-.091-i*.134,k*(s.halfWidth()+.023),z};
                m.tube(Iron,p,p+V{0,k*.027,0},.014,6);
            }
        }
    }
    m.box(Paint,{-L-1.317,0,4.286},{1.035,1.172,.149});
    for(int i=0;i<7;i++)m.box(Iron,{-L-.983-i*.119,0,4.366},{.041,1.012,.026});
    m.box(Paint,{-L-1.412,0,4.403},{1.05,1.246,.037});
}

void frameWindow(Model& m,const Spec& s,int k){
    const double L=s.nose(),y=k*(s.halfWidth()+.035);
    const bool old=s.bodySeries()==Series::Mogul || s.series==Series::Consolidation;
    const Surface trim=old?Stripe:Iron;
    const double edge=k<0?2.234:.958;
    for(double z:{2.331,3.265}){
        m.box(Paint,{-L-edge*.5,y,z},{edge+.052,.115,.085});
        m.box(trim,{-L-edge*.5,y+k*.052,z},{edge,.027,.028});
    }
    for(double x:{.041,.916,edge-.019}){
        if(k>0 && x>.92)continue;
        m.box(Paint,{-L-x,y,2.805},{.084,.129,1.072});
        m.box(trim,{-L-x+.035,y+k*.058,2.798},{.019,.017,.897});
    }
    if(k<0){
        m.box(Paint,{-L-1.935,y,2.791},{.041,.113,.952});
        m.box(Silver,{-L-1.885,y+k*.061,2.612},{.039,.016,.155});
        m.box(Iron,{-L-1.598,y,1.593},{1.24,.046,.066});
        m.box(Iron,{-L-2.148,y,1.919},{.116,.082,.242});
    }
    m.box(Paint,{-L-edge*.5,y+k*.048,3.352},{edge+.095,.148,.056});
    for(double z:{2.831,3.655})
        m.box(trim,{-L-.021,k*1.058,z},{.167,.661,.064});
    for(double off:{.756,1.365})
        m.box(trim,{-L-.037,k*off,3.247},{.103,.052,.897});
    numberPlate(m,{-L-.489,y+k*.012,2.02},{0,double(k),0},{-double(k),0,0},
                identity(s.series),s.series==Series::C11?.111:.126,Stripe,s.series==Series::Yamaguchi?Carmine:Rubber);
    m.box(Iron,{-L-.49,y,1.69},{.369,.024,.105});
    for(double z:{1.672,1.706})m.box(Stripe,{-L-.49,y+k*.018,z},{.316,.013,.009});
}


void sideInstrument(Model& m,const Spec& s,int side){
    double L=s.nose();
    // Speedometer at the driver's seat, static pressure dial opposite.
    V center=speedDial(s)+V{.021,0,0};
    center.y*=side;
    V forward{1,0,0};
    auto disc=[&](Surface metal,double a,double b,double r){
        m.tube(metal,center+forward*a,center+forward*b,r,48);
    };
    disc(Iron,.017,.17,.151);
    disc(Stripe,.001,.039,.161);
    disc(Alloy,-.005,.001,.154);
    disc(Stripe,-.009,-.004,.15);
    disc(Seal,-.013,-.009,.138);
    instrumentFace(m,center-V{.014,0,0},.135,side>0?418:643,410,95);
    if(side<0){
        V hub=center-V{.021,0,0};
        m.beam(Iron,hub,hub+V{0,-.091,.063},.007,.005);
        m.tube(Stripe,hub,hub-forward*.018,.013,12);
    }
    for(double dy:{-.12,.12})for(double dz:{-.079,.079})
        bolt(m,center+V{-.01,dy,dz},forward*(-1.),.0054);
    for(double z:{2.681,2.785,2.888,3.035,3.52})
        bolt(m,{-L-.074,side*1.394,z},forward*(-1.),.017);
    V base=center+V{.076,0,-.153};
    const V foot{base.x,base.y,1.282};
    m.tube(Copper,base,foot,.022,9);
    m.tube(BoilerBlack,foot,foot+V{0,0,.026},.069,12);
    m.tube(Bronze,foot+V{0,0,.024},foot+V{0,0,.071},.043,6);
    m.tube(Bronze,base+V{0,0,.021},base-V{0,0,.058},.043,6);
    m.tube(Iron,base-V{0,0,.104},base-V{0,0,.144},.029,8);
    m.box(Paint,{-L-.059,1.041*side,2.474},{.046,.656,.068});
    m.box(BoilerBlack,{-L-.108,1.041*side,2.469},{.128,.108,.062});
    for(double z:{1.632,2.041}){
        V pin{base.x,base.y,z};
        m.tube(Iron,pin+V{0,0,.023},pin-V{0,0,.023},.037,12);
        m.tube(Alloy,pin,pin+forward*.061,.015,9);
    }
}
} // namespace

void steamCab(Model& m,const Spec& s,Model& frame){
    if(s.series!=Series::C11){
        cabRoof(m,s);
        bunker(m,s,frame);
    }
    for(int k:{-1,1}){
        frameWindow(m,s,k);
        sideInstrument(m,s,k);
    }
}
}
