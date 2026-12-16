#include "Max.h"
#include "CoachWindow.h"
#include "NumberPlate.h"

namespace rail::maxi {
namespace {
constexpr V up{0,0,1};
struct Side {
    Model& m;
    Plan p;
    int k;
    Surface skirt()const{return p.first?Body:Paint;}
    Surface roof()const{return p.first?Paint:Body;}
    Surface lining()const{return p.green()?Linen:Plaster;}
    V n()const{return {0,double(k),0};}
    V r()const{return {-double(k),0,0};}
    V at(double d,double z,double offset=0.)const{return {-d,k*(1.65+offset),z};}
    void panel(double a,double b,double lo,double hi,bool trim=true)const{
        if(b-a<.001)return;
        auto fill=[&](Surface id,double low,double high){
            low=std::max(lo,low);high=std::min(hi,high);
            if(low>=high)return;
            m.quad(id,at(a,low),at(b,low),at(b,high),at(a,high));
        };
        fill(skirt(),.905,1.95);
        fill(Stripe,1.95,p.first?2.059:2.038);
        if(p.first){
            fill(Body,2.059,2.161);
            fill(Paint,2.161,4.125);
        }else fill(Body,2.038,4.125);
        if(trim)m.quad(lining(),at(a,lo,-.093),at(b,lo,-.093),at(b,hi,-.093),at(a,hi,-.093));
    }
    void pane(double d,int floor)const{
        const bool upper=floor==1,green=upper && p.green(),flat=floor==2;
        const double x=green?.842:flat?.683:.717,y=flat?.752:upper?.691:.674;
        const double z=upper?3.32:flat?2.473:1.575;
        double a=d-x*.5,b=d+x*.5;
        const double bottom=flat?.905:upper?2.317:.905,top=flat || upper?4.125:2.317;
        const double lo=z-y*.5,hi=z+y*.5;
        panel(a,b,bottom,lo);
        panel(a,b,hi,top);
        heritage::inset(m,at(d,z),r(),n(),x,y,.139,upper || flat?roof():skirt(),Seal,Glazing,.035);
        // Recess the inner return into the wall and finish the radius
        // with a metal blind guide and a raised lip on the sill.
        for(int j:{-1,1}){
            m.box(lining(),at(d+j*(x*.5+.017),z,-.082),{.052,.104,y+.069});
            m.box(Alloy,at(d+j*(x*.5+.026),z,-.136),{.016,.023,y+.055});
            m.box(lining(),at(d,z+j*y*.5,-.083),{x+.049,.099,.045});
        }
        m.box(green?Oak:CabMist,at(d,lo-.017,-.127),{x+.099,.095,.034});
        m.box(Seal,at(d,hi-.009,-.141),{x+.046,.043,.025});
        m.box(Linen,at(d,hi-.036,-.144),{x+.011,.031,.035});
        m.box(Alloy,at(d,hi-.068,-.158),{.137,.046,.032});
    }
    void lights(double from,double to,int floor)const{
        const bool flat=floor==2,upper=floor==1;
        double d=(from+to)*.5,z=base(floor),span=to-from;
        m.box(floor==1 && p.green()?Bronze:Iron,at(d,z+.076,-.139),{span,.071,.128});
        m.box(Alloy,at(d,z+.16,-.119),{span,.084,.027});
        double h=upper?3.817:flat?3.329:2.181;
        double y=upper?.927:flat?.829:.754;
        V start{-d,k*y,h};
        m.box(lining(),start+up*.043,{span,.241,.119});
        m.box(Alloy,start-up*.016,{span,.232,.031});
        m.box(Light,start-up*.038,{span,.158,.022});
        m.box(lining(),at(d,h+.063,-.284),{span,.451,.137});
        m.box(p.green() && upper?Oak:CabMist,at(d,h-.018,-.529),{span,.082,.133});
        m.box(Seal,at(d,h-.042,-.573),{span,.024,.025});
        for(int i=0;i<int(span/.973);i++){
            V c{-from-.47-i*.973,k*1.213,h-.022};
            m.box(Alloy,c,{.056,.357,.069});
            m.box(lining(),c+V{0,k*.118,-.039},{.199,.096,.037});
            m.tube(CabSlate,c-up*.031,c-up*.064,.017,7);
        }
        for(int j=0;j<4;j++)
            m.box(CabMist,start+V{0,-k*(.179+.032*j),.046},{span,.018,.071});
    }
    void deck(double a,double b,int floor)const{
        const bool flat=floor==2;
        double lo=floor==1?2.317:.905,hi=floor==0?2.317:4.125;
        const double h=floor==1 && p.green()?.421:flat?.3415:.3585;
        for(int j=0;j<p.rows(floor);j++){
            double d=p.row(floor,j);
            panel(a,d-h,lo,hi);
            pane(d,floor);
            a=d+h;
        }
        panel(a,b,lo,hi);
    }
    void gate(const Spec& s,double d,int j,Doors* doors)const{
        Model& leaf=doors && (p.car!=s.cars-1)==(k==1)?(*doors)[j]:m;
        double half=gateWidth(p,j)*.5,a=d-half,b=d+half;
        panel(d-1.15,a,.905,4.125);
        panel(b,d+1.15,.905,4.125);
        panel(a,b,.905,1.27);
        panel(a,b,3.32,4.125);
        entryTrim(m,s,a,b,k);
        const double w=std::min(.398,half+.012);
        Side door{leaf,p,k};
        door.panel(a,b,1.27,2.178,false);
        door.panel(a,b,2.944,3.32,false);
        door.panel(a,d-w*.5,2.178,2.944,false);
        door.panel(d+w*.5,b,2.178,2.944,false);
        Surface inner=p.green()?CabGreen:p.first?CabTurquoise:CabBlue;
        auto liner=[&](double a,double b,double z,double h){
            leaf.box(inner,at((a+b)*.5,z+.5*h,-.042),{b-a,.074,h});
        };
        liner(a,b,1.279,.899);liner(a,b,2.944,.376);
        liner(a,d-.5*w,2.178,.766);liner(d+.5*w,b,2.178,.766);
        heritage::inset(leaf,at(d,2.561),r(),n(),w,.766,.122,roof(),Seal,Glazing,.038);
        for(int sign:{-1,1}){
            leaf.box(Alloy,at(d+sign*w*.5,2.56,-.052),{.027,.102,.768});
            leaf.box(Seal,at(d+sign*(half-.009),2.29,.004),{.023,.017,2.057});
        }
        leaf.box(Iron,at(d,1.323,-.082),{half*2-.051,.018,.095});
        leaf.box(CabMist,at(d,2.051,-.087),{.195,.019,.132});
        leaf.box(Carpet,at(d,2.06,-.098),{.122,.011,.023});
        m.box(Seal,at(d,3.375,.017),{.137,.052,.041});
        m.box(RedLight,at(d,3.375,.041),{.084,.036,.024});
        const double handle=d+(j?1:-1)*(half-.077);
        leaf.box(Seal,at(handle,2.231,.013),{.063,.031,.156});
        leaf.box(Alloy,at(handle,2.218,.031),{.023,.018,.13});
    }
    void vents(double d,bool motor)const{
        double h=motor?2.775:1.629;
        m.box(Seal,at(d,h,.004),{.832,.016,.361});
        for(int i=0;i<8;i++)
            m.box(motor?roof():skirt(),at(d,h-.154+i*.044,.023),{.785,.031,.025});
        for(double u:{-.278,.278})m.box(Iron,at(d+u,h,.028),{.024,.031,.346});
    }
    void cabIntake()const{
        for(int side:{-1,1}){
            V c=at(p.a()+.798+side*.274,3.793,.007);
            m.box(Alloy,c,{.522,.015,.448});
            m.box(CabSlate,c+n()*.007,{.492,.015,.423});
            for(int j=0;j<11;j++){
                V t=c+n()*.02+up*((j-5)*.0375);
                m.box(Paint,t,{.486,.014,.023});
                m.box(Silver,t+up*.011,{.486,.015,.007});
            }
            for(int j:{-1,1})m.box(Body,c+n()*.022+r()*(j*.185),{.009,.019,.421});
        }
    }
    void emblem(double d)const{
        // Original mountain and rising sun motif. Each stroke is a
        // shallow inlay in the side of the car beside the rear steps.
        V c=at(d,p.first?2.516:2.531,.006);
        const Surface ink=p.first?CabTurquoise:CabBlue;
        numberPlate(m,c,n(),r(),"MAX",.328,ink,Body,false);
        auto point=[&](double dx,double dz){return c+r()*dx+up*dz+n()*.005;};
        auto mark=[&](double a,double b,double z,double thick,Surface id){
            m.quad(id,point(a,z),point(b,z),point(b,z+thick),point(a,z+thick));
        };
        mark(-.509,.509,-.225,.022,ink);
        mark(-.509,.509,-.264,.013,p.first?Body:Stripe);
        V sun=point(.104,.29);
        m.tube(Stripe,sun,sun+n()*.002,.093,20);
        for(double dx:{-.079,.204}){
            auto start=point(dx-.241,.201)+n()*.006;
            auto peak=point(dx,dx>0?.359:.447)+n()*.006;
            auto end=point(dx+.257,.201)+n()*.006;
            m.triangle(ink,start,end,peak);
            m.triangle(Body,peak+n()*.004,(peak*.589+start*.411)+n()*.004,(peak*.589+end*.411)+n()*.004);
        }
    }
};
}

void wall(Model& m,const Spec& s,Plan p,int k,Doors* doors){
    Side side{m,p,k};
    if(p.end()){
        side.panel(s.nose(),p.a(),1.27,4.125);
        m.triangle(side.skirt(),side.at(s.nose(),1.27),side.at(p.a(),1.27),side.at(p.a(),.905));
        if(p.first)side.cabIntake();
        side.emblem(p.b()-(p.first?3.169:2.941));
    }
    if(p.extension()){
        const double from=p.fore()?0:p.b(),to=p.fore()?p.a():p.length();
        if(p.flat()){
            side.deck(from,to,2);
            side.lights(from,to,2);
        }else{
            side.panel(from,to,.905,4.125);
            side.vents((from+to)*.5,true);
        }
    }
    side.gate(s,p.a()+1.15,0,doors);
    side.gate(s,p.b()-1.15,1,doors);
    for(int level:{0,1}){
        side.deck(p.a()+2.3,p.b()-2.3,level);
        side.lights(p.a()+p.flight(),p.b()-p.flight(),level);
    }
    if(!p.end()){
        side.vents(p.a()+2.996,true);
        side.vents(p.b()-2.996,false);
        if(p.car==2 || p.car==6)side.vents(p.a()+2.996,false);
    }
    if(p.extension()){
        V at=side.at(p.fore()?p.a():p.b(),1.094,.008);
        m.box(Alloy,at,{.042,.026,.282});
    }
    const std::string number=std::to_string(p.number());
    for(int j:{0,1}){
        const double d=j?p.b()-2.061:p.a()+2.061;
        Surface band=p.green()?CabGreen:CabBlue;
        m.box(band,side.at(d,3.135,.008),{.324,.018,.252});
        numberPlate(m,side.at(d,3.135,.021),side.n(),side.r(),number,.148,Linen,band,false);
    }
}
}
