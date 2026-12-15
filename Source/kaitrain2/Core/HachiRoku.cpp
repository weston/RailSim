#include "Hito.h"
#include "NumberPlate.h"

namespace rail::hito {
namespace {
// The paired arches under the smokebox spell the name of the river
// station in silhouette. Use a finer line on the repeated coach badges.
void arch(Model& m,V c,V r,double size,double gauge){
    auto arc=[&](V begin,V control,V last){
        V a=begin;
        for(int i=1;i<=6;i++){
            double u=i/6.;
            V b=begin*((1-u)*(1-u))+control*(2*u*(1-u))+last*(u*u);
            m.beam(Stripe,a,b,gauge,gauge);
            a=b;
        }
    };
    auto p=[&](double x,double z){return c+(r*x+up*z)*size;};
    for(int k:{-1,1}){
        arc(p(0.,.722),p(k*.308,.709),p(k*.368,.251));
        arc(p(k*.368,.251),p(k*.502,-.422),p(k*.793,-.571));
        arc(p(k*.69,-.644),p(k*.246,-.966),p(0.,-.553));
    }
}
void lettering(Model& m,V c,V n,V r,double h){
    numberPlate(m,c-r*h*1.079,n,r,"SL",h*.96,Stripe,Body,false);
    auto p=[&](double x,double z){return c+n*.008+(r*x+up*z)*h;};
    auto pen=[&](double x,double y,double a,double b){m.beam(Stripe,p(x,y),p(a,b),h*.083,h*.081);};
    pen(.371,.516,.342,.114);
    pen(.342,.114,.219,-.22);
    pen(.219,-.22,-.072,-.483);
    pen(.351,.146,.547,-.221);
    pen(.547,-.221,.821,-.488);
    pen(.995,.324,1.943,.324);
    pen(1.067,.056,1.888,.056);
    pen(1.47,.554,1.47,.051);
    for(double x:{1.13,1.808})pen(x,-.126,x,-.51);
    for(double y:{-.138,-.452})pen(1.116,y,1.828,y);
}
void scroll(Model& m,V c,V r,int dir){
    V a=c+r*.62;
    for(int i=0;i<=44;i++){
        double t=i/44.,angle=t*2.768*pi-pi*.5;
        double radius=.211*(1.-.873*t);
        V b=c+r*(std::cos(angle)*radius+.32*t)+up*(dir*(.211+radius*std::sin(angle)));
        m.beam(Stripe,a,b,.022,.022);
        a=b;
    }
}
}

void trimEngine(Model& m,double h){
    // Black, suspended Kyushu smoke deflectors. Each is carried on a
    // single runner with two braces back to the barrel.
    for(int k:{-1,1}){
        auto p=[&](double d,double z,double extra=0.){return V{-d,k*(1.278+extra-.093*(z-2.825)),z};};
        for(double offset:{0.,.035}){
            m.quad(Paint,p(.932,2.776,offset),p(2.931,2.776,offset),p(2.931,3.493,offset),p(.932,3.493,offset));
            for(double d:{.932,2.931}){
                double t=d<1.?-.103:.103;
                m.quad(Paint,p(d,2.776,offset),p(d+t,2.868,offset),p(d+t,3.379,offset),p(d,3.493,offset));
            }
        }
        std::array<V,8> outline{p(.932,2.776,.017),p(.829,2.868,.017),p(.829,3.379,.017),
                               p(.932,3.493,.017),p(2.931,3.493,.017),p(3.034,3.379,.017),
                               p(3.034,2.868,.017),p(2.931,2.776,.017)};
        for(int j=0;j<8;j++)m.tube(Iron,outline[j],outline[(j+1)%8],.029,8);
        m.beam(Paint,p(2.628,2.799),p(2.731,1.764),.246,.076);
        for(double d:{1.37,2.813}){
            m.beam(Iron,p(d,3.228),{-d,k*.538,3.063},.069,.042);
            m.tube(Iron,p(d,3.228,.026),p(d,3.228,.047),.023,10);
        }
        for(double z:{1.686,1.763})m.box(Stripe,{-4.482,k*1.411,z},{6.607,.019,.017});
        for(double x:{-3.057,-4.215,-5.544,-6.727}){
            V c{x,0,h};
            m.tube(Stripe,c,c+V{.026,0,0},.766,48);
        }
    }
    V c{-.601,0,h-.738};
    V n{1,0,0},r{0,1,0};
    m.beam(Iron,c,c-n*.351-up*.099,.106,.099);
    m.tube(Iron,c-n*.049,c,.356,52);
    m.tube(Stripe,c,c+n*.008,.339,52);
    m.tube(BoilerBlack,c+n*.008,c+n*.017,.323,52);
    m.tube(Stripe,c+n*.017,c+n*.022,.263,48);
    m.tube(Body,c+n*.022,c+n*.026,.252,48);
    arch(m,c+n*.039-up*.029,r,.237,.017);
    lettering(m,c+n*.039+up*.215,n,r,.067);
    numberPlate(m,c+n*.039-up*.222,n,r,"HITOYOSHI",.031,Stripe,Body,false);
}

void paintSide(Model& m,Plan p,int k){
    V n{0,double(k),0},r{-double(k),0,0};
    auto at=[&](double d,double z,double offset=.012){return V{-d,(half+offset)*k,z};};
    double sign=p.rear()?10.386:9.211,lo=p.leading()?1.556:p.buffet()?1.432:2.821;
    double hi=p.rear()?17.913:p.leading()?16.832:19.322;
    for(auto [a,b]:{std::pair{lo,sign-.725},std::pair{sign+.725,hi}})
        m.box(Stripe,at(.5*(a+b),1.542),{b-a,.014,.021});
    numberPlate(m,at(sign,3.179),n,r,"KYUSHU RAILWAY COMPANY",.068,Stripe,Body,false);
    m.box(Stripe,at(sign,1.542),{1.106,.025,.386});
    m.box(Body,at(sign,1.542,.016),{1.067,.026,.346});
    lettering(m,at(sign,1.542,.031),n,r,.217);
    double d=p.leading()?14.991:p.buffet()?3.836:4.013;
    numberPlate(m,at(d,1.195),n,r,p.code(),.079,Stripe,Body,false);
    if(p.buffet()){
        if(k<0){
            m.box(Stripe,at(16.424,2.519),{1.564,.029,.853});
            m.box(Body,at(16.424,2.519,.02),{1.516,.029,.801});
            lettering(m,at(16.424,2.481,.037),n,r,.311);
            numberPlate(m,at(16.424,2.786,.038),n,r,"58654",.097,Stripe,Body,false);
            numberPlate(m,at(16.424,2.213,.038),n,r,"STEAM LOCOMOTIVE",.054,Stripe,Body,false);
        }else numberPlate(m,at(16.934,2.529),n,r,"86",.202,Stripe,Body);
    }else{
        d=p.leading()?15.71:3.816;
        lettering(m,at(d,2.729),n,r,.139);
        numberPlate(m,at(d,2.383),n,r,"58654",.117,Stripe,Body);
        for(int i:{-1,1})scroll(m,at(p.rear()?19.14:.361,1.542),V{p.rear()?1.:-1.,0,0},i);
    }
    const double mark=p.door()+(p.entryWidth()*.5+.217)*(p.leading()?-1.:1.);
    const V c=at(mark,2.677);
    m.tube(Iron,c,c+n*.02,.136,18);
    numberPlate(m,c+n*.027,n,r,"86",.097,Stripe,Body,false);
    for(int row=0;row<3;row++)for(int col=0;col<4;col++){
        d=p.leading()?1.128+.277*col:p.rear()?17.463+.277*col:17.724+.341*col;
        double z=(p.buffet()?2.291:1.18)+row*(p.buffet()?.261:.234);
        arch(m,at(d,z),r,.106,.012);
    }
}
}
