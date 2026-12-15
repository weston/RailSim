#include "Yamaguchi.h"
#include "NumberPlate.h"

namespace rail::yama {
namespace {
// The running plate on 200 rises steeply to the reversing shaft and
// has a second, much smaller step beneath the sand pipes.
void walk(Model& m,const Spec& s,int k){
    auto p=[k](double d,double z,double y=1.334){return V{-d,k*y,z};};
    auto board=[&](double a,double b,double h,double t){
        m.beam(Paint,p(a,h,1.075),p(b,t,1.075),.609,.084);
        m.beam(Linen,p(a,h,1.386),p(b,t,1.386),.025,.045);
        m.beam(Iron,p(a,h-.042,1.389),p(b,t-.042,1.389),.016,.022);
    };
    board(.422,.882,1.192,1.192);
    board(.882,1.821,1.192,1.771);
    board(1.821,6.717,1.771,1.771);
    board(6.717,7.118,1.771,2.064);
    board(7.118,7.961,2.064,2.064);
    board(7.961,8.356,2.064,1.771);
    board(8.356,s.nose()+1.017,1.771,1.771);
    for(double d:{1.911,3.718,5.21,6.572,7.269,7.816,8.422,9.617}){
        double z=(d>7 && d<8)?1.992:1.703;
        m.beam(Iron,p(d,z,1.295),p(d,z-.25,.696),.074,.043);
        m.box(Paint,p(d,z,1.293),{.069,.133,.062});
    }
    m.tube(Iron,p(3.968,1.622),p(6.899,1.622),.032,9);
    m.tube(Paint,p(6.898,1.622),p(7.308,1.971),.031,8);
    m.box(Iron,p(7.455,1.853,1.168),{.317,.217,.298});
    m.tube(Iron,p(7.466,1.831,1.093),p(7.466,1.831,1.319),.091,18);
    m.tube(Bronze,p(7.466,1.831,1.32),p(7.466,1.831,1.371),.045,6);
    m.beam(Iron,p(7.467,1.825,1.328),p(7.24,1.617,1.33),.043,.065);
    for(int i=0;i<4;i++){
        double h=2.346+.058*i;
        m.tube(BoilerBlack,p(3.515,h,.987),p(9.241,h,1.016),.022,8);
        m.tube(Iron,p(9.241,h,1.016),p(9.557,h+.191,1.015),.022,8);
        m.tube(BoilerBlack,p(9.557,h+.191,1.015),p(10.289,h+.191,1.015),.022,8);
    }
    for(double x:{4.092,5.123,6.636,7.102,8.47,9.187}){
        m.box(Iron,p(x,2.43,1.016),{.046,.129,.272});
        for(double z:{2.319,2.542})
            m.tube(Alloy,p(x,z,1.079),p(x,z,1.097),.014,6);
    }
}
void deflector(Model& m,int k){
    auto p=[k](double d,double z,double y=1.289){return V{-d,k*y,z};};
    // Fold along the top and return the free edge onto the smokebox.
    const V a=p(.856,1.237),b=p(.856,3.286),c=p(3.62,3.286),d=p(3.62,1.745),e=p(1.79,1.745);
    m.quad(Paint,b,c,d,e);
    m.triangle(Paint,b,e,a);
    m.tube(Paint,b,a,.023,7);
    m.tube(Iron,c,d,.016,7);
    m.tube(Iron,b,c,.013,8);
    for(int i=0;i<10;i++){
        auto lip=[&](double d,int j){
            double ang=j*pi/46.;
            return p(d,3.286+.625*std::sin(ang),1.289-.42*(1-std::cos(ang)));
        };
        auto rise=[&](int j){return lip(.856+.0021*j*j,j);};
        const V x=rise(i),y=rise(i+1);
        const V r=lip(3.62-.006*i,i),s=lip(3.62-.006*(i+1),i+1);
        m.quad(Paint,x,y,s,r);
        m.tube(Iron,x,y,.016,7);
        m.tube(Iron,s,r,.014,7);
        if(i==9)m.tube(Iron,y,s,.023,8);
    }
    for(double l:{1.298,2.711,3.501}){
        m.beam(Iron,p(l,2.519),p(l,2.643,.622),.037,.056);
        for(double z:{2.493,2.563})
            m.tube(Paint,p(l,z,1.285),p(l,z,1.304),.014,7);
    }
    m.tube(Paint,p(1.109,3.647,1.198),p(1.294,3.409,.514),.024,8);
    m.tube(Iron,p(.843,1.697),p(.843,2.379),.022,7);
    // Hinged access hatch above the cylinders.
    m.box(Iron,p(3.104,2.074,1.289),{.99,.033,.631});
    m.box(Paint,p(3.104,2.076,1.304),{.946,.029,.572});
    for(double x:{2.781,3.431}){
        m.box(Iron,p(x,2.366,1.319),{.117,.03,.089});
        m.tube(BoilerBlack,p(x-.065,2.38,1.334),p(x+.065,2.38,1.334),.024,8);
        m.tube(Alloy,p(x,1.861,1.318),p(x,1.861,1.343),.014,6);
    }
}

// Paired turbo generators run across the top of the boiler by the cab.
void alternator(Model& m,double d){
    const auto p=[&](double v,double h=.0){return V{-d,v,3.761+h};};
    m.box(Iron,p(-.396,-.203),{.37,.653,.087});
    for(double y:{-.636,-.209}){
        m.box(Paint,p(y,-.246),{.219,.145,.291});
        for(int j:{-1,1})m.tube(Alloy,p(y,-.176)+V{j*.148,0,0},p(y,-.119)+V{j*.148,0,0},.026,6);
    }
    m.tube(Paint,p(.172),p(-.814),.143,24);
    for(double start:{.126,-.202,-.241,-.284,-.324,-.366,-.519,-.723,-.797})
        m.tube(Iron,p(start),p(start-.023),.155,24);
    m.tube(Iron,p(-.811),p(-.868),.126,20);
    m.tube(Paint,p(-.861),p(-.878),.099,20);
    for(int j=0;j<10;j++){
        V a=p(-.873)+V{.109*std::sin(j*pi/5.),0,.109*std::cos(j*pi/5.)};
        m.tube(Alloy,a,a+V{0,-.019,0},.009,6);
    }
    m.box(Iron,p(-.586,.148),{.148,.133,.084});
    m.tube(BoilerBlack,p(-.606,.172),p(-.934,.172),.033,9);
    m.tube(Iron,p(-.934,.172),p(-.934,-.153),.035,9);
    m.tube(Paint,p(-.934,-.148),p(-.694,-.471),.038,9);
    m.tube(Stripe,p(.082,.116),p(.082,.238),.047,10);
    m.tube(Paint,p(.082,.227),p(.401,.227),.027,9);
    m.tube(Iron,p(.401,.227),p(.508,-.409),.033,8);
}
}

void d51(Model& m,const Spec& s){
    for(int k:{-1,1}){
        walk(m,s,k);
        deflector(m,k);
        auto p=[&](double d,double z,double y=1.373){return V{d-s.length(),k*y,z};};
        m.box(BoilerBlack,p(2.985,.989),{5.884,.056,.134});
        m.box(Linen,p(2.985,1.081),{5.884,.045,.029});
        for(double h:{1.196,2.367})for(int j=0;j<26;j++){
            double d=.247+.218*j;
            m.tube(Iron,p(d,h,1.328),p(d,h,1.364),.015,6);
        }
        m.tube(Iron,p(5.389,2.819),p(5.389,3.102),.02,8);
        m.tube(Iron,p(5.39,3.102),p(4.042,3.102),.021,8);
        m.tube(Iron,p(4.042,3.102),p(4.042,2.823),.021,8);
        m.box(Paint,p(5.504,1.912),{.239,.039,.439});
        numberPlate(m,p(5.504,2.028,1.405),{0,double(k),0},{-double(k),0,0},"KT",.059,Linen,Paint,false);
        for(double z:{1.891,1.847,1.804})m.box(CabMist,p(5.504,z,1.408),{.144,.008,.01});
    }
    alternator(m,9.132);
    alternator(m,9.612);
    m.tube(Iron,{-8.199,-.937,3.628},{-10.291,-.937,3.628},.039,10);
    m.tube(Iron,{-8.212,-.938,3.629},{-7.986,-.721,3.339},.038,10);
    m.tube(Paint,{-9.554,.077,3.967},{-9.133,.077,3.967},.022,8);
}
}
