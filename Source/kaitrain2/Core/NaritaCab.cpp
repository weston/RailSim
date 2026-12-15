#include "Narita.h"
#include "Express.h"
#include "NumberPlate.h"
#include "Coupler.h"

namespace rail::narita {
V point(double y,double z,double off){
    const double a=std::abs(y);
    // A flat central face for the split connecting door. The two
    // shoulders sweep back outside it, above the amber driving lights.
    const double edge=std::max(0.,a-.937);
    const double cheek=.031*a*a+.344*edge+.902*express::arc(y,1.248);
    const double rake=.381*express::ease((z-2.86)/1.322)+.129*express::ease((z-3.78)/.274);
    return {-.203-cheek-rake+off,y,z};
}
namespace {
double upper(double y){
    const double q=std::abs(y)/1.65;
    return 3.295+.7575*std::sqrt(std::max(0.,1.-q*q))-.062*express::ease((q-.48)/.351)*(1.-q);
}
double height(int i,double y){
    double a=std::abs(y);
    if(i==0)return .93;
    if(i==1)return 1.032;
    if(i==2)return 1.239;
    if(i==3)return 2.72;
    if(i==4)return 2.942;
    if(i==5)return 3.018;
    const double pane=3.106+.076*std::pow(a/1.65,2);
    if(i==6)return pane;
    constexpr double u[]={0.,.201,.443,.709,.838,.892,.94,.975,1.};
    return std::lerp(pane,upper(y),u[i-6]);
}
Surface front(int i,double y){
    if(i<=3)return y<.941?Stripe:Body;
    if(y>1.002)return Body;
    if(i>=6 && i<10 && y<.948)return Glazing;
    return Stripe;
}
V normal(V p){
    const auto a=point(p.y+.0001,p.z,0)-point(p.y-.0001,p.z,0);
    const auto b=point(p.y,p.z+.0001,0)-point(p.y,p.z-.0001,0);
    return a.cross(b).unit();
}
void crown(Model& m){
    constexpr double strips[]={0.,.29,.487,.676,.812,.875,.941,1.002,1.066,1.169,1.248,
        1.304,1.36,1.423,1.487,1.536,1.582,1.616,1.634,1.644,1.65};
    for(int k:{-1,1}){
        for(size_t j=1;j<std::size(strips);j++){
            double a=k*strips[j-1],b=k*strips[j];
            if(k<0)std::swap(a,b);
            const double mid=.5*std::abs(a+b);
            auto v=[&](double y,int n){return point(y,height(n,y),0.);};
            for(int i=0;i<14;i++){
                if(i<=1 && mid<.487)continue;
                V q=v(a,i),r=v(b,i),s=v(b,i+1),t=v(a,i+1);
                m.smooth(front(i,mid),q,r,s,t,normal(q),normal(r),normal(s),normal(t));
            }
            // A second, shorter arch smoothly joins the tall control
            // cabin to the low roof. Clear side quarterlights run just
            // under it, split into two panes by a thin mullion.
            auto skin=[](double d,double y){
                auto q=point(y,upper(y),0.);
                const double z=spring+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
                const double t=express::ease((d-.071)/.929);
                return V{std::lerp(q.x,-visor,d),y,std::lerp(q.z,z,t)};
            };
            auto up=[&](double d,double y){
                const V dx=skin(d+.001,y)-skin(d-.001,y);
                const V dy=skin(d,y+.0001)-skin(d,y-.0001);
                return dy.cross(dx).unit();
            };
            constexpr double cuts[]={0.,.039,.081,.133,.192,.248,.282,.298,.36,.44,.524,.646,.745,.867,.914,1.};
            for(size_t i=1;i<std::size(cuts);i++){
                double u=cuts[i-1],d=cuts[i];
                Surface finish=Body;
                if(mid<1.002)finish=i<12?Stripe:Zinc;
                if(mid>1.066 && mid<1.616 && i>1 && i<=12){
                    const bool cut=i==2 || i==12 || mid>1.58 || mid<1.169 || i==7;
                    finish=cut?Rubber:Glazing;
                }
                m.smooth(finish,skin(u,a),skin(u,b),skin(d,b),skin(d,a),up(u,a),up(u,b),up(d,b),up(d,a));
            }
        }
        for(int i=0;i<14;i++){
            double y=1.65*k;
            auto p=point(y,height(i,y),0.),q=point(y,height(i+1,y),0.);
            m.quad(Body,p,{-seam,y,p.z},{-seam,y,q.z},q);
        }
    }
}
void blades(Model& m){
    // The drawbar is exposed between two white impact cheeks. Trim
    // the centre of the deflector to clear the air and power contacts.
    for(int k:{-1,1}){
        constexpr double strip[]={.487,.594,.812,.941,1.117,1.248,1.36,1.487,1.582,1.634,1.65};
        auto section=[&](int i,double a){
            V p=point(k*a,.93,0.);
            const double t=express::ease((a-1.111)/.54);
            if(i==0)return p;
            if(i==1)return p+V{-.013,0,-.046};
            if(i==2)return p+V{-.027,0,-.326+.29*t};
            if(i==3)return p+V{.074,0,-.481+.39*t};
            if(i==4)return p+V{.118,0,-.553+.47*t};
            return p+V{.081,0,-.641+.48*t};
        };
        for(size_t j=1;j<std::size(strip);j++)for(int i=0;i<5;i++){
            double a=strip[j-1],b=strip[j];
            Surface s=i==0 || i==4?Rubber:i==2?Zinc:i==1 && a<.941?Stripe:Body;
            m.quad(s,section(i,a),section(i+1,a),section(i+1,b),section(i,b));
        }
        m.quad(Stripe,section(0,.487),section(4,.487),{-1.292,k*.487,.377},{-1.292,k*.487,.93});
        m.quad(Stripe,point(k*.487,1.239,0.),section(0,.487),{-1.292,k*.487,.93},{-1.292,k*.487,1.239});
        m.quad(Stripe,point(0,1.239,0.),point(k*.487,1.239,0.),{-1.292,k*.487,1.239},{-1.292,0,1.239});
        m.quad(Iron,section(5,.487),section(5,1.65),{-seam,k*1.65,.914},{-seam,k*.487,.914});
        m.quad(Zinc,section(4,.487),section(4,1.65),section(5,1.65),section(5,.487));
    }
    m.box(Rubber,{-1.19,0,.789},{.083,1.218,.917});
    const double h=.985;
    m.tube(Iron,{-1.16,0,h},{-.271,0,h},.134,16);
    for(double x:{-.688,-.749,-.81,-.871})
        m.tube(Seal,{x,0,h},{x+.039,0,h},.172,16);
    m.tube(Zinc,{-.33,0,h},{-.091,0,h},.193,14);
    tightCoupler(m,h);
    // The electrical connector sits below the jaws with a curved
    // lid, two hinges and a short cable loop to the carriage.
    m.box(Iron,{-.249,0,.679},{.372,.616,.254});
    m.box(Seal,{-.052,0,.679},{.056,.582,.225});
    for(int i=0;i<14;i++){
        auto p=[](int j,int k){
            const double t=(j/14.-.5)*2.033;
            return V{-.133+.149*std::cos(t),.229*k,.679+.115*std::sin(t)};
        };
        m.quad(Zinc,p(i,-1),p(i,1),p(i+1,1),p(i+1,-1));
        for(int k:{-1,1})m.triangle(Iron,{-.151,k*.229,.679},p(i,k),p(i+1,k));
    }
    for(int k:{-1,1}){
        m.tube(Alloy,{-.049,k*.261,.568},{-.049,k*.261,.789},.018,10);
        for(int j:{-1,1})
            m.tube(Zinc,{-.067,k*.258,.68+j*.076},{-.012,k*.258,.68+j*.076},.021,6);
        m.beam(Zinc,{-.243,k*.174,h},{-.297,k*.306,.664},.062,.053);
        m.tube(Alloy,{-.239,k*.176,h},{-.239,k*.24,h},.071,10);
        m.tube(Iron,{-.239,k*.242,h},{-.239,k*.247,h},.033,8);
        auto cable=[&](int i){
            double t=i/11.;
            return V{-.319-.782*t,k*(.287+.102*std::sin(t*pi)),.771+.123*t-.268*std::sin(t*pi)};
        };
        for(int i=0;i<11;i++)m.tube(Seal,cable(i),cable(i+1),.024,8);
    }
    m.box(Stripe,{-.389,0,.342},{.663,1.013,.093});
}

// High-contrast flight stripes across two panels. Lay out the lettering
// vertically on the left leaf, with a break at the centre seal.
void flight(Model& m,const express::Hull& h){
    for(int k:{-1,1}){
        h.line(m,Rubber,.022*k,1.237,.022*k,3.037,.017,.012);
        h.line(m,Alloy,.941*k,.981,.941*k,2.952,.008,.011);
        h.line(m,Seal,.94*k,2.952,1.004*k,3.101,.021,.013,6);
        h.line(m,Seal,1.004*k,3.101,1.004*k,3.756,.026,.011);
    }
    auto q=[](double y,double z){return point(y,z,.026);};
    // Keep the narrow point visible right up to the left hand lettering.
    for(int k:{-1,1}){
        m.quad(Zinc,q(-.389,2.414),q(.321,2.411+.049*k),q(.916,2.411+.431*k),q(.689,2.408));
        m.quad(Zinc,q(.4,2.411),q(.766,2.411+.123*k),q(.916,2.411+.142*k),q(.914,2.411));
    }
    Model title;
    numberPlate(title,{},V{1,0,0},V{0,1,0},"NEX",.394,Body,Stripe,false);
    m.mount(title,{{-.174,-.484,2.031},{1,0,0},{0,0,1},{0,-1,0}});
    m.quad(Paint,{-.143,-.565,2.413},{-.143,-.484,2.332},{-.143,-.403,2.413},{-.143,-.484,2.494});
}
}
void cab(Model& m,const Spec& s,bool rear){
    const express::Hull h(s);
    crown(m);
    blades(m);
    flight(m,h);
    for(int k:{-1,1}){
        const double a=k*1.224;
        h.oval(m,Silver,a,2.417,.353,.722,.448,.022,.068*k,-.047*k);
        h.oval(m,Stripe,a,2.417,.334,.702,.465,.031,.066*k,-.046*k);
        h.projector(m,a-k*.026,2.555,.079,rear?RedLight:Light,.048);
        h.projector(m,a+k*.006,2.323,.101,rear?Iron:Light,.051);
        h.projector(m,a+k*.042,2.161,.036,rear?RedLight:Carmine,.046);
        h.line(m,Alloy,k*.947,1.325,k*1.625,1.161,.009,.004,14);
        m.box(CabSlate,{-1.746,1.459*k,2.064},{1.261,.159,1.895});
        m.box(Iron,{-1.913,1.183*k,1.591},{.673,.454,.881});
    }
    m.box(Console,{-1.965,0,1.021},{2.091,3.072,.232});
    m.box(CabSlate,{-1.939,0,1.768},{2.213,2.835,.114});
    for(int i=0;i<3;i++)m.box(Iron,{-3.112,.071,1.252+.216*i},{.746,.811,.098});
}
}
