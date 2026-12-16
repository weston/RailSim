#include "Azusa.h"
#include "CarGlass.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::azusa {
namespace {
constexpr double brow=3.046;
struct Side {
    Model& m;
    Plan p;
    int k;
    double y(double t=0.)const{return k*(1.65+t);}
    void sheet(Surface s,double a,double b,double lo,double hi,double inset=0.)const{
        if(a>=b || lo>=hi)return;
        m.quad(s,{-a,y(inset),lo},{-b,y(inset),lo},{-b,y(inset),hi},{-a,y(inset),hi});
    }
    void fill(double a,double b,double lo=floor,double hi=brow,bool pocket=false)const{
        // The driver and front steps meet the flat face of the pilot.
        // Begin the tucked-in lower edge behind the passenger door.
        const bool flat=p.cab() && b<3.12;
        sheet(Body,a,b,flat && lo==floor?1.073:std::max(lo,1.431),hi);
        if(lo==floor && a<b && !flat){
            for(int j=0;j<10;j++){
                auto at=[&](int n,double d){
                    const double q=n*.1;
                    return V{-d,y(-q*q*.129),1.431-.351*q};
                };
                m.quad(Body,at(j,a),at(j,b),at(j+1,b),at(j+1,a));
            }
        }
        sheet(Linen,a,b,lo,hi,pocket?-.182:-.094);
    }
    void entrance(Model& leaf,double d,bool crew=false)const{
        const double w=crew?.584:gate,z=crew?2.55:2.271,lit=crew?.501:1.108;
        const double h=.5*lit+.047,head=crew?2.96:3.005,x=-d;
        const double a=d-.5*w,b=d+.5*w;
        fill(a,b,head,brow);
        auto band=[&](double lo,double hi){
            leaf.box(Body,{x,y(-.023),.5*(lo+hi)},{w-.017,.052,hi-lo});
            leaf.box(Linen,{x,y(-.057),.5*(lo+hi)},{w-.017,.018,hi-lo});
        };
        band(floor,z-h);
        band(z+h,head);
        for(bool in:{false,true})
            glass::window(leaf,x,y(in?-.057:.002),crew?.372:.531,z,lit,w-.017,in?Linen:Body,h,.097,in);
        for(int j:{-1,1}){
            m.box(Seal,{x+j*.5*w,y(-.013),.5*(floor+head)},{.022,.068,head-floor});
            m.box(Alloy,{x+j*.5*w,y(-.055),.5*(floor+head)},{.014,.034,head-floor});
        }
        m.box(Rubber,{x,y(-.017),head},{w+.014,.053,.028});
        m.box(Silver,{x,y(-.04),floor+.022},{w+.048,.124,.025});
        leaf.box(Body,{x,y(-.011),floor+.104},{w-.035,.029,.144});
        leaf.box(Alloy,{x,y(-.065),floor+.131},{w-.055,.014,.179});
        if(crew){
            for(int j:{-1,1}){
                V c{x+j*.313,y(.031),1.349};
                m.tube(Alloy,c,c+V{0,0,.795},.014,9);
                for(double t:{0.,.795})m.tube(Silver,c+V{0,0,t},c+V{0,-k*.051,t},.019,9);
            }
            leaf.box(Iron,{x+.169,y(.013),2.042},{.112,.035,.162});
            leaf.tube(Silver,{x+.175,y(.057),2.083},{x+.034,y(.057),2.083},.017,10);
            m.box(Alloy,{x,y(),1.064},{.689,.153,.035});
            m.box(Seal,{x,y(-.026),1.101},{w+.01,.072,.066});
        }else{
            m.box(Zinc,{x,y(-.067),1.081},{w+.024,.138,.087});
            m.box(Iron,{x,y(-.094),2.996},{w+.035,.092,.123});
            m.box(Light,{x,y(-.149),3.009},{.591,.03,.046});
            for(double t:{.194,.254,.28})m.box(Alloy,{x,y(-t),floor+.006},{w,.011,.011});
            m.box(Yellow,{x,y(-.319),floor+.005},{w,.037,.01});
        }
    }
    void windows()const{
        const double h=windowHeight*.5+.051;
        const double a=p.start(),b=p.stop();
        fill(a,b,floor,windowCenter-h);
        fill(a,b,windowCenter+h,brow);
        for(int i=0;i<p.rows();){
            // One large pane per pair of rows. The end rack has its
            // own half bay in the seventeen and fifteen row saloons.
            const int count=(p.rear() && i==0) || i==p.rows()-1?1:2;
            const double span=p.pitch()*count;
            const double x=-p.row(i)-.5*(count-1)*p.pitch();
            for(bool in:{false,true}){
                glass::window(m,x,y(in?-.094:0),span-.138,windowCenter,windowHeight,
                              span,in?Linen:Stripe,h,.127,in,in);
            }
            m.box(Plaster,{x,y(-.136),1.818},{span-.006,.173,.055});
            m.box(Alloy,{x,y(-.217),1.826},{span-.068,.029,.022});
            m.box(Seal,{x,y(-.151),2.723},{span-.035,.138,.048});
            i+=count;
        }
    }
    void car(const Spec& s,Doors* doors)const{
        const auto role=roleOf(s,p.car);
        const bool open=doors && k==(p.rear()?-1:1);
        const double begin=p.cab()?seam:0.,end=s.length(p.car);
        sheet(Paint,begin,end,brow,spring);
        sheet(Linen,begin,end,brow,spring,-.094);
        if(p.cab()){
            constexpr double crew=2.641;
            const double d=-s.door();
            fill(begin,crew-.292);
            entrance(m,crew,true);
            fill(crew+.292,d-gate*.5);
            entrance(open?doors->at(0):m,d);
            fill(d+gate*.5,p.start(),floor,brow,true);
            numberPlate(m,{-4.593,y(.008),2.406},{0,double(k),0},{-double(k),0,0},"E353",.139,Stripe,Body,false);
        }else fill(0.,p.start());
        windows();
        if(p.rear())fill(p.stop(),end);
        else{
            const int j=!p.car?1:0;
            const double d=-entryCenter(s,role,j,p.car);
            fill(p.stop(),d-.5*gate,floor,brow,true);
            entrance(open?doors->at(j):m,d);
            fill(d+.5*gate,end);
            if(p.green()){
                const double x=-17.891;
                m.box(Seal,{x,y(),2.481},{.617,.032,.633});
                m.box(CabBlue,{x,y(.02),2.481},{.555,.018,.568});
                m.box(Alloy,{x,y(),1.124},{1.021,.086,.044});
                for(int side:{-1,1})m.box(Iron,{x+side*.431,y(),2.068},{.01,.014,1.855});
                m.box(Stripe,{x,y(),2.996},{.873,.014,.009});
            }
        }
        m.box(Zinc,{-(begin+end)*.5,y(-.194),1.058},{end-begin,.148,.044});
    }
};

void underframe(Model& m,Plan plan,double length){
    const double lo=plan.cab()?seam:0.,mid=plan.cab()?11.11:10.;
    m.box(Iron,{-(lo+length)*.5,0,1.006},{length-lo,2.948,.113});
    for(int k:{-1,1}){
        m.box(Seal,{-mid,k*.969,.903},{9.448,.373,.107});
        for(int i=0;i<6;i++){
            const double x=-mid+(i-2.5)*1.479;
            V c{x,.768*k,.654};
            if(i==1 && k<0){
                for(double a:{.495,.792}){
                    m.tube(Iron,{x-.603,-1.02,a},{x+.603,-1.02,a},.139,16);
                    for(double b:{-.396,.396})
                        m.tube(Alloy,{x+b,-1.02,a},{x+b+.03,-1.02,a},.147,16);
                }
                continue;
            }
            m.box(Zinc,c,{1.432,.864,.54});
            for(int j:{-1,1}){
                const double q=x+j*.346;
                const bool vent=i==2 || i==4;
                m.box(vent?Seal:Iron,{q,k*1.227,.661},{.659,.069,.467});
                if(vent)for(int r=-6;r<=6;r++)
                    m.box(Zinc,{q,k*1.271,.661+r*.032},{.631,.027,.018});
                else{
                    m.box(Zinc,{q,k*1.262,.661},{.608,.043,.412});
                    m.box(Silver,{q+j*.148,k*1.291,.729},{.023,.018,.094});
                    m.box(Enamel,{q-j*.079,k*1.286,.763},{.131,.016,.041});
                }
            }
        }
    }
}
}

void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const Plan p{car};
    for(int k:{-1,1})Side{m,p,k}.car(s,doors);
    const double start=p.cab()?visor:0.,end=s.length(car);
    for(int j=0;j<48;j++){
        auto normal=[](V v){return V{0.,.655*std::pow(v.y/1.65,5),(v.z-spring)/.36}.unit();};
        V a=coachEdge(s,-start,top,false,true,j),b=coachEdge(s,-start,top,false,true,j+1);
        const V dx{start-end,0,0};
        m.smooth(j<5 || j>=43?Paint:j<13 || j>=35?Body:Zinc,a,a+dx,b+dx,b,normal(a),normal(a),normal(b),normal(b));
    }
    underframe(m,p,end);
    gangwayEnd(m,s,top,false,roleOf(s,car),Body);
    interior(m,p,seats,separate);
}

void roof(Model& m,Plan p){
    // The condenser pack sits between both pantograph wells on car 5.
    const double d=p.cab()?11.381:10.;
    m.box(Iron,{-d,0,3.594},{5.816,2.215,.185});
    for(int k:{-1,1}){
        m.box(Zinc,{-d,k*.977,3.767},{5.613,.207,.328});
        for(int n=-3;n<=3;n++){
            V c{-d+n*.768,k*1.094,3.782};
            m.box(Seal,c,{.713,.034,.238});
            for(int j=-3;j<=3;j++)m.box(Alloy,c+V{0,k*.021,j*.029},{.691,.013,.013});
        }
        const double x=-d+k*2.392;
        m.box(Alloy,{x,0,3.953},{.927,2.092,.165});
        m.box(Iron,{-d+k*2.903,0,3.813},{.123,1.946,.306});
        for(double y:{-.691,.691})m.box(Zinc,{-d+k*2.118,y,4.047},{.226,.334,.014});
        m.box(Alloy,{-d,.812*k,3.537},{p.cab()?11.:18.59,.086,.043});
    }
    for(int j=0;j<3;j++){
        const double x=-d+(j-1)*1.239;
        m.box(Iron,{x,0,3.828},{1.223,2.02,.21});
        for(int k:{-1,1}){
            V a{x,k*.504,3.932},z{0,0,1};
            m.tube(Seal,a,a+z*.012,.429,20);
            m.tube(Alloy,a+z*.006,a+z*.042,.117,13);
            for(int i=0;i<8;i++){
                double t=i*pi*.25;
                V ray{std::cos(t),std::sin(t),0};
                m.beam(Zinc,a+z*.022+ray*.119,a+z*.025+ray*.391,.059,.022);
            }
            for(int i=-6;i<=6;i++)m.box(Silver,a+V{i*.066,0,.059},{.011,.897,.012});
        }
    }
    if(p.cab())for(double a:{5.644,6.95}){
        m.tube(Body,{-a,0,3.54},{-a,0,3.793},.057,9);
        m.tube(Zinc,{-a,0,3.793},{-a,0,3.857},.049,9);
    }
}
}
