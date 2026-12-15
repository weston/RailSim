#include "Kokuden.h"
#include "CoachPanes.h"
#include "NumberPlate.h"

namespace rail::kokuden {
namespace {
// The narrow pane next to each doorway sits outside its pocket. The
// passenger can see a door leaf slide past it as the train pulls in.
void sash(Model& m,panes::Field& holes,int k,double d,double w){
    constexpr double sill=2.004,top=2.959;
    holes.light(d,(top+sill)*.5,w,top-sill,.026);
    for(int n:{-1,1}){
        V post{-d+n*(w*.5-.012),k*1.645,(top+sill)*.5};
        m.box(Silver,post,{.026,.044,top-sill+.041});
        m.box(Alloy,post-V{0.,.154*k,0.},{.031,.034,top-sill+.071});
        for(double y:{1.497,1.651}){
            m.box(Silver,{-d,y*k,2.481+n*.47},{w+.023,.037,.032});
            m.box(Alloy,{-d,y*k,2.462+n*.018},{w,.057,.027});
        }
    }
    // Metal meeting rail with small sash catches at both ends.
    for(int n:{-1,1})m.box(Silver,{-d+n*(w*.5-.112),k*1.466,2.485},{.081,.047,.033});
    m.box(Shell,{-d,k*1.473,1.941},{w+.116,.092,.081});
    m.box(Alloy,{-d,k*1.421,1.983},{w+.107,.025,.019});
}
void pocket(Model& m,panes::Field& panes,int k,double d,bool modern){
    panes.light(d,2.502,.382,.914,.107);
    if(modern){
        V c{-d,k*1.638,2.61};
        m.box(CabGreen,c,{.219,.022,.141});
        for(int i=-1;i<=1;i++)
            m.box(Linen,c+V{i*.048,k*.011,.008},{.023,.007,.066});
    }
    // Slots drop rainwater away from the seals and the sliding leaf.
    for(int j=0;j<4;j++){
        V point{-d,k*1.653,3.098+.048*j};
        m.box(Iron,point,{.291,.009,.031});
        m.box(Paint,point+V{0,k*.012,.014},{.307,.027,.021});
    }
}
// The stainless 205 has a single large drop sash in place of four
// separate lights. The later six-door trailer uses taller glass.
void dropSash(Model& m,panes::Field& glass,double a,double b,int k,bool standing,int gap){
    bool edge=!gap || gap==(standing?6:4);
    if(standing && edge)return;
    const double d=edge?(gap?b-.719:a+.719):.5*(a+b);
    const double w=standing?.6:edge?.99:1.926,h=standing?1.05:.88,z=standing?2.497:2.553;
    glass.light(d,z,w,h,.092);
    // A top latch on each side of the drop light, and the runner
    // extending under the inside window ledge.
    for(int n:{-1,1}){
        for(double y:{1.651,1.484}){
            m.box(Stripe,{-d,k*y,z+n*(h*.5+.008)},{w-.058,.042,.031});
            m.box(Alloy,{-d+n*(w*.5+.009),k*y,z},{.031,.037,h-.06});
        }
        m.box(Body,{-d+n*(w*.5-.117),1.454*k,z+h*.5-.006},{.115,.042,.038});
    }
    m.box(Linen,{-d,1.456*k,z-h*.5-.066},{w+.063,.077,.065});
    m.box(Stripe,{-d,1.411*k,z-h*.5-.052},{w+.061,.019,.035});
    if(!standing && !edge){
        m.box(Body,{-d,1.652*k,z},{.056,.049,h+.022});
        m.box(Stripe,{-d,1.488*k,z},{.042,.044,h+.024});
    }
    for(int n:{-1,1}){
        if(n<0 && !gap)continue;
        if(n>0 && edge && gap)continue;
        V p{n>0?.364-b:-a-.364,k*1.483,2.603};
        m.box(Stripe,p,{.426,.022,.337});
        m.box(Linen,p-V{0,k*.013,0},{.394,.014,.309});
        m.box(n==1?Carmine:CabBlue,p-V{0,k*.022,.091},{.393,.008,.116});
        m.tube(n==1?Yellow:CabGreen,p+V{.102,-k*.019,.052},p+V{.102,-k*.024,.052},.073,14);
        for(int i=0;i<3;i++)m.box(Iron,p+V{-.081,-k*.022,.105-.045*i},{.162,.009,.011});
    }
}
void flank(Model& m,const Spec& s,int car,int gap,int k,double a,double b,Seating* seats){
    const bool engine=car==0 || car==s.cars-1;
    const bool shallow=engine && !gap;
    const double span=b-a,d=(a+b)*.5;
    panes::Field glass;
    const bool steel=s.yate25(),standing=s.sixDoor(car);
    const auto surface=steel?Body:Paint;
    if(steel && !shallow){
        dropSash(m,glass,a,b,k,standing,gap);
        if(!standing)bay(m,s,car,gap,k,a,b,seats);
        else if(gap && gap<6)tipUp(m,k,d,seats);
    }else if(!shallow){
        if(gap)pocket(m,glass,k,a+.388,s.t101());
        if(gap<4)pocket(m,glass,k,b-.388,s.t101());
        if(gap && gap<4){
            for(int n:{-1,1})sash(m,glass,k,d+n*.558,1.039);
            m.box(Alloy,{-d,k*1.655,2.483},{.051,.044,1.});
        }else sash(m,glass,k,gap?b-.695:a+.695,1.038);
        bay(m,s,car,gap,k,a,b,seats);
    }
    glass.build(m,k,surface,Shell,[](double){return 1.65;},a,b,floor,3.45,{},.157,0,.028);
    m.box(surface,{-d,k*1.584,1.094},{span,.132,floor-.937});
    if(steel){
        // The window band ends at the door pockets. Only the narrow
        // upper band crosses above the door panels.
        m.box(Paint,{-d,k*1.656,1.688},{span,.017,.299});
        for(double z:{1.147,1.343,1.532,1.851,3.126})
            m.box(Stripe,{-d,k*1.652,z},{span,.046,.024});
        m.box(Body,{-d,k*1.652,1.011},{span,.038,.13});
    }else m.box(Paint,{-d,k*1.649,3.395},{span,.026,.038});
    // Narrow flanges and felt seals at the inner pocket.
    for(int j:{-1,1}){
        if(j<0 && !gap)continue;
        if(j>0 && gap==localEntries(s,car))continue;
        const double x=-d-j*(span*.5-.014);
        for(double u:{1.501,1.643})m.box(Alloy,{x,u*k,2.187},{.029,.018,1.896});
        m.box(Seal,{x,k*1.627,2.188},{.021,.017,1.893});
        m.box(Seal,{x,k*1.515,2.188},{.021,.011,1.891});
    }
}
void leaf(Model& m,const Spec& s,double d,int k,int dir,int car){
    const double a=d-dir*.325;
    panes::Field window;
    const bool early=s.t101() || (s.yate25() && !s.sixDoor(car));
    window.light(a,early?2.574:2.511,.393,early?.765:.923,early?.062:.098);
    window.build(m,k,s.yate25()?Body:Paint,Alloy,[](double){return 1.581;},a-.324,a+.324,floor+.024,3.149,{},.054,0.,.023);
    m.box(Rubber,{-d+dir*.009,k*1.555,2.203},{.017,.061,1.899});
    m.box(Silver,{-a,k*1.535,1.288},{.636,.036,.042});
    V knob{-d+dir*.117,k*1.59,1.472};
    m.box(Seal,knob,{.042,.016,.104});
    m.box(Alloy,knob+V{0,k*.008,.006},{.024,.011,.081});
    m.box(Silver,{-a,k*1.521,early?2.166:2.011},{.434,.017,.023});
    if(s.yate25()){
        V decal{-d+dir*.173,k*1.558,2.584};
        m.box(Linen,decal,{.104,.015,.253});
        m.box(Carmine,decal+V{0,k*.009,.082},{.094,.006,.043});
        for(int i=0;i<4;i++)m.box(Iron,decal+V{0,k*.009,.025-.032*i},{.038,.007,.012});
    }
    if(s.t101()){
        for(double y:{1.54,1.567}){
            V sticker{-a,k*y,2.381};
            m.box(Linen,sticker,{.147,.006,.103});
            m.box(CabBlue,sticker+V{.021,0.,.024},{.091,.01,.024});
            m.box(Carmine,sticker+V{0.,0.,-.018},{.114,.009,.016});
        }
    }
}
void entrance(Model& m,const Spec& s,Car role,int car,int k,double center,Doors* doors){
    const int openSide=role==Car::Tail?-1:1;
    for(int j:{-1,1}){
        int index=j==openSide?1:0;
        leaf(doors && k==openSide?(*doors)[index]:m,s,center,k,j,car);
    }
    // Pressed rain gutter, interior cover and passenger threshold.
    const double x=-center;
    const auto metal=s.yate25()?Body:Paint;
    m.box(metal,{x,k*1.569,3.303},{1.301,.162,.294});
    m.box(metal,{x,k*1.676,s.yate25()?3.164:3.221},{1.471,.055,.039});
    m.box(Shell,{x,k*1.433,3.263},{1.464,.166,.244});
    m.box(Alloy,{x,k*1.419,3.139},{1.434,.202,.019});
    m.box(Seal,{x,k*1.595,3.147},{1.31,.134,.023});
    m.box(metal,{x,k*1.578,1.093},{1.301,.144,.297});
    m.box(Silver,{x,k*1.601,1.245},{1.299,.201,.027});
    for(int j=0;j<4;j++)
        m.box(Alloy,{x,k*(1.523+j*.046),1.264},{1.299,.021,.01});
    // Door motor inspection cover and fasteners.
    m.box(CabGreen,{x,k*1.347,3.267},{1.265,.012,.196});
    m.box(Linen,{x,k*1.339,3.265},{1.206,.01,.171});
    for(int j=-2;j<=2;j++){
        V a{x+j*.195,k*1.333,3.263};
        m.box(j<0?Carmine:Blue,a,{.203,.008,.022});
        m.tube(Seal,a,a-V{0,.013*k,0.},.034,8);
        m.tube(Linen,a-V{0,.013*k,0.},a-V{0,.015*k,0.},.021,8);
    }
}
}

void side(Model& m,const Spec& s,Car role,int car,int k,Seating* seats,Doors* doors){
    double a=role==Car::Coach?0.:s.nose();
    const double length=s.length(car);
    const int count=localEntries(s,car);
    for(int gap=0;gap<=count;gap++){
        double d=gap<count?localEntry(s,role,gap,car):length+halfDoor;
        flank(m,s,car,gap,k,a,d-halfDoor,seats);
        if(gap<count)entrance(m,s,role,car,k,d,doors);
        a=d+halfDoor;
    }
    if(s.yate25()){
        const double from=role==Car::Coach?.009:.493;
        V top{-.5*(length+from),1.656*k,3.298};
        m.box(Paint,top,{length-from,.018,.162});
        for(int j:{-1,1})m.box(Stripe,top+V{0.,0.,j*.091},{length-from,.036,.018});
    }
    for(int j:{0,1}){
        V a{j?.063-length:-.063,k*1.633,2.193};
        if(!j && role!=Car::Coach)continue;
        m.box(s.yate25()?Body:Paint,a,{.042,.063,2.416});
        m.box(Body,a+V{0.,k*.031,1.139},{.092,.025,.131});
        m.box(Carmine,a+V{0.,k*.048,1.139},{.056,.016,.064});
    }
}

// Longitudinal ribs, cabinets, brake reservoirs and conduits. Keep
// traction resistors on the pantograph cars and the compressor on the
// other end of each motor pair.
void hull(Model& m,const Spec& s,int car){
    const double L=s.length(car),begin=car==0 || car==s.cars-1?s.nose():0.;
    auto arch=[&](int i,double d){
        double v=i/22.,u=std::sin(v*pi*.5);
        return V{-d,u*1.65,3.45+.36*std::sqrt(std::max(0.,1.-std::pow(u,6)))};
    };
    auto normal=[](V p){return V{0.,(1.08/1.65)*std::pow(p.y/1.65,5),(p.z-3.45)/.36}.unit();};
    for(int i=-22;i<22;i++){
        V a=arch(i,begin),b=arch(i+1,begin);
        m.smooth(s.yate25() || std::abs(i+.5)<14?Body:Paint,a,b,arch(i+1,L),arch(i,L),
            normal(a),normal(b),normal(b),normal(a));
    }
    // The nose turns in below the lamps. Recess the ends of the
    // deck behind the corner posts so it cannot cut through the paint.
    const double recess=begin?.214:0.;
    m.box(Iron,{-(L+recess)*.5,0.,1.041},{L-.033-recess,3.104,.207});
    m.box(Carpet,{-(L+recess)*.5,0.,floor-.051},{L-.017-recess,3.024,.102});
    const bool motor=s.localMotor(car),resistors=collectorOn(s,car);
    for(int k:{-1,1}){
        m.box(Body,{-L*.5,k*1.657,3.445},{L-.43,.061,.042});
        m.box(Iron,{-L*.5,k*1.549,.951},{L-.073,.096,.061});
        for(int j=0;j<4;j++){
            const double y=k*(1.482-.049*j);
            m.tube(Iron,{-1.08,y,.887},{1.08-L,y,.887},.021,6);
        }
        for(int j=0;j<5;j++){
            const V c{-5.684-2.031*j,k*.967,.649};
            if(!resistors && (j==0 || (j==3 && k==1))){
                for(double l:{-.134,.134}){
                    V a=c+V{.872,.155*k,l},b=a-V{1.744,0.,0.};
                    m.tube(Iron,a,b,.127,12);
                    for(double h:{.313,1.429}){
                        m.tube(Alloy,a-V{h,0,0},a-V{h+.024,0,0},.138,12);
                        m.box(Iron,a+V{-.009-h,0.,.108},{.067,.236,.26});
                    }
                }
            }else{
                const double w=motor?1.847:1.437;
                m.box(Iron,c,{w,.871,.52});
                m.box(Body,c+V{0.,k*.446,0.},{w-.073,.069,.463});
                V center=c+V{0.,k*.493,0.};
                m.box(Iron,center,{w-.128,.032,.403});
                if((resistors && (j==2 || k==1)) || (motor && j==1)){
                    for(int i=-4;i<=4;i++)
                        m.box(Alloy,center+V{0.,k*.021,i*.039},{w-.166,.038,.014});
                    for(int n:{-1,1})m.box(Iron,center+V{n*.342,k*.045,0.},{.032,.022,.399});
                }else{
                    m.box(Body,center+V{0.,k*.019,0.},{w-.186,.033,.33});
                    for(int j:{-1,1}){
                        V h=center+V{j*(.5*w-.189),k*.036,0.};
                        m.box(Iron,h,{.092,.026,.141});
                        m.box(Alloy,h+V{0.,k*.018,.039},{.067,.018,.026});
                    }
                }
            }
        }
    }
}
}
