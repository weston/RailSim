#include "Shima.h"
#include "Express.h"

namespace rail::shima {
// Six panes above a dark, sharply folded light mask. The perpendicular
// crease changes to two diagonal seams as it passes the cab transom.
V point(double y,double z,double outward){
    const double a=std::abs(y);
    const double tip=.076+.478*(z-1.158);
    const double facet=std::max(0.,a-.642)*.744+.053*a;
    const double bonnet=.121+.563*std::abs(a-.078)+.141*(1.15-z);
    const double u=std::clamp((z-.934)/(.237+a*.178),0.,1.);
    const double rake=std::lerp(bonnet,tip+facet,u);
    const double cap=express::round(std::clamp((z-3.424)/.737,0.,1.));
    return {-std::min(rake+.594*cap,seam-.036)+outward,y,z};
}
namespace {
double crown(double y){
    return 3.79+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
}
// Breaks in the slope and the group of three lamps line up at a single
// vertex on the cheek. Build them from the same transverse stations.
double edge(double y,int i){
    const double a=std::abs(y);
    const auto knee=std::max(0.,a-.642);
    const auto shoulder=std::min(1.,knee/.91);
    switch(i){
        case 0:return .954;
        case 1:return 1.148+.269*a+.174*knee;
        case 2:return 1.586+.261*a+.083*knee;
        case 3:return 1.653+.261*a+.083*knee;
        case 4:return 2.441;
        case 5:return 3.094-.026*a;
        case 6:return 3.164-.065*shoulder;
        case 7:return 3.185-.065*shoulder;
        case 8:return 3.233-.065*shoulder;
        case 9:return 3.382-.026*a;
        case 10:return 3.588-.068*a*a;
        case 11:return 3.968-.179*a*a;
        case 12:return 4.018-.179*a*a;
        case 13:return crown(y);
        default:return 0.;
    }
}
Surface front(double a,int i){
    if(i==0)return Body;
    if(i<=2)return Seal;
    if(i==12)return Paint;
    if(i==11 || a>1.573 || i==7)return Seal;
    return Glazing;
}
void canopy(Model& m){
    constexpr double strips[]={0.,.283,.496,.642,.887,1.145,1.394,1.506,1.573,1.613,1.64,1.65};
    for(int k:{-1,1})for(size_t j=1;j<std::size(strips);j++){
        double a=k*strips[j-1],b=k*strips[j];
        if(k<0)std::swap(a,b);
        for(int i=0;i<13;i++){
            auto p=[](double y,int n){return point(y,edge(y,n),0.);};
            m.quad(front(std::abs((a+b)/2),i),p(a,i),p(b,i),p(b,i+1),p(a,i+1));
        }
        auto r=point(a,crown(a),0),t=point(b,crown(b),0);
        m.quad(Paint,r,t,{-seam,b,t.z},{-seam,a,r.z});
    }
    for(int k:{-1,1}){
        // A tapered lookout window between the last forward light and
        // the driver's narrow door.
        auto ring=[&](int j,double u){
            auto p=point(1.65*k,edge(1.65,j),0);
            return V{std::lerp(p.x,-seam,u),p.y,p.z};
        };
        constexpr double edges[]={0.,.109,.173,.891,.935,1.};
        for(int i=0;i<13;i++)for(int j=0;j<5;j++){
            const auto a=edges[j],b=edges[j+1];
            auto color=i<=1?Body:i<3?Stripe:Paint;
            if(j>0 && j<4 && i>=3 && i<=7)color=j==2 && i!=7?Glazing:Seal;
            if(i<=1)color=Body;
            m.quad(color,ring(i,a),ring(i,b),ring(i+1,b),ring(i+1,a));
        }
    }
}
void brow(Model& m,const express::Hull& h,int k,bool rear){
    auto line=[&](double a,double z,double b,double t,double r=.036){
        h.line(m,Seal,k*a,z,k*b,t,r,.012);
        h.line(m,Iron,k*a,z,k*b,t,r*.331,.012+r);
    };
    line(.642,edge(.642,1),.642,3.054);
    line(.642,3.054,.704,3.194);
    line(.704,3.194,1.285,3.692);
    line(.642,edge(.642,0),.642,edge(.642,1),.009);
    line(.0,edge(0.,2),.449,edge(.449,2),.013);
    line(.449,edge(.449,2),.646,1.949,.014);
    h.line(m,Seal,k*.012,3.209,k*.647,3.209,.034,.014);
    h.line(m,Seal,k*.719,3.204,k*1.571,3.135,.027,.008);
    h.line(m,Silver,k*.72,3.191,k*1.563,3.121,.009,.026);
    auto light=[&](double a,double z){return point(k*a,z,.014);};
    m.quad(Iron,light(.776,1.456),light(1.446,1.748),light(1.287,1.947),light(.933,1.782));
    m.quad(Console,light(.813,1.51),light(1.391,1.76),light(1.277,1.868),light(.928,1.722));
    for(double y:{.997,1.225})h.projector(m,k*y,1.638+.454*(y-.997),.058,rear?Iron:Light,.036);
}
void apron(Model& m,bool rear){
    // The side blades overhang the dark recessed drawbar. Marker bars
    // live below the crease, separate from the four upper headlamps.
    for(int k:{-1,1}){
        auto ring=[&](double y,int i){
            const double a=k*y;
            if(i==4)return point(a,.954,0.);
            if(i==3)return V{-.178-.61*y,a,.863};
            if(i==2)return V{-.243-.566*y,a,.618+.153*std::max(0.,y-.896)};
            if(i==1)return V{-.302-.568*y,a,.353+.122*std::max(0.,y-.893)};
            return V{-.355-.58*y,a,.226};
        };
        constexpr double cuts[]={.0,.464,.642,.919,1.142,1.493,1.65};
        for(int j=0;j<6;j++){
            const double a=cuts[j],b=cuts[j+1];
            for(int i=0;i<4;i++){
                if(j<=1 && (i==2 || i==3))continue;
                Surface color=i==0?Iron:i==2?Seal:Body;
                m.quad(color,ring(a,i),ring(b,i),ring(b,i+1),ring(a,i+1));
            }
            m.quad(Iron,ring(a,0),ring(b,0),{-seam,k*b,.226},{-seam,k*a,.226});
        }
        for(int i=0;i<4;i++){
            V p=ring(1.65,i),q=ring(1.65,i+1);
            m.quad(i?Body:Iron,p,{-seam,p.y,p.z},{-seam,q.y,q.z},q);
        }
        m.quad(Body,ring(.642,2),ring(.642,4),{-1.246,.642*k,.954},{-1.246,.642*k,.618});
        m.beam(rear?RedLight:Carmine,{-.773,.918*k,.752},{-1.077,1.458*k,.797},.032,.041);
        if(rear)m.lamps.push_back({{-.912,1.188*k,.775},.067,V{1,.564*k,0}.unit()});
    }
    m.box(Seal,{-1.239,0,.782},{.087,1.506,.374});
    m.box(Iron,{-.837,0,.775},{.837,.223,.142});
    m.box(Seal,{-.322,0,.792},{.225,.513,.244});
    m.box(Iron,{-.208,0,.814},{.136,.388,.128});
    m.box(Console,{-.134,0,.812},{.018,.232,.075});
    for(int k:{-1,1})m.tube(Alloy,{-.333,.19*k,.751},{-.196,.19*k,.751},.047,10);
}
}
void cab(Model& m,const Spec& s,bool rear){
    express::Hull h(s);
    canopy(m);
    for(int k:{-1,1})brow(m,h,k,rear);
    apron(m,rear);
    m.box(Console,{-2.275,0,1.093},{2.346,3.193,.114});
    // The driver sits below the observation floor, separated by a clear
    // screen and a glazed door at the top of the steps.
    m.box(CabSlate,{-3.866,0,1.624},{.084,3.096,.957});
    for(int k:{-1,1}){
        m.box(Seal,{-3.856,.579*k,2.946},{.06,.043,1.769});
        m.box(Glazing,{-3.88,1.069*k,2.952},{.017,.934,1.718});
        m.box(Silver,{-3.852,1.023*k,2.108},{.034,1.107,.02});
    }
    m.box(Glazing,{-3.869,0,2.952},{.022,1.118,1.722});
    m.box(Seal,{-3.865,0,3.839},{.07,3.121,.096});
    for(int j=0;j<3;j++)
        m.box(Console,{-3.419-.175*j,0,1.267+.24*j},{.176,.786,.24});
}
}
