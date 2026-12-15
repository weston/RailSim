#include "Laview.h"
#include "CarGlass.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::laview {
namespace {
constexpr double crew=2.668;
struct Side {
    Model& m;
    int k;
    double y(double d=0.)const{return k*(1.65+d);}
    void strip(Surface mat,double a,double b,double z,double h,double d=0.)const{
        if(a>=b || z>=h)return;
        V u{-a,y(d),z},v{-a,y(d),h},w{-b,y(d),h},x{-b,y(d),z};
        if(k>0)m.quad(mat,x,w,v,u);
        else m.quad(mat,u,v,w,x);
    }
    void wall(double a,double b,double z=floor,double h=spring,bool pocket=false)const{
        strip(Paint,a,b,z,h);
        strip(Linen,a,b,z,h,pocket?-.222:-.079);
    }
    void door(Model& leaf,double d,double width,bool crewDoor=false)const{
        const double lo=crewDoor?1.255:floor,hi=crewDoor?3.102:floor+1.85;
        const double z=crewDoor?2.605:2.186,h=crewDoor?.589:.818,b=h*.5+.071;
        wall(d-width*.5,d+width*.5,hi,spring);
        wall(d-width*.5,d+width*.5,floor,lo);
        auto panel=[&](double a,double c){
            leaf.box(Paint,{-d,y(-.022),(a+c)*.5},{width-.019,.036,c-a});
            leaf.box(Linen,{-d,y(-.048),(a+c)*.5},{width-.015,.022,c-a});
        };
        panel(lo,z-b);panel(z+b,hi);
        for(bool in:{false,true})
            glass::window(leaf,-d,y(in?-.059:-.004),crewDoor?.303:.354,z,h,width-.015,in?Linen:Paint,b,crewDoor?.117:.293,in);
        for(int j:{-1,1})
            leaf.box(Seal,{-d+j*width*.5,y(-.029),.5*(hi+lo)},{.021,.061,hi-lo});
        leaf.box(Seal,{-d,y(-.024),hi},{width,.053,.024});
        leaf.box(Alloy,{-d,y(.001),lo+.043},{width-.028,.015,.081});
        m.box(Zinc,{-d,y(-.021),lo-.021},{width+.039,.094,.038});
        if(crewDoor){
            leaf.box(Seal,{-d+.183,y(.002),1.971},{.057,.026,.127});
            leaf.tube(Silver,{-d+.186,y(.032),1.983},{-d+.073,y(.032),1.983},.015,9);
            for(int j:{-1,1}){
                V a{-d+.308*j,y(.003),1.342},b=a+V{0,0,1.276};
                const V v{0,k*.049,0};
                m.tube(Silver,a+v,b+v,.017,9);
                for(auto p:{a,b})m.tube(Zinc,p,p+v,.021,9);
            }
        }else{
            leaf.box(Zinc,{-d+.293,y(-.06),1.946},{.123,.017,.173});
            leaf.box(Carmine,{-d+.293,y(-.073),1.964},{.056,.012,.052});
            m.box(Yellow,{-d,y(-.158),floor+.006},{width,.062,.012});
        }
    }
    void sideLight()const{
        constexpr double edge=crew-.256,z=2.722,h=.586,b=.363;
        wall(seam,edge,floor,z-b);wall(seam,edge,z+b,spring);
        for(bool in:{false,true})
            glass::window(m,-1.756,y(in?-.079:0.),.581,z,h,1.074,in?CabMist:Paint,b,.127,in,in);
        wall(2.293,edge,z-b,z+b);
        m.box(CabSlate,{-1.753,y(-.126),2.353},{1.017,.145,.053});
        door(m,crew,.512,true);
        // Recessed guard's light on the front post.
        m.box(Alloy,{-3.313,y(.007),2.759},{.112,.031,.143});
        m.tube(CabBlue,{-3.313,y(.005),2.758},{-3.313,y(.032),2.758},.044,12);
    }
    double windows(Plan p)const{
        double a=p.start();
        const double z=floor+1.075,h=1.35,b=.746;
        const int count=p.windows(k);
        for(int j=0;j<count;j++){
            const bool one=j==0 && p.shortBay();
            const double w=one?pitch:2.*pitch;
            const double x=-a-w*.5;
            wall(a,a+w,floor,z-b);
            wall(a,a+w,z+b,spring);
            for(bool in:{false,true})
                glass::window(m,x,y(in?-.079:0.),one?.637:1.58,z,h,w,in?Linen:Paint,b,.136,in,in);
            m.box(Linen,{x,y(-.11),z-.741},{w,.151,.041});
            m.box(Enamel,{x,y(-.167),z-.712},{w-.029,.028,.018});
            // Pleated cream drapes frame the low picture windows.
            if(j<5 || p.car){
                for(int sign:{-1,1}){
                    double d=x+sign*(w*.5-.105);
                    for(int n=-2;n<=2;n++){
                        V u{d+.029*n,y(-.093-(n%2==0?.022:.049)),z-.711};
                        V v{d+.029*(n+1),y(-.093-(n%2==0?.049:.022)),z-.711};
                        m.quad(Linen,u,v,v+V{0,0,1.464},u+V{0,0,1.464});
                    }
                }
            }
            a+=w;
        }
        return a;
    }
    void body(const Spec& s,Plan p,Doors* doors)const{
        const double end=s.length(p.car);
        const double d=p.car==0?-s.door():p.rear()?end-doorway:doorway;
        const double w=!p.car?1.:.9,lo=d-.5*w,hi=d+.5*w;
        const double stop=windows(p);
        if(p.cab()){
            sideLight();
            wall(crew+.256,p.start());
            wall(stop,lo);
            wall(hi,end,floor,spring,true);
        }else{
            wall(0.,lo,floor,spring,true);
            wall(hi,p.start());
            wall(stop,end);
        }
        door(doors && k==(p.rear()?-1:1)?(*doors)[0]:m,d,w);
        if(p.car==0 || p.car==4 || p.car==7){
            const double gap=p.rear()?d-.966:p.cab()?d-1.274:d+1.334;
            numberPlate(m,{-gap,y(.005),2.643},{0.,double(k),0.},{-double(k),0.,0.},"LAVIEW",.136,Silver,Paint,false);
        }
    }
};
void boxes(Model& m,Plan p,double length){
    const double center=length*.5+(p.cab()?.273:0);
    bool motor=p.car==1 || p.car==2 || p.car==5 || p.car==6;
    m.box(Iron,{-center,0,.769},{8.689,2.361,.341});
    for(int k:{-1,1}){
        m.tube(Iron,{-center+4.341,k*1.28,.922},{-center-4.341,k*1.28,.922},.027,8);
        for(int i=-2;i<=2;i++){
            const double x=-center+i*1.71;
            if(!motor && ((i==-1 && k==1) || (!i && k==-1))){
                for(int j:{-1,1}){
                    m.tube(Iron,{x-.776,k*.923,.618+j*.131},{x+.776,k*.923,.618+j*.131},.123,16);
                    for(int n:{-1,1}){
                        V q{x+.428*n,k*.923,.618+j*.131};
                        m.tube(Zinc,q,q+V{.038,0,0},.129,16);
                    }
                }
                continue;
            }
            V q{x,k*1.015,.639};
            m.box(Iron,q,{1.686,.612,.514});
            m.box(Alloy,q+V{0,k*.309,.007},{1.639,.018,.473});
            if(motor && std::abs(i)<=1){
                for(int j=-4;j<=4;j++)m.box(Iron,q+V{0,k*.335,j*.039},{1.454,.037,.022});
            }else{
                for(int j:{-1,1}){
                    m.box(Iron,q+V{.402*j,k*.327,.006},{.791,.026,.414});
                    m.box(Zinc,q+V{.402*j,k*.351,.006},{.769,.043,.39});
                    m.box(Iron,q+V{.402*j,k*.381,.093},{.153,.032,.027});
                }
            }
        }
    }
}
}
void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const auto p=plan(car);
    const double start=p.cab()?seam:0.,end=s.length(car);
    for(int k:{-1,1})Side{m,k}.body(s,p,doors);
    for(bool upper:{false,true})for(int i=0;i<48;i++){
        auto rim=[&](int j){auto q=section(j,upper);q.x=-start;return q;};
        auto normal=[&](V a){return V{0.,(upper?.654:.613)*std::pow(a.y/1.65,5),
            upper?(a.z-spring)/.36:(a.z-1.27)/.337}.unit();};
        auto a=rim(i),b=rim(i+1);
        if(!upper)std::swap(a,b);
        const V dx{start-end,0,0};
        m.smooth(Paint,a,a+dx,b+dx,b,normal(a),normal(a),normal(b),normal(b));
    }
    gangwayEnd(m,s,top,false,roleOf(s,car),Paint);
    boxes(m,p,end);
    interior(m,s,p,seats,separate);
}

// Low-profile air conditioning. Leave open roof between the two
// intakes and the collection gear above the forward entrance.
void roof(Model& m,int car){
    const auto p=plan(car);
    const double x=p.cab()?-10.526:-9.871;
    m.box(Iron,{x,0,top+.016},{6.318,1.914,.104});
    m.box(Zinc,{x,0,top+.129},{5.923,2.021,.167});
    m.box(Silver,{x,0,top+.218},{5.794,1.964,.085});
    for(int k:{-1,1}){
        auto a=V{x+k*2.891,0,top+.226},b=V{x+k*3.376,0,top+.058};
        m.beam(Silver,a,b,1.969,.069);
        m.box(Body,{x,k*1.327,top-.044},{p.cab()?14.49:18.496,.054,.103});
        for(int i=-6;i<=6;i++){
            const double u=x+i*.441;
            m.box(Iron,{u,k*1.009,top+.137},{.401,.027,.131});
            for(int j=0;j<3;j++)
                m.box(Silver,{u,k*1.029,top+.094+j*.042},{.396,.034,.018});
        }
        const V fan{x+k*1.861,0,top+.262};
        m.tube(Seal,fan-V{0,0,.064},fan,.751,32);
        m.tube(Alloy,fan,fan+V{0,0,.016},.157,16);
        for(int i=0;i<9;i++){
            auto point=[&](double t,double r){return fan+V{r*std::cos(t),r*std::sin(t),.008};};
            double t=i*pi*2/9.;
            m.quad(Iron,point(t,.126),point(t+.437,.126),point(t+.061,.733),point(t-.28,.708));
        }
        for(int i=-11;i<=11;i++){
            const double a=i*.062,b=std::sqrt(.744*.744-a*a);
            m.box(Zinc,fan+V{a,0,.019},{.021,b*2,.011});
        }
        for(int i=-3;i<=3;i++){
            m.box(Alloy,{x+.227*i,k*.423,top+.273},{.219,.834,.022});
            m.box(Silver,{x+.227*i,k*.423,top+.284},{.163,.806,.008});
        }
    }
    if(p.cab()){
        for(double u:{-3.977,-4.786}){
            m.box(Iron,{u,0,top+.036},{.43,.276,.074});
            m.box(Silver,{u,0,top+.127},{.318,.112,.148});
        }
    }
    if(car==1 || car==3 || car==5){
        const int taps=car==3?2:4;
        for(int j=0;j<taps;j++){
            V a{-.134,.71+.093*j,top+.026};
            m.tube(Seal,a,a+V{-1.028,0,0},.029,9);
            m.tube(Iron,a,a+V{.047,0.,-.146},.031,9);
        }
        m.box(Alloy,{-1.283,.789,top+.088},{.539,.512,.189});
        for(int j=0;j<6;j++)m.tube(Linen,{-4.066,0,top+.028*j},{-4.066,0,top+.028*j+.017},.076,10);
        m.tube(Copper,{-4.066,0,top},{-4.066,0,top+.201},.047,10);
    }
}
}
