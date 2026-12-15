#include "Shima.h"
#include "CarGlass.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::shima {
namespace {
constexpr double panel=3.119;
struct Wall {
    Model& m;
    int k;
    double top;
    double y(double out=0.)const{return k*(1.65+out);}
    void sheet(Surface mat,double a,double b,double z,double h,double out=0.)const{
        if(b<=a || h<=z)return;
        const double t=y(out);
        m.quad(mat,{-a,t,z},{-b,t,z},{-b,t,h},{-a,t,h});
    }
    void wall(double a,double b,double z,double h,Surface mat)const{
        sheet(mat,a,b,z,h);
        sheet(Linen,a,b,z,h,-.078);
    }
    void stripe(double a,double b,double z,double h,double sweep=0.)const{
        const double t=y(.006);
        m.quad(CabMist,{-a,t,z},{-b,t,z},{-b-sweep,t,h},{-a-sweep,t,h});
        sheet(Stripe,a,b,z-.067,z-.002,.008);
    }
    void blue(double a,double b,double z,double h,double da,double db)const{
        const double t=y(.003);
        m.quad(Paint,{-a,t,z},{-b,t,z},{-b-db,t,h},{-a-da,t,h});
    }
    void window(double at,double span,double bottom,double upper,double w,double z,double h,Surface mat)const{
        const double band=.5*h+.067;
        const double a=at-span*.5,b=at+span*.5;
        glass::window(m,-at,y(),w,z,h,span,mat,band,.178);
        glass::window(m,-at,y(-.078),w+.023,z,h+.017,span,Linen,band,.178,true,true);
        wall(a,b,bottom,z-band,mat);
        wall(a,b,z+band,upper,mat);
        m.box(Plaster,{-at,y(-.119),z-h*.5-.013},{w+.046,.109,.033});
    }
    void entrance(Model& leaf,double d,bool crew=false)const{
        const double x=-d,w=crew?.562:gateWidth,z=crew?2.608:2.233,h=crew?.682:1.368;
        const double b=.5*h+.084,topZ=crew?3.062:panel;
        const double bar=crew?2.167:1.681;
        const Surface color=crew?Paint:Body;
        const double lower=crew?deck+.051:deck;
        wall(d-w*.5,d+w*.5,topZ,top,color);
        if(crew)wall(d-w*.5,d+w*.5,deck,lower,Body);
        m.box(Seal,{x,y(-.014),topZ},{w+.028,.053,.023});
        for(int j:{-1,1}){
            m.box(Seal,{x+j*w*.5,y(-.031),(lower+topZ)/2},{.019,.095,topZ-lower});
            m.box(Alloy,{x+j*w*.5,y(-.087),(lower+topZ)/2},{.028,.027,topZ-lower});
        }
        auto fill=[&](double a,double t,Surface mat){
            if(t<=a)return;
            leaf.box(mat,{x,y(-.021),.5*(a+t)},{w-.015,.041,t-a});
            leaf.box(Linen,{x,y(-.053),.5*(a+t)},{w-.015,.023,t-a});
        };
        fill(lower,z-b,Body);
        fill(z+b,topZ,color);
        for(double side:{-.004,-.06}){
            bool inside=side<-.03;
            glass::window(leaf,x,y(side),crew?.317:.215,z,h,w-.012,inside?Linen:color,b,.265,inside);
        }
        for(int j:{-1,1}){
            const double span=crew?w-.016:(w-.311)*.5;
            if(crew && j>0)break;
            const double at=x+(crew?0.:j*(span*.5+.142));
            if(!crew)leaf.box(CabMist,{at,y(.003),bar+.071},{span,.011,.141});
            leaf.box(Stripe,{at,y(.003),bar-.031},{span,.011,.062});
        }
        leaf.box(Alloy,{x,y(-.056),lower+.073},{w-.034,.027,.132});
        leaf.box(Seal,{x+.366,y(-.069),1.95},{.048,.018,.359});
        if(!crew)leaf.tube(Silver,{x+.366,y(-.103),1.801},{x+.366,y(-.103),2.099},.016,9);
        else{
            m.box(Seal,{x,y(),lower},{w+.012,.024,.029});
            m.box(Alloy,{x,y(.012),lower-.074},{w+.12,.171,.035});
            m.box(Iron,{x-.192,y(.021),1.935},{.106,.026,.13});
            m.tube(Silver,{x-.192,y(.052),1.969},{x-.071,y(.052),1.969},.018,9);
        }
    }
    void sill(double a,double b)const{
        wall(a,b,.966,deck,Body);
        m.box(Zinc,{-.5*(a+b),y(-.021),.972},{b-a,.044,.032});
    }
    void boarding(Model& leaf,double gate,double a,double b)const{
        const double l=gate-.45,r=gate+.45;
        wall(a,l,deck,top,Body);
        wall(r,b,deck,top,Body);
        entrance(leaf,gate);
        m.box(Alloy,{-gate,y(-.026),deck-.032},{.984,.182,.064});
        for(int i=-1;i<=1;i++)
            m.box(Iron,{-gate,y(-.025+.048*i),deck+.002},{.957,.012,.004});
    }
    void observationCar(const Plan& p,double length,double gate,Model& leaf)const{
        const double start=p.first-.625,last=p.at(8)+.625;
        const double crew=2.973;
        for(auto [a,b]:{std::pair{seam,crew-.281},std::pair{crew+.281,start}}){
            wall(a,b,deck,2.1,Body);
            wall(a,b,2.1,2.167,Stripe);
            wall(a,b,2.167,top,Paint);
        }
        entrance(m,crew,true);
        for(int i=0;i<9;i++)window(p.at(i),pitch,2.167,top,.95,3.017,1.27,Paint);
        wall(start,last,deck,2.1,Body);
        wall(start,last,2.1,2.167,Stripe);
        boarding(leaf,gate,last,length);
        blue(last,last+.164,2.167,top,0.,2.482);
        for(int i=0;i<3;i++){
            const double d=last+.055*i;
            sheet(Stripe,d,d+.055,2.1+.011*i,2.167,.003);
        }
        stripe(16.827,gate-.676,1.681,1.822,.226);
        sheet(CabMist,gate-.676,gate-.45,1.681,1.822,.005);
        sheet(Stripe,gate-.676,gate-.45,1.614,1.679,.005);
        stripe(gate+.45,length,1.681,1.822);
        for(int i=0;i<5;i++){
            const double d=5.762+1.73*i;
            for(int j:{-1,1}){
                m.box(Linen,{-d+.764*j,y(.003),1.512},{.008,.01,.818});
                m.box(Linen,{-d,y(.003),1.512+.409*j},{1.533,.01,.008});
            }
        }
    }
    void standard(const Plan& p,double length,double gate,Model& leaf)const{
        const double start=p.first-.625,last=p.at(9)+.625;
        if(gate<start){
            boarding(leaf,gate,0.,start);
            wall(last,length,deck,top,Body);
        }else{
            wall(0,start,deck,top,Body);
            boarding(leaf,gate,last,length);
        }
        for(int i=0;i<10;i++)window(p.at(i),pitch,deck,top,1.,2.371,.95,Body);
        stripe(0.,gate-.45,1.681,1.822);
        stripe(gate+.45,length,1.681,1.822);
        // Three tapered ribbons over the romanised name on the luggage end.
        double x=gate<start?-1.716:1.918-length;
        for(int i=-1;i<=1;i++)for(int n=0;n<12;n++){
            auto t=[&](int j,int side){
                double u=(j-6.)/6.;
                double h=(.047+.071*(1.-std::abs(i)))*(1.-u*u);
                return V{x+k*(1.041*u+.133*i),y(.008),2.569+i*.117-.143*std::sin(1.886*u)+side*h*.5};
            };
            m.quad(i?CabMist:Paint,t(n,-1),t(n+1,-1),t(n+1,1),t(n,1));
        }
        numberPlate(m,{x,y(.013),2.251},{0.,double(k),0.},{-double(k),0,0},"SHIMAKAZE",.098,Paint,Body,false);
    }
    void gallery(double length,double gate,Model& leaf)const{
        const double start=counter-bay*.5,end=start+bay*9.;
        boarding(leaf,gate,0.,2.562);
        window((2.562+start)*.5,start-2.562,deck,top,1.3,2.486,1.105,Body);
        for(int i=0;i<9;i++){
            const double t=counter+i*bay;
            window(t,bay,2.12,top,1.1,2.957,1.49,Paint);
            const double a=t-.5*bay,b=a+bay;
            if(i>=3 && i<=6){
                window(t,bay,.793,1.835,1.1,1.261,.62,Paint);
                wall(a,b,.325,.793,Body);
                wall(a,b,1.835,2.12,Paint);
                stripe(a,b,1.817,2.064);
            }else{
                wall(a,b,.966,2.12,Paint);
                wall(a,b,.759,.966,Body);
                stripe(a,b,1.817,2.064);
            }
            sheet(Body,a,b,.782,.864,.004);
        }
        const double lo=start+bay*3.,hi=lo+bay*4.;
        for(int j:{-1,1}){
            const double a=j==1?hi:lo;
            const double b=a+1.097*j;
            m.quad(Body,{-a,y(.007),.325},{-b,y(.007),.772},{-b,y(.007),.899},{-a,y(.007),.899});
            for(int i=-2;i<=2;i++){
                m.box(Plaster,{-a-.302*j,y(.012),.659+i*.032},{.379,.012,.012});
            }
        }
        wall(end,length,.966,top,Paint);
        sheet(Body,end,length,.966,.985,.005);
        stripe(end,length,1.817,2.064);
        stripe(0.,gate-.45,1.681,1.822);
        stripe(gate+.45,2.135,1.681,1.822,.167);
        blue(start-.264,start,3.155,top,-.941,0.);
    }
    void suite(double length,double gate,Model& leaf)const{
        // The rooms present a broad bay to the coast. Smaller lights
        // on the opposite side serve the passage behind them.
        wall(0.,2.523,deck,top,Paint);
        stripe(0.,1.583,1.817,2.066,.312);
        if(k<0){
            window(western,3.492,deck,top,1.7,2.461,1.225,Paint);
            window(japanese,2.932,deck,top,1.7,2.461,1.225,Paint);
        }else{
            const double width=(8.947-2.523)/3.;
            for(int i=0;i<3;i++)window(2.523+width*(i+.5),width,deck,top,1.3,2.461,1.225,Paint);
        }
        const double start=saloon-booth*.5;
        boarding(leaf,gate,8.947,start);
        blue(8.947,9.524,2.332,top,0.,0.);
        blue(8.947,9.524,1.922,2.332,0.,0.);
        blue(8.947,8.947,1.458,1.922,0.,.577);
        blue(9.524,10.423,panel,top,0.,.324);
        for(int i=0;i<3;i++){
            double d=saloon+booth*i;
            window(d,booth,deck,top,1.7,2.461,1.225,Body);
        }
        window(start+3*booth+(length-start-3*booth)*.5,length-start-3*booth,deck,top,1.3,2.461,1.225,Body);
        stripe(10.984,length,1.681,1.807,.218);
    }
};
// Ribbed switchgear and short, transversely mounted compressor modules.
// The café has a dropped well between the two trucks.
void underside(Model& m,const Spec& s,Plan p){
    const double mid=s.length(p.car)*.5+(p.cab()?.689:0.);
    if(p.cafe()){
        m.box(Iron,{-12.141,0,.301},{6.118,3.298,.068});
        m.box(Iron,{-7.142,0,.791},{3.869,3.264,.052});
        m.box(Iron,{-16.616,0,.791},{2.844,3.264,.052});
        m.box(Body,{-4.873,0,.862},{.649,3.294,.212});
        return;
    }
    for(int k:{-1,1}){
        for(int j=-3;j<=3;j++){
            const double x=-mid+j*1.313;
            const double r=j%3==0?.103:.112;
            if((k==1 && !p.motor() && std::abs(j)>=2) || (k<0 && j==3)){
                for(double z:{.547,.794}){
                    m.tube(Iron,{x-.608,.988*k,z},{x+.608,.988*k,z},r,14);
                    for(double d:{-.448,.44})
                        m.tube(Alloy,{x+d-.017,.988*k,z},{x+d+.017,.988*k,z},r+.013,12);
                }
            }else{
                const bool vent=(k==1 && p.motor()) || j%2==0;
                m.box(Iron,{x,.825*k,.679},{1.284,.782,.542});
                m.box(Alloy,{x,1.229*k,.676},{1.243,.031,.51});
                for(int q:{-1,1}){
                    const double centre=x+.301*q;
                    m.box(vent?Iron:Zinc,{centre,1.248*k,.676},{.574,.012,.471});
                    if(vent){
                        for(int i=-4;i<=4;i++)
                            m.box(Alloy,{centre,1.258*k,.678+i*.047},{.574,.017,.021});
                    }else{
                        m.box(Iron,{x+.071*q,1.258*k,.665},{.063,.019,.109});
                        m.box(Silver,{x+.071*q,1.269*k,.668},{.02,.012,.067});
                    }
                }
            }
        }
    }
}
}
void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const Plan p=plan(car);
    const auto role=roleOf(s,car);
    const double lo=p.cab()?seam:0.,hi=s.length(car),h=shellHeight(s,role,car);
    const double gate=p.cab()?-s.door():-entryCenter(s,role,0,car);
    for(int k:{-1,1}){
        Wall w{m,k,h-.36};
        Model& leaf=doors && k==(car==5?-1:1)?(*doors)[0]:m;
        if(p.cab())w.observationCar(p,hi,gate,leaf);
        else if(p.cafe())w.gallery(hi,gate,leaf);
        else if(p.rows)w.standard(p,hi,gate,leaf);
        else w.suite(hi,gate,leaf);
        w.sill(lo,p.cafe()?counter-bay*.5:hi);
        if(p.cab()){
            const double y=w.y();
            m.quad(Body,{-seam,y,.344},{-3.094,y,.966},{-3.094,y,.979},{-seam,y,.979});
            m.quad(Iron,{-seam,y,.226},{-3.095,y,.922},{-3.095,y,.966},{-seam,y,.344});
        }
        m.box(p.high()?Paint:Body,{-(lo+hi)*.5,w.y(-.01),h-.344},{hi-lo,.032,.032});
    }
    for(int j=0;j<48;j++){
        auto edge=[&](int i){return coachEdge(s,-lo,h,false,true,i);};
        auto n=[&](V a){return V{0.,.663*std::pow(a.y/1.65,5),(a.z-h+.36)/.36}.unit();};
        V a=edge(j),b=edge(j+1);
        std::array<double,3> cut=p.cab()?std::array<double,3>{lo,18.44,hi}:
            p.cafe()?std::array<double,3>{lo,3.115,hi}:
            std::array<double,3>{lo,car==3?10.768:hi,hi};
        for(int i=0;i<2;i++)if(cut[i+1]-cut[i]>.001){
            V t{lo-cut[i],0,0},d{lo-cut[i+1],0,0};
            bool azure=p.cafe()?i==1:(p.cab() || car==3) && !i;
            m.smooth(azure?Paint:Body,a+t,a+d,b+d,b+t,n(a),n(a),n(b),n(b));
        }
    }
    if(!p.cafe())m.box(Iron,{-(hi+lo)*.5,0,.937},{hi-lo,3.254,.067});
    else{
        m.box(Iron,{-2.314,0,.939},{4.628,3.262,.059});
        for(double x:{-3.914,-16.082})
            m.box(Body,{x,0,.819},{.164,3.246,.203});
    }
    underside(m,s,p);
    gangwayEnd(m,s,h,false,role,Body);
    interior(m,s,p,seats,separate);
}
void roof(Model& m,const Spec& s,int car){
    const auto p=plan(car);
    const double h=shellHeight(s,roleOf(s,car),car);
    auto unit=[&](double x,double w,double height){
        m.box(Alloy,{x,0,h+.032},{w,2.017,.193});
        m.box(Zinc,{x,0,h+height*.5},{w-.117,1.976,height});
        for(int k:{-1,1}){
            m.box(Body,{x,.988*k,h+height-.04},{w-.195,.083,.06});
            for(int side:{-1,1}){
                const double u=x+side*(w*.5-.619);
                m.box(Iron,{u,.996*k,h+height*.492},{.976,.026,height*.638});
                for(int i=-7;i<=7;i++)
                    m.box(Alloy,{u+.06*i,1.016*k,h+height*.5},{.017,.026,height*.636});
            }
            for(int i=0;i<2;i++){
                const double d=x+(i-.5)*w*.452;
                const V pos{d,k*.478,h+height+.002};
                m.tube(Iron,pos,pos+V{0,0,.016},.391,19);
                for(int j=-5;j<=5;j++){
                    const double v=.067*j;
                    m.box(Alloy,pos+V{v,0,.024},{.027,2.*std::sqrt(.15-v*v),.023});
                }
            }
        }
    };
    if(p.motor()){
        for(double d:{7.913,12.041})unit(-d,3.953,.278);
        if(car==3 || car==4)unit(-1.829,3.084,.237);
        m.box(Rubber,{-10.,0,h+.027},{19.806,.146,.083});
        for(int k:{-1,1}){
            m.box(Body,{-9.978,.516*k,h+.013},{19.319,.074,.068});
            for(double d:{1.017,5.36,14.574,18.788})
                m.tube(Iron,{-d,.516*k,h},{-d,.516*k,h+.15},.113,9);
        }
    }else if(p.cafe()){
        unit(-1.638,2.856,.166);
    }else{
        // Aerial on the lowered fairing behind the high-deck lounge.
        const double x=.788-s.length(car);
        m.box(Body,{x,0,h+.041},{1.054,1.039,.136});
        m.box(Zinc,{x,0,h+.117},{.38,.303,.06});
        m.tube(Iron,{x,0,h+.132},{x,0,h+.27},.074,10);
        m.box(Body,{x,0,h+.251},{.574,.157,.163});
    }
}
}
