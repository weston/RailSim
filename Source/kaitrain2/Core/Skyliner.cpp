#include "Skyliner.h"
#include "Gangway.h"
#include "CarGlass.h"
#include "NumberPlate.h"
#include "Express.h"

namespace rail::ae {
namespace {
constexpr double belt=3.074,crew=4.386;
struct Side {
    Model& m;
    int k;
    double y(double d=0.)const{return k*(1.65+d);}
    void strip(Surface mat,double a,double b,double z,double h,double offset=0.)const{
        if(a>=b || h<=z)return;
        m.quad(mat,{-a,y(offset),z},{-a,y(offset),h},{-b,y(offset),h},{-b,y(offset),z});
    }
    void wall(double a,double b,double z,double h,bool pocket=false)const{
        strip(Body,a,b,z,h);
        strip(Linen,a,b,z,h,pocket?-.201:-.079);
    }
    void door(Model& door,double d,bool staff=false)const{
        const double w=staff?.597:opening,x=-d,head=staff?3.127:3.041;
        const double z=staff?2.654:2.31,h=staff?.598:1.047,r=h*.5+.069;
        wall(d-w*.5,d+w*.5,head,spring);
        auto band=[&](double lo,double hi){
            door.box(staff && lo>z?Stripe:Body,{x,y(-.016),.5*(hi+lo)},{w-.014,.038,hi-lo});
            door.box(Plaster,{x,y(-.046),.5*(hi+lo)},{w-.012,.022,hi-lo});
        };
        band(floor,z-r);
        band(z+r,head);
        const double side=staff?0.:.149;
        const double span=w-.014-2*std::abs(side);
        if(!staff){
            door.box(Body,{x-.5*span,y(-.016),z},{side*2,.038,2.*r});
            door.box(Plaster,{x-.5*span,y(-.046),z},{side*2,.022,2.*r});
        }
        for(bool inside:{false,true})
            glass::window(door,x+side,y(inside?-.057:.003),staff?.329:.326,z,h,span,inside?Linen:staff?Stripe:Body,r,.155,inside);
        for(int j:{-1,1})
            door.box(Seal,{x+.5*j*w,y(-.014),.5*(floor+head)},{.021,.049,head-floor});
        door.box(Seal,{x,y(-.012),head},{w,.045,.018});
        door.box(Alloy,{x,y(.006),floor+.047},{w-.021,.012,.083});
        m.box(Alloy,{x,y(),floor-.018},{w+.04,.083,.031});
        if(staff){
            m.box(Seal,{x-.174,y(.004),2.134},{.114,.019,.178});
            m.tube(Silver,{x-.171,y(.029),2.152},{x-.06,y(.03),2.152},.016,8);
            for(int j:{-1,1}){
                V a{x+j*.332,y(.004),1.296};
                V b=a+V{0.,0.,.626};
                m.tube(Alloy,a+V{0.,k*.046,0},b+V{0.,k*.046,0.},.018,9);
                for(V p:{a,b})m.tube(Alloy,p,p+V{0.,k*.046,0.},.021,9);
            }
        }else{
            door.box(CabSlate,{x-.308,y(-.061),1.939},{.092,.034,.143});
            door.box(Carmine,{x-.308,y(-.084),1.964},{.041,.013,.037});
        }
    }
    void windows(Plan p)const{
        const double lo=p.start(),hi=p.stop(),z=2.207,h=.786,band=h*.5+.066;
        wall(lo,hi,floor,z-band);
        wall(lo,hi,z+band,spring);
        const int panes=(p.rows+1)/2;
        for(int j=0;j<panes;j++){
            const bool shortOne=j==0 && p.rows%2==1;
            const double w=pitch*(shortOne?1.:2.);
            const double x=-lo-w*.5-(2*j-(p.rows%2 && !shortOne))*pitch;
            for(bool in:{false,true})
                glass::window(m,x,y(in?-.079:0.),w-.159,z,h,w,in?Plaster:Body,band,.113,in,in);
            m.box(Plaster,{x,y(-.093),z-.461},{w-.018,.176,.061});
            m.box(Zinc,{x,y(-.177),z-.469},{w-.018,.023,.016});
        }
    }
    void portholes()const{
        // Three circular lights beside the little counter in car 4.
        constexpr double right=service+.315,left=service-.315;
        wall(0,left,floor,spring);
        wall(right,2.07-.5*opening,floor,spring);
        wall(left,right,floor,1.697);
        wall(left,right,2.837,spring);
        for(int i=0;i<3;i++)for(bool in:{false,true})
            glass::window(m,-service,y(in?-.079:0.),.221,1.887+i*.38,.221,.63,in?Plaster:Body,.19,1.,in,in);
    }
    void body(const Spec& s,Plan p,Doors* doors)const{
        const double lo=p.cab()?seam:0.,end=s.length(p.car);
        const double gate=p.rear()?end-1.016:-entryCenter(s,roleOf(s,p.car),0,p.car);
        const double a=gate-opening*.5,b=gate+opening*.5;
        const double start=p.cab()?crew+.2985:0.;
        if(p.cab()){
            wall(seam,crew-.2985,floor,spring);
            door(m,crew,true);
            // The flank of the mask sweeps up to the horizontal band.
            strip(Stripe,seam,crew-.2985,2.446,spring,.006);
            strip(Stripe,crew-.2985,crew+.2985,3.129,spring,.006);
            for(int j=0;j<12;j++){
                auto q=[&](int i,bool upper){
                    double t=i/12.;
                    double z=upper?spring:std::lerp(2.831,belt,express::ease(.142+.858*t));
                    return V{-std::lerp(start,5.47,t),y(.008),z};
                };
                m.quad(Stripe,q(j,false),q(j,true),q(j+1,true),q(j+1,false));
            }
        }
        if(p.rear()){
            wall(start,p.start(),floor,spring);
            wall(p.stop(),a,floor,spring,true);
            wall(b,end,floor,spring);
        }else{
            if(p.car==3 && k==1)portholes();
            else wall(start,a,floor,spring);
            wall(b,p.start(),floor,spring,true);
            wall(p.stop(),end,floor,spring);
        }
        windows(p);
        const bool open=doors && k==(p.rear()?-1:1);
        door(open?(*doors)[0]:m,gate);
        strip(Stripe,p.cab()?5.47:0.,end,belt,spring,.004);
        strip(Paint,p.cab()?5.47:0.,end,3.197,spring,.005);
        strip(Body,lo,end,.868,floor);
        strip(Alloy,lo,end,.884,.91,.003);
        // Taper both speed lines right to a point at each cab.
        constexpr double height=1.292;
        const double begin=p.cab()?5.779:0.,flat=p.cab()?9.314:0.;
        for(int i=0;i<2;i++){
            double h=height+.066*i,t=i?.047:.021;
            if(p.cab())m.triangle(i?Stripe:Zinc,{-begin,y(.007),height},{-flat,y(.007),h},{-flat,y(.007),h+t});
            strip(i?Stripe:Zinc,flat,end,h,h+t,.007);
        }
        if(p.rear()){
            numberPlate(m,{-16.83,y(.006),1.593},{0,double(k),0},{-double(k),0,0},"SKYLINER",.118,Stripe,Body,false);
            for(int j:{-1,1})
                m.beam(Paint,{-16.349,y(.012),1.637},{-16.046,y(.012),1.673+j*.104},.015,.009);
        }
    }
};
void fairings(Model& m,Plan p,double end){
    const double cx=p.cab()?10.:9.25;
    m.box(Iron,{-cx,0,.681},{8.846,2.778,.509});
    for(int k:{-1,1}){
        // Cast aluminium covers with a swept return below the grilles.
        auto shape=[&](double x,int j){
            constexpr double y[]={1.619,1.609,1.548,1.474,1.36};
            constexpr double z[]={.875,.723,.533,.399,.348};
            return V{-cx-x+j*.135*std::pow(x/4.753,9),y[j]*k,z[j]};
        };
        for(int i=0;i<11;i++){
            const double a=(i-5.)*.864;
            const bool bank=std::abs(i-5)<=2 && (p.motor() || k<0);
            for(int j=0;j<4;j++){
                auto left=[&](int t){return shape(a-.429,t);};
                auto right=[&](int t){return shape(a+.429,t);};
                m.quad(bank && j<2?Alloy:Body,left(j),left(j+1),right(j+1),right(j));
            }
            for(int s:{-1,1})m.box(Iron,{-cx-a-s*.318,k*1.623,.821},{.052,.012,.024});
            if(!bank)continue;
            for(int j=0;j<8;j++){
                const double z=.563+.034*j,y=1.575+.024*std::min(j,4)*.554;
                for(int n:{-1,1})m.box(Iron,{-cx-a+n*.18,k*y,z},{.294,.026,.021});
            }
        }
        for(double x:{-.507,.507-end}){
            if(x>-.6 && p.cab())continue;
            if(k==1)m.box(Iron,{x,0,.686},{.904,2.782,.382});
            m.box(Body,{x,k*1.539,.681},{.889,.067,.417});
            m.box(Body,{x,k*1.467,.445},{.891,.147,.052});
            m.box(Zinc,{x,k*1.534,.675},{.618,.094,.019});
        }
    }
}
}
void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const auto p=plan(car);
    const double start=p.cab()?seam:0.,end=s.length(car);
    for(int k:{-1,1})Side{m,k}.body(s,p,doors);
    for(int i=0;i<48;i++){
        auto rim=[&](int j){return coachEdge(s,-start,top,false,true,j);};
        auto normal=[](V a){return V{0.,.654*std::pow(a.y/1.65,5),(a.z-spring)/.36}.unit();};
        const auto a=rim(i),b=rim(i+1);
        const V dx{start-end,0,0};
        m.smooth(i<9 || i>=39?Paint:Zinc,a,a+dx,b+dx,b,normal(a),normal(a),normal(b),normal(b));
    }
    m.box(Iron,{-(start+end)*.5,0,.926},{end-start,3.147,.109});
    gangwayEnd(m,s,top,false,roleOf(s,car),Body);
    fairings(m,p,end);
    interior(m,p,seats,separate);
}

// A single central cooler, flanked by two independent condenser fans.
void roof(Model& m,int car){
    const auto p=plan(car);
    const double x=p.cab()?-10.154:-9.25;
    m.box(Iron,{x,0,top+.035},{5.911,1.772,.13});
    m.box(Alloy,{x,0,top+.189},{4.437,1.981,.281});
    m.box(Zinc,{x,0,top+.344},{4.414,1.793,.035});
    for(int k:{-1,1}){
        m.box(Alloy,{x,k*.961,top+.351},{4.418,.132,.078});
        m.box(Body,{x,k*1.309,top-.042},{p.cab()?13.78:18.32,.044,.112});
        auto a=V{x+k*2.217,0,top+.268},b=V{x+k*2.919,0,top+.129};
        m.beam(Alloy,a,b,1.905,.096);
        for(int i=-5;i<=5;i++){
            const double px=x+.387*i;
            m.box(Iron,{px,k*.996,top+.194},{.349,.032,.152});
            for(int j=0;j<4;j++)
                m.box(Silver,{px,k*1.022,top+.14+.036*j},{.373,.031,.013});
        }
        const V center{x+1.297*k,0,top+.361};
        m.tube(Seal,center-V{0,0,.044},center+V{0,0,.003},.737,32);
        m.tube(Alloy,center,center+V{0,0,.027},.153,16);
        for(int j=0;j<12;j++){
            auto point=[&](double r,double a){return center+V{r*std::cos(a),r*std::sin(a),.011};};
            const double a=j*pi/6;
            m.quad(Iron,point(.119,a),point(.119,a+.316),point(.687,a+.086),point(.682,a-.249));
        }
        for(int j=-10;j<=10;j++){
            double dx=.067*j,r=std::sqrt(.734*.734-dx*dx);
            m.box(Alloy,center+V{dx,0,.021},{.016,r*2.,.012});
        }
    }
    m.box(Silver,{x,0,top+.373},{.759,1.768,.023});
    if(p.cab())for(double d:{5.014,5.81}){
        m.box(Iron,{-d,0,top+.029},{.341,.274,.073});
        m.box(Body,{-d,0,top+.106},{.292,.114,.139});
    }
}
}
