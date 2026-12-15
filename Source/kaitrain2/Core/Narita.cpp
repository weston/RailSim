#include "Narita.h"
#include "Gangway.h"
#include "CarGlass.h"
#include "NumberPlate.h"

namespace rail::narita {
namespace {
constexpr double crew=2.692,crewWidth=.618;
struct Side {
    Model& m;
    int k;
    double y(double d=0.)const{return k*(1.65+d);}
    void strip(Surface s,double a,double b,double z,double t,double inset=0.)const{
        if(a>=b || z>=t)return;
        m.quad(s,{-a,y(inset),z},{-b,y(inset),z},{-b,y(inset),t},{-a,y(inset),t});
    }
    void fill(double a,double b,double z,double t,bool pocket=false,Surface outer=Body)const{
        strip(outer,a,b,z,t);
        strip(Linen,a,b,z,t,pocket?-.213:-.082);
    }
    void entrance(Model& panel,double d,bool staff=false)const{
        const double x=-d,w=staff?crewWidth:gate,h=staff?.672:1.019;
        const double z=staff?2.613:2.375,b=h*.5+.069;
        const double foot=staff?1.222:floor,head=staff?3.113:3.062;
        const double a=d-.5*w,r=d+.5*w;
        fill(a,r,head,spring);
        fill(a,r,floor,foot);
        auto band=[&](double base,double top){
            panel.box(Body,{x,y(-.017),.5*(base+top)},{w-.014,.04,top-base});
            panel.box(Linen,{x,y(-.042),.5*(base+top)},{w-.014,.015,top-base});
        };
        band(foot,z-b);
        band(z+b,head);
        // The saloon door has a much larger rectangular light than
        // the short crew hatch beside it.
        for(bool inside:{false,true})
            glass::window(panel,x,y(inside?-.048:.002),staff?.361:.464,z,h,w-.014,inside?Linen:Body,b,.114,inside);
        for(int j:{-1,1}){
            m.box(Rubber,{x+j*.5*w,y(-.023),.5*(foot+head)},{.023,.063,head-foot});
            m.box(Alloy,{x+j*.5*w,y(-.069),.5*(foot+head)},{.013,.033,head-foot});
        }
        m.box(Rubber,{x,y(-.02),head},{w+.014,.052,.029});
        m.box(Silver,{x,y(-.024),foot},{w+.023,.076,.03});
        panel.box(Alloy,{x,y(-.053),foot+.084},{w-.037,.013,.147});
        if(staff){
            panel.box(Seal,{x-.199,y(.013),2.031},{.103,.03,.147});
            panel.tube(Silver,{x-.199,y(.051),2.059},{x-.068,y(.051),2.059},.019,9);
            for(double side:{-.321,.321}){
                m.tube(Silver,{x+side,y(.029),1.389},{x+side,y(.029),2.252},.016,9);
                m.box(Iron,{x+side,y(.021),1.386},{.037,.057,.043});
            }
            m.box(Alloy,{x,y(),1.166},{.697,.123,.042});
        }else{
            panel.box(Carmine,{x+.368,y(-.058),1.914},{.047,.021,.071});
            panel.box(Console,{x+.368,y(-.058),1.814},{.043,.021,.085});
        }
    }
    void glassBand(double a,double b,int panes,bool shortWindow=false)const{
        const double z=2.358,reach=(b-a)/panes;
        constexpr double h=.745;
        const double band=.5*h+.062;
        fill(a,b,floor,z-band);
        for(int j=0;j<panes;j++){
            const double x=-a-(j+.5)*reach;
            double w=reach-(shortWindow?.143:.141);
            for(bool inside:{false,true}){
                glass::window(m,x,y(inside?-.082:0),w,z,h,reach,inside?Linen:Stripe,band,.092,inside,inside);
            }
            m.box(Plaster,{x,y(-.112),z-h*.5-.031},{reach-.01,.147,.056});
            m.box(Alloy,{x,y(-.173),z-h*.5-.047},{reach-.01,.031,.021});
            if(j)strip(Alloy,a+j*reach-.008,a+j*reach+.008,z-band,3.176,.003);
        }
        fill(a,b,z+band,spring,false,shortWindow?Body:Stripe);
    }
    void stripe(double lo,double end,double from)const{
        strip(Paint,from,end,3.176,spring,.003);
        // Narrow return under the side-mounted stripe and reveal
        // under the floor, tapering back behind the step line.
        strip(Body,lo,end,.932,floor);
        strip(Alloy,lo,end,.932,.952,.004);
        m.box(Body,{-(lo+end)*.5,y(-.068),.923},{end-lo,.123,.033});
        m.box(Iron,{-(lo+end)*.5,y(-.126),.904},{end-lo,.094,.021});
    }
    void wings(double d,double z)const{
        const V n{0,double(k),0},r{-double(k),0,0},c{-d,y(),z};
        auto v=[&](double u,double t){return c+r*u+V{0,k*.004,t};};
        for(int j:{-1,1}){
            m.quad(Zinc,v(-1.12,0),v(-.125,.022*j),v(.274,.414*j),v(-.343,.07*j));
            m.quad(Alloy,v(-.142,0),v(-.038,.035*j),v(.26,.122*j),v(.241,.204*j));
        }
        numberPlate(m,c+r*.646,n,r,"NEX",.198,Zinc,Body,false);
    }
    void car(const Spec& s,const Plan& p,Doors* doors)const{
        const double end=s.length(p.car),a=p.start(),b=p.stop();
        const double d=p.cab()?-s.door():-entryCenter(s,Car::Coach,0,p.car);
        const double lo=p.cab()?seam:0.;
        const double stripeFrom=p.cab()?visor:0.;
        const bool open=doors && k==(p.green()?-1:1);
        if(p.cab()){
            const double lead=crew-.5*crewWidth;
            fill(seam,lead,floor,spring);
            entrance(m,crew,true);
            fill(lead+crewWidth,d-gate*.5,floor,spring);
            numberPlate(m,{-3.79,y(),3.218},{0,double(k),0},{-double(k),0,0},"NEX",.143,Paint,Body,false);
        }else fill(lo,d-gate*.5,floor,spring);
        entrance(open?(*doors)[0]:m,d);
        fill(d+gate*.5,a,floor,spring,true);
        glassBand(a,b,(p.rows+1)/2);
        if(p.green()){
            if(k==1){
                fill(b,15.977,floor,spring);
                glassBand(15.977,16.993,1,true);
                fill(16.993,end,floor,spring);
            }else fill(b,end,floor,spring);
            wings(19.221,2.418);
        }else{
            const double last=-entryCenter(s,roleOf(s,p.car),1,p.car);
            fill(b,last-gate*.5,floor,spring,true);
            entrance(open?(*doors)[1]:m,last);
            fill(last+gate*.5,end,floor,spring);
            if(!p.car)wings(19.946,2.421);
        }
        stripe(lo,end,stripeFrom);
    }
};

// The air conditioner and compressor are beneath the floor. Keep the
// grilles and pipework inboard of the exposed DT77 and TR262 frames.
void equipment(Model& m,Plan p,double length){
    const double mid=p.cab()?11.:10.;
    for(int k:{-1,1}){
        const double side=1.279*k;
        const bool powered=p.car==2 || p.car==4;
        for(int i=0;i<6;i++){
            double x=-mid+(i-2.5)*1.46;
            if(k<0 && i==0 && !powered){
                for(double z:{.512,.773}){
                    m.tube(Zinc,{x-.647,k*.969,z},{x+.647,k*.969,z},.114,14);
                    for(int j:{-1,1})
                        m.tube(Iron,{x+.491*j,k*.969,z},{x+.535*j,k*.969,z},.127,12);
                }
                continue;
            }
            m.box(Zinc,{x,k*.802,.656},{1.426,.867,.56});
            for(int j:{-1,1}){
                const double u=x+.339*j;
                const bool louvre=i==2 || i==3 || (powered && k<0 && i==1);
                m.box(louvre?Iron:Zinc,{u,side-k*.022,.668},{.671,.074,.493});
                if(louvre){
                    for(int q=-5;q<=5;q++)
                        m.box(Zinc,{u,side+k*.019,.669+.041*q},{.637,.019,.021});
                }else{
                    m.box(Iron,{x+.084*j,side+k*.015,.693},{.083,.029,.194});
                    m.box(Alloy,{x+.084*j,side+k*.044,.696},{.021,.028,.102});
                    m.box(Enamel,{u+.166*j,side+k*.023,.795},{.104,.012,.037});
                }
            }
            m.box(Iron,{x,side-k*.017,.41},{1.403,.075,.052});
        }
    }
    // A short transverse yaw damper and cable bundle over the joint.
    for(int j=0;j<(p.cab()?1:2);j++){
        const auto x=j?-.078:-length+.078;
        m.box(Seal,{x,0,.802},{.104,1.751,.187});
        m.tube(Alloy,{x,-.676,.794},{x,.713,.794},.052,11);
        m.tube(Iron,{x,-.675,.794},{x,.217,.794},.076,12);
        for(int k:{-1,1})m.box(Zinc,{x,k*.686,.764},{.144,.082,.213});
    }
}
}
void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const auto p=plan(car);
    const auto role=roleOf(s,car);
    const double lo=p.cab()?seam:0.,end=s.length(car);
    for(int k:{-1,1})Side{m,k}.car(s,p,doors);
    const double start=p.cab()?visor:0.;
    for(int j=0;j<48;j++){
        auto normal=[](V a){return V{0.,.663*std::pow(a.y/1.65,5),(a.z-spring)/.36}.unit();};
        auto edge=[&](int i){return coachEdge(s,-start,top,false,true,i);};
        V a=edge(j),b=edge(j+1);
        auto section=[&](double d0,double d1,Surface finish){
            V v{start-d0,0,0},w{start-d1,0,0};
            m.smooth(finish,a+v,a+w,b+w,b+v,normal(a),normal(a),normal(b),normal(b));
        };
        const bool outside=j<14 || j>=34;
        section(start,end,outside?Paint:Zinc);
    }
    m.box(Iron,{-(lo+end)*.5,0,.972},{end-lo,3.077,.098});
    equipment(m,p,end);
    gangwayEnd(m,s,top,false,role,Body);
    interior(m,p,seats,separate);
}
}
