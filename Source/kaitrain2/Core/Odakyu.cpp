#include "Odakyu.h"
#include "CarGlass.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::odakyu {
namespace {
struct Skin {
    Model& m;
    int k;
    double y(double d=0)const{return k*(1.65+d);}
    void sheet(Surface mat,double a,double b,double z,double h,double lift=0.)const{
        if(a>=b || z>=h)return;
        double v=y(lift);
        m.quad(mat,{-a,v,z},{-b,v,z},{-b,v,h},{-a,v,h});
    }
    void wall(double a,double b)const{
        if(b<=a)return;
        sheet(Paint,a,b,through,3.697);
        sheet(CocoaWeave,a,b,through,low,-.081);
        sheet(Linen,a,b,low,3.697,-.081);
        sheet(Stripe,a,b,1.718,1.759,.006);
        m.box(Silver,{-.5*(a+b),y(-.081),low-.029},{b-a,.053,.058});
    }
    // A pair of seat rows shares each large pane. The pilasters sit
    // behind the charcoal band, with a narrow flush seal on the outside.
    void glass(double left,double right)const{
        const double x=-(left+right)*.5,span=right-left;
        const double h=(high+low)*.5;
        glass::window(m,x,y(),span-.142,h,.936,span,Seal,.53,.119);
        glass::window(m,x,y(-.081),span-.146,h,.938,span,Linen,.53,.119,true,true);
        const double border=span*.5-.023;
        for(int j:{-1,1}){
            m.box(Seal,{x+border*j,y(-.043),h},{.046,.099,1.048});
            m.box(Iron,{x+(border+.012)*j,y(.009),h},{.011,.016,1.047});
            m.box(Linen,{x+border*j,y(-.092),h},{.047,.028,1.046});
        }
    }
    void ribbon(double a,double b)const{
        sheet(Paint,a,b,through,low-.03);
        sheet(Stripe,a,b,1.718,1.759,.006);
        sheet(Paint,a,b,high+.03,3.697);
        sheet(CocoaWeave,a,b,through,low-.03,-.081);
        sheet(Linen,a,b,high+.03,3.697,-.081);
        const double x=-(a+b)*.5,d=b-a;
        m.box(Linen,{x,y(-.129),low-.048},{d,.136,.044});
        m.box(Silver,{x,y(-.139),low-.075},{d,.152,.018});
        m.box(Seal,{x,y(-.066),high+.018},{d,.14,.017});
        m.box(Seal,{x,y(-.071),low-.018},{d,.131,.021});
        m.box(Seal,{x,y(-.095),through+.04},{d,.049,.065});
    }
    void windows(const Saloon& plan)const{
        const bool shortFirst=plan.end() || plan.rows==16 || plan.car==5;
        ribbon(plan.start(),plan.last());
        for(int i=0;i<plan.rows;){
            const bool half=i==0 && shortFirst;
            const int n=half?1:std::min(2,plan.rows-i);
            const double a=i==0?plan.start():plan.at(i)-pitch*.5;
            const double b=i+n==plan.rows?plan.last():plan.at(i+n)-pitch*.5;
            glass(a,b);i+=n;
        }
    }
    // service hatch at the gangway, crew door behind the panorama and
    // the separate flush passenger entrance each have their own glazing.
    enum Door { Staff, Crew, Gate, Access };
    void entry(Model& leaf,double d,Door type)const{
        const bool board=type>=Gate;
        const double w=type==Staff?.608:type==Crew?.623:type==Gate?.873:.938;
        const double height=board?3.134:3.098;
        const double a=d-w*.5,b=d+w*.5;
        sheet(Paint,a,b,height,3.697);
        sheet(Linen,a,b,height,3.697,-.081);
        for(double at:{a,b}){
            m.box(Seal,{-at,y(-.032),(through+height)/2},{.025,.097,height-through});
            m.box(Silver,{-at,y(-.092),(through+height)/2},{.027,.041,height-through});
        }
        m.box(Body,{-d,y(.006),height},{w+.027,.021,.019});
        m.box(Silver,{-d,y(-.065),through-.008},{w,.194,.023});
        const double center=board?2.223:2.642;
        const double slot=board?.119:type==Staff?.288:.318;
        const double h=board?1.379:type==Staff?.859:.528;
        const double band=h*.5+.085;
        const double offset=board?-.171:0.;
        const double span=w-.019-2*std::abs(offset);
        const double x=-d+offset;
        const double bottom=center-band,top=center+band;
        glass::window(leaf,x,y(-.003),slot,center,h,span,Paint,band,board?.152:type==Crew?.702:.328);
        glass::window(leaf,x,y(-.062),slot,center,h,span,Linen,band,board?.152:type==Crew?.702:.328,true);
        auto fill=[&](double u,double v,double z,double t){
            if(t<=z || u>=v)return;
            const double p=-(u+v)*.5;
            leaf.box(Paint,{p,y(-.022),.5*(z+t)},{v-u,.038,t-z});
            leaf.box(Linen,{p,y(-.051),.5*(z+t)},{v-u,.023,t-z});
        };
        if(board)fill(a+.0095,-x-span/2,bottom,top);
        fill(a+.0095,b-.0095,through,bottom);
        fill(a+.0095,b-.0095,top,height);
        leaf.box(Alloy,{-d,y(-.071),1.371},{w-.023,.025,.206});
        if(board){
            leaf.box(Stripe,{-d+.113,y(),1.738},{w-.246,.012,.042});
            leaf.box(Iron,{-d+.319,y(-.073),2.066},{.06,.017,.386});
            leaf.tube(Alloy,{-d+.32,y(-.108),1.937},{-d+.32,y(-.108),2.188},.013,8);
            m.box(Alloy,{-d,y(-.091),1.162},{w+.18,.196,.079});
            m.box(Seal,{-d,y(-.081),1.207},{w+.106,.166,.012});
            m.box(DeckLamp,{-d,y(-.061),1.238},{w-.071,.054,.013});
        }else{
            m.box(Silver,{-d,y(.017),1.076},{w+.068,.16,.039});
            m.box(Iron,{-d,y(.037),1.102},{w-.029,.127,.019});
            m.box(Body,{-d+.217,y(.009),1.963},{.066,.024,.162});
            m.tube(Alloy,{-d+.217,y(.025),2.003},{-d+.119,y(.102),2.003},.018,8);
        }
    }
    void centerCar()const{
        if(k>0){
            wall(.028,6.262);
            // A small opaque port in the accessible washroom.
            m.box(Body,{-1.084,y(.009),2.486},{.323,.042,.478});
            upholster(m,CabBlue,{-1.084,y(.033),2.486},{.138,.027,.222},{.076,.013,.071},false);
        }else{
            wall(.028,.468);
            ribbon(.468,1.657);glass(.468,1.657);
            wall(1.657,4.051);
            ribbon(4.051,5.237);glass(4.051,5.237);
            wall(5.237,6.262);
        }
        numberPlate(m,{-2.849,y(.018),2.522},{0,double(k),0},{-double(k),0,0},"GSE",.223,Linen,Paint,false);
    }
};

void skirts(Model& m,const Spec& s,const Saloon& p){
    const double lo=p.end()?join:.028,hi=s.length(p.car)-.028;
    const double start=p.end()?6.187:4.11,finish=hi-4.063;
    for(int k:{-1,1}){
        Skin skin{m,k};
        skin.sheet(Paint,lo,hi,.865,through);
        skin.sheet(Seal,lo,hi,.843,.865);
        // Fairings over the underfloor equipment taper up into the
        // wheel wells. Keep the inspection hatches above the axle boxes.
        const double side=skin.y(-.025);
        for(double d:{start,finish}){
            const double x=d==start?.313:-.313;
            m.quad(Alloy,{-d,side,.837},{-d+x,side,.837},{-d+.074*x,side,.241},{-d,side,.241});
        }
        constexpr int count=9;
        const double width=(finish-start)/count;
        for(int j=0;j<count;j++){
            const double x=-start-(j+.5)*width;
            m.box(Iron,{x,side-k*.14,.542},{width-.004,.21,.577});
            m.box(Alloy,{x,side-.018*k,.539},{width-.021,.036,.591});
            m.box(Zinc,{x,side+.008*k,.552},{width-.043,.021,.545});
            m.box(Iron,{x+.317*width,side+.024*k,.734},{.087,.012,.036});
            if((p.car==1 || p.car==5) && (j==2 || j==6)){
                for(int h=0;h<9;h++)m.box(Alloy,{x,side+.031*k,.332+.047*h},{width-.189,.019,.023});
            }
        }
        m.box(Body,{-(lo+hi)/2,skin.y(),3.644},{hi-lo,.037,.088});
        m.box(Paint,{-(lo+hi)/2,skin.y(.012),3.562},{hi-lo,.023,.075});
        m.box(Silver,{-(lo+hi)/2,skin.y(),3.611},{hi-lo,.047,.013});
    }
}
}

void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate,bool separateInterior){
    const Saloon p=plan(car);
    const auto role=roleOf(s,car);
    const double length=s.length(car),lo=p.end()?join:.028,hi=length-.028,span=hi-lo;
    double gate=car==6?-s.door():-entryCenter(s,role,0,car);
    const double half=car==3?.469:.4365;
    for(int k:{-1,1}){
        Skin skin{m,k};
        skin.entry(doors && k==(car==6?-1:1)?(*doors)[0]:m,gate,car==3?Skin::Access:Skin::Gate);
        if(p.end()){
            skin.wall(lo,crew-.3115);
            skin.entry(m,crew,Skin::Crew);
            skin.wall(crew+.3115,p.start());
            skin.wall(gate+half,service-.304);
            skin.entry(m,service,Skin::Staff);
            skin.wall(service+.304,hi);
            numberPlate(m,{-5.166,k*1.668,1.589},{0,double(k),0},{-double(k),0,0},"GSE",.116,Linen,Paint,false);
        }else if(car==3)skin.centerCar();
        else if(gate<p.start())skin.wall(lo,gate-half);
        else{
            skin.wall(lo,p.start());
            skin.wall(gate+half,hi);
        }
        skin.windows(p);
        if(gate<p.start()){
            skin.wall(gate+half,p.start());
            skin.wall(p.last(),hi);
        }else skin.wall(p.last(),gate-half);
    }
    // Roll the edges of the aluminium body into the roof and undertray.
    for(int i=0;i<48;i++)for(bool upper:{false,true}){
        auto p=[&](int j){
            auto v=coachEdge(s,-lo,s.roof(),false,upper,j);
            if(!upper)v.z-=.083;
            return v;
        };
        V a=p(i),b=p(i+1),d{-span,0,0};
        if(upper){
            auto n=[&](V v){return V{0,.66*std::pow(v.y/1.65,5),(v.z-s.roof()+.36)/.36}.unit();};
            m.smooth(Body,a,a+d,b+d,b,n(a),n(a),n(b),n(b));
        }else m.quad(Iron,a,b,b+d,a+d);
    }
    m.box(Carpet,{-(lo+hi)/2,0,through-.041},{span,3.166,.082});
    m.box(Iron,{-(lo+hi)/2,0,.861},{span,3.212,.065});
    gangwayEnd(m,s,s.roof(),false,role,Paint);
    skirts(m,s,p);
    saloon(m,s,p,seats,separate,separateInterior);
}

void roof(Model& m,const Spec& s,int car){
    // Car 4's collector is mounted over the service block.
    const bool back=car==5;
    const auto p=plan(car);
    const double a=p.end()?6.17:((car==1 || car==3)?4.11:.16);
    const double b=s.length(car)-(back?4.11:.16);
    const double z=s.roof();
    for(int sign:{-1,1}){
        double x=sign>0?-a-2.476:-b+2.476;
        m.box(Body,{x,0,z+.047},{4.942,2.406,.133});
        for(int k:{-1,1}){
            m.box(Body,{x,k*1.201,z+.014},{4.966,.049,.341});
            for(int n=0;n<14;n++)
                m.box(Seal,{x+.118*(n-6.5),k*1.23,z+.056},{.093,.015,.136});
            for(int j:{-1,1}){
                const double u=x+1.673*j;
                m.box(Body,{u,k*.577,z+.136},{1.519,1.114,.048});
                m.tube(Iron,{u,k*.577,z+.159},{u,k*.577,z+.185},.421,18);
                for(int r=-4;r<=4;r++)
                    m.box(Body,{u+.083*r,k*.577,z+.19},{.044,.68-.016*r*r,.021});
            }
        }
        for(int j=-8;j<=8;j++)m.box(Iron,{x,.126*j,z+.128},{1.582,.076,.024});
        m.quad(Body,{x-2.477*sign,-1.219,z+.116},{x-2.477*sign,1.219,z+.116},
                    {x-3.573*sign,1.216,z-.027},{x-3.573*sign,-1.216,z-.027});
    }
    if(car%2==1){
        const double x=back?2.61-s.length(car):-2.61;
        m.box(Body,{x,0,z+.014},{3.304,2.369,.049});
        for(int k:{-1,1}){
            m.box(Seal,{x,k*1.086,z+.052},{3.179,.114,.079});
            for(int j:{-1,1})m.box(Alloy,{x+1.17*j,k*1.087,z+.122},{.118,.192,.083});
        }
    }
}
}
