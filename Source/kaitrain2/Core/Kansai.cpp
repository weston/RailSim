#include "Kansai.h"
#include "NumberPlate.h"
#include "CarGlass.h"
#include "Gangway.h"

namespace rail::kansai {
namespace {
constexpr double floorZ=1.27,cap=3.17,glassZ=2.456,band=.627;
struct Skin {
    Model& m;
    int k;
    double top;
    double side(double d=0.)const{return k*(1.65+d);}
    void surface(Surface mat,double a,double b,double z,double hi,double out=0.)const{
        if(b<=a || hi<=z)return;
        const double y=side(out);
        m.quad(mat,{-a,y,z},{-b,y,z},{-b,y,hi},{-a,y,hi});
    }
    void flat(double a,double b)const{
        if(b<=a)return;
        surface(Paint,a,b,floorZ,top);
        surface(CamphorWood,a,b,floorZ,glassZ-band,-.081);
        surface(Linen,a,b,glassZ-band,top,-.081);
        m.box(Timber,{-(a+b)/2,side(-.09),glassZ-band},{b-a,.039,.034});
    }
    void ports(const Layout& plan)const{
        double a=plan.front(),b=plan.back();
        for(int j=0;j<plan.rows;j++){
            double x=-plan.center(j),w=plan.super()?.829:.746;
            glass::window(m,x,side(),w,glassZ,1.042,plan.pitch(),Paint,band,1.);
            glass::window(m,x,side(-.081),w+.008,glassZ,1.056,plan.pitch(),Linen,band,1.,true,true);
        }
        surface(Paint,a,b,floorZ,glassZ-band);
        surface(CamphorWood,a,b,floorZ,glassZ-band,-.081);
        surface(Paint,a,b,glassZ+band,top);
        surface(Linen,a,b,glassZ+band,top,-.081);
        m.box(CherryWood,{-(a+b)/2,side(-.091),glassZ-band},{b-a,.054,.063});
        m.box(Timber,{-(a+b)/2,side(-.121),glassZ-band+.019},{b-a,.023,.016});
        m.box(Timber,{-(a+b)/2,side(-.107),floorZ+.071},{b-a,.046,.135});
    }
    void doorway(Model& leaf,double d,bool driver)const{
        const double x=-d,w=driver?.637:gateWidth;
        const double z=driver?2.524:glassZ,r=driver?.392:.492;
        const double latch=driver?.277:.403;
        const double y=side();
        surface(Paint,d-w*.5,d+w*.5,cap,top);
        surface(Linen,d-w*.5,d+w*.5,cap,top,-.081);
        m.box(Seal,{x,y,cap},{w+.039,.033,.022});
        m.box(Silver,{x,side(-.057),floorZ-.013},{w,.14,.026});
        for(int j:{-1,1}){
            m.box(Seal,{x+j*w*.5,side(-.031),2.218},{.021,.096,1.906});
            m.box(Alloy,{x+j*w*.5,side(-.076),2.218},{.026,.036,1.902});
        }
        const double half=r+.083;
        // A thin external skin and warm inside liner share a porthole.
        glass::window(leaf,x,side(-.003),driver?.306:.444,z,2*r,w-.009,Paint,half,1.);
        glass::window(leaf,x,side(-.061),driver?.306:.444,z,2*r,w-.009,driver?CabBlue:CamphorWood,half,1.,true);
        auto panel=[&](double lo,double hi){
            leaf.box(Paint,{x,side(-.023),(lo+hi)/2},{w-.012,.04,hi-lo});
            leaf.box(driver?CabBlue:CamphorWood,{x,side(-.052),(lo+hi)/2},{w-.017,.022,hi-lo});
        };
        panel(floorZ,z-half);panel(z+half,cap);
        leaf.box(Alloy,{x,side(-.068),1.397},{w-.03,.021,.236});
        leaf.box(Silver,{x,side(.001),1.294},{w-.051,.014,.019});
        leaf.box(Seal,{x+latch,side(-.079),2.073},{.059,.021,.326});
        leaf.tube(Silver,{x+latch,side(-.105),1.924},{x+latch,side(-.105),2.214},.014,8);
        if(driver){
            m.box(Alloy,{x,side(.052),1.122},{.73,.165,.042});
            m.box(Rubber,{x,side(.034),1.149},{.669,.115,.017});
            for(int j:{-1,1}){
                const double p=x+j*.349;
                m.tube(Alloy,{p,y,1.499},{p,side(.05),1.499},.02,7);
                m.tube(Silver,{p,side(.05),1.499},{p,side(.05),2.156},.013,8);
            }
        }
    }
    void markings(const Layout& plan)const{
        const V normal{0.,double(k),0},right{-double(k),0,0};
        auto mark=[&](double at,double h,std::string_view name,double size){
            numberPlate(m,{-at,side(.011),h},normal,right,name,size,Silver,Body,false);
        };
        if(plan.cab())mark(plan.back()+(plan.super()?1.749:1.054),2.602,"RAPI:T",.136);
        if(plan.super())mark(plan.front()+.36,1.566,"SUPER",.107);
        // Rectangular service panel at the old airport baggage store.
        if(plan.car==3)for(double x:{-19.655,-17.899}){
            m.box(Body,{x,side(.003),2.206},{.021,.016,1.873});
            m.box(Body,{-18.777,side(.004),x<-19.?3.146:1.268},{1.762,.015,.022});
        }
        if(plan.cab()){
            for(int j=-2;j<=2;j++){
                const double z=2.073+.073*j;
                surface(Body,6.054,6.318,z,z+.03,.005);
            }
        }
    }
};
// The two air reservoirs flank the motor cabinets. Side louvres, quarter
// turn locks and access plates are kept behind the line of the solebar.
void equipment(Model& m,const Spec& s,const Layout& p){
    const double center=(s.length(p.car)+(p.cab()?1.46:0))*.5;
    for(int k:{-1,1}){
        const double y=k*1.063;
        for(int i=-2;i<=2;i++){
            const double x=-center+1.537*i;
            if((p.motor() && k<0 && i==2) || (!p.motor() && std::abs(i)==2)){
                for(double z:{.554,.775}){
                    const double r=z>.7?.102:.114;
                    m.tube(Iron,{x-.664,y,z},{x+.664,y,z},r,12);
                    for(double pos:{x-.421,x+.421})
                        m.tube(Alloy,{pos-.021,y,z},{pos+.021,y,z},r+.01,12);
                }
                continue;
            }
            const bool vents=(i+3+p.car)%3==0;
            m.box(Iron,{x,.858*k,.696},{1.473,.572,.413});
            m.box(Alloy,{x,k*1.139,.692},{1.444,.05,.38});
            m.box(Iron,{x,k*1.166,.696},{1.391,.024,.324});
            if(vents){
                for(int j=-5;j<=5;j++)
                    m.box(Alloy,{x,k*1.184,.696+.027*j},{1.29,.02,.013});
            }else{
                for(int j:{-1,1}){
                    m.box(Zinc,{x+.344*j,k*1.178,.697},{.665,.017,.293});
                    m.box(Iron,{x+.133*j,k*1.19,.663},{.053,.023,.074});
                }
            }
        }
    }
}
}
void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate,bool bins){
    const Layout p=plan(car);
    const double lo=p.cab()?join:0.,hi=s.length(car),top=s.roof();
    const auto role=roleOf(s,car);
    const double center=entryCenter(s,role,0,car);
    const double gate=p.turns()?hi+center:-center;
    for(int k:{-1,1}){
        Skin skin{m,k,top-.36};
        skin.ports(p);
        skin.doorway(doors && k==(p.turns()?-1:1)?(*doors)[0]:m,gate,false);
        if(p.cab()){
            skin.flat(lo,crew-.3185);
            skin.doorway(m,crew,true);
            skin.flat(crew+.3185,p.front());
        }else if(gate<p.front()){
            skin.flat(lo,gate-.5);
            skin.flat(gate+.5,p.front());
        }else skin.flat(lo,p.front());
        if(gate>p.back()){
            skin.flat(p.back(),gate-.5);
            skin.flat(gate+.5,hi);
        }else skin.flat(p.back(),hi);
        skin.markings(p);
        skin.surface(Paint,lo,hi,.931,floorZ);
        for(int j=0;j<5;j++){
            const double z=1.051+j*.039;
            m.beam(Paint,{-lo,skin.side(),z},{-hi,skin.side(),z},.029,.018);
        }
        m.box(Body,{-.5*(lo+hi),skin.side(),.938},{hi-lo,.018,.036});
        m.box(Alloy,{-.5*(lo+hi),skin.side(),top-.324},{hi-lo,.052,.026});
        m.box(Paint,{-.5*(lo+hi),skin.side(.019),top-.293},{hi-lo,.032,.054});
        // Retractable step below the single plug door.
        m.box(Body,{-gate,skin.side(-.074),1.063},{1.18,.19,.067});
        m.box(Alloy,{-gate,skin.side(-.027),1.107},{1.11,.208,.03});
        for(int j=0;j<3;j++)m.box(Iron,{-gate,skin.side(-.066+.044*j),1.125},{1.049,.015,.011});
    }
    for(int i=0;i<48;i++)for(bool upper:{false,true}){
        auto edge=[&](int j){return coachEdge(s,-lo,top,false,upper,j);};
        V a=edge(i),b=edge(i+1),d{lo-hi,0,0};
        if(upper){
            auto n=[&](V p){return V{0,.66*std::pow(p.y/1.65,5),(p.z-top+.36)/.36}.unit();};
            m.smooth(Paint,a,a+d,b+d,b,n(a),n(a),n(b),n(b));
        }else m.quad(Iron,a,b,b+d,a+d);
    }
    m.box(Carpet,{-.5*(lo+hi),0,1.232},{hi-lo,3.145,.076});
    // The lower flank is almost vertical, rolling only into the belly.
    m.box(Iron,{-.5*(lo+hi),0,.968},{hi-lo,3.166,.076});
    gangwayEnd(m,s,s.roof(),false,role,Paint);
    equipment(m,s,p);
    interior(m,s,p,seats,separate,bins);
}
void roof(Model& m,const Spec& s,int car){
    const auto p=plan(car);
    const double top=s.roof();
    const bool arms=car==1 || car==4;
    const double first=arms?4.986:p.cab()?5.185:.162;
    const double last=s.length(car)-(arms?4.986:.162);
    const double x=-(first+last)*.5;
    if(p.cab()){
        m.box(Body,{-4.97,0,top+.045},{1.094,1.261,.202});
        for(int i=-8;i<=8;i++)m.box(Paint,{-4.551,.066*i,top+.047},{.377,.037,.213});
    }
    m.box(Body,{x,0,top+.046},{last-first,2.494,.121});
    for(int k:{-1,1}){
        m.box(Paint,{x,k*1.247,top+.072},{last-first,.037,.247});
        m.box(Silver,{x,k*1.247,top+.191},{last-first,.046,.019});
        for(double start=first;start<last-.21;start+=1.369){
            const double span=std::min(1.366,last-start);
            m.box(Body,{-start-.5*span,k*1.267,top+.078},{span-.023,.018,.178});
            for(int j=0;j<5;j++)
                m.box(Paint,{-start-.5*span,k*1.283,top+.031*j+.026},{span-.067,.023,.018});
        }
    }
    const int bays=arms?6:p.cab()?9:12;
    for(int i=0;i<bays;i++){
        const double span=(last-first)/bays;
        const double center=-first-(i+.5)*span;
        m.box(Paint,{center,0,top+.123},{span-.016,2.44,.106});
        if(i%3==1){
            for(int k:{-1,1}){
                const V pos{center,k*.567,top+.177};
                m.tube(Body,pos,pos+V{0,0,.019},.469,24);
                for(int j=-6;j<=6;j++){
                    const double d=.067*j,len=std::sqrt(.447*.447-d*d)*2;
                    m.box(Blue,pos+V{d,0,.027},{.036,len,.024});
                }
                m.tube(Iron,pos+V{0,0,.018},pos+V{0,0,.044},.106,12);
                m.box(Body,pos+V{0,0,.052},{.959,.022,.017});
            }
        }
    }
}
}
