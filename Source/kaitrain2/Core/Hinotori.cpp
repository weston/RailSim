#include "Hinotori.h"
#include "Kintetsu.h"
#include "CarGlass.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::hino {
namespace {
struct Wall {
    Model& m;
    int k;
    double top;
    bool highDeck;
    double y(double d=0)const{return k*(1.65+d);}
    void line(Model& panel,double a,double b,double z,double t,Surface finish,double offset=0)const{
        if(b<=a || t<=z)return;
        const double v=y(offset);
        panel.quad(finish,{-a,v,z},{-b,v,z},{-b,v,t},{-a,v,t});
    }
    void fill(double a,double b,double z,double t,Surface finish,double offset=-.097)const{
        line(m,a,b,z,t,finish);
        line(m,a,b,z,t,Linen,offset);
    }
    void band(Model& panel,double a,double b,bool window)const{
        line(panel,a,b,1.736,1.797,Stripe,.005);
        // Fine lines close up under the glazing, going from metallic
        // vermilion through smoked red to a deep black surround.
        for(int j=0;j<6;j++){
            double z=1.854+j*.079;
            if(window && z>1.899)break;
            line(panel,a,b,z,z+.018+j*.009,Body,.003);
        }
    }
    void blank(double a,double b,bool dark=false,bool pocket=false)const{
        if(b<=a)return;
        const double depth=pocket?-.224:-.097;
        fill(a,b,deck,2.296,Paint,depth);
        fill(a,b,2.296,top-.129,dark?Seal:Paint,depth);
        fill(a,b,top-.129,top,Paint,depth);
        if(dark)band(m,a,b,false);
        else line(m,a,b,1.736,1.797,Stripe,.005);
    }
    void light(double at,double span,double w,double z,double h,bool dark=true)const{
        const double band=h*.5+.063;
        const double a=at-span*.5,b=at+span*.5;
        const double t=highDeck?2.294:z-band;
        fill(a,b,deck,t,Paint);
        fill(a,b,t,z-band,dark?Seal:Paint);
        glass::window(m,-at,y(),w,z,h,span,dark?Seal:Paint,band,.168);
        glass::window(m,-at,y(-.097),w+.011,z,h+.015,span,Linen,band,.168,true,true);
        fill(a,b,z+band,top-.129,dark?Seal:Paint);
        fill(a,b,top-.129,top,Paint);
        if(dark)this->band(m,a,b,!highDeck);
        else line(m,a,b,1.736,1.797,Stripe,.005);
        m.box(Plaster,{-at,y(-.135),z-.5*h-.023},{w+.027,.157,.043});
        m.box(CherryWood,{-at,y(-.212),z-.5*h-.021},{w,.019,.046});
    }
    void door(Model& leaf,double d,bool crew)const{
        const double w=crew?.563:gateWidth,z=crew?2.784:2.416,h=crew?.759:.903;
        const double b=h*.5+.074,base=crew?deck+.062:deck,head=crew?3.299:3.127;
        const double x=-d;
        fill(d-w*.5,d+w*.5,head,top-.129,crew?Seal:Paint);
        fill(d-w*.5,d+w*.5,top-.129,top,Paint);
        fill(d-w*.5,d+w*.5,deck,base,Paint);
        for(int j:{-1,1}){
            m.box(Seal,{x+j*w*.5,y(-.023),.5*(base+head)},{.02,.061,head-base});
            m.box(Alloy,{x+j*w*.5,y(-.068),.5*(base+head)},{.013,.032,head-base});
        }
        m.box(Rubber,{x,y(-.032),head},{w+.064,.077,.027});
        m.box(Alloy,{x,y(-.059),base},{w+.05,.142,.016});
        const double a=d-w*.5+.01,r=d+w*.5-.01;
        const Surface trim=crew?Seal:Paint;
        line(leaf,a,r,base,z-b,Paint,-.002);
        line(leaf,a,r,z+b,head,trim,-.002);
        line(leaf,a,r,base,z-b,Linen,-.06);
        line(leaf,a,r,z+b,head,Linen,-.06);
        for(bool inside:{false,true})
            glass::window(leaf,x,y(inside?-.06:-.002),crew?.31:.193,z,h,w-.02,inside?Linen:trim,b,.224,inside);
        if(crew){
            band(leaf,a,r,false);
            for(int j:{-1,1}){
                leaf.box(Silver,{x+.191*j,y(.002),z},{.024,.019,h+.061});
                leaf.box(Silver,{x,y(.002),z+j*(h*.5+.031)},{.405,.019,.025});
            }
            leaf.box(Iron,{x+.197,y(.011),2.087},{.079,.024,.138});
            leaf.tube(Silver,{x+.197,y(.038),2.124},{x+.069,y(.038),2.124},.018,10);
            leaf.box(Silver,{x,y(.034),base-.056},{w+.091,.128,.031});
            for(int j:{-1,1})leaf.tube(Silver,{x+j*.349,y(.026),1.351},{x+j*.349,y(.026),2.301},.013,9);
        }else{
            line(leaf,a,r,1.736,1.797,Stripe,.004);
            leaf.box(Alloy,{x,y(-.064),base+.092},{w-.036,.017,.178});
            leaf.box(Seal,{x+.336,y(-.072),2.015},{.038,.018,.233});
            leaf.box(Silver,{x+.336,y(-.086),2.015},{.016,.018,.15});
        }
    }
    void wing(double d,double z)const{
        // A little gold feather engraved above the class name.
        const double x=-d;
        auto q=[&](double a,double b){return V{x-k*a,y(.009),z+b};};
        for(int j=0;j<5;j++){
            const double t=.019*j;
            V root=q(.203-t,.013*j),mid=q(-.041,-.021+.029*j);
            V end=q(-.39+t,.027+.051*j);
            m.quad(Stripe,root,mid,end,q(-.097,.013+.03*j));
        }
        m.quad(Stripe,q(.141,.004),q(.293,.13),q(.354,.111),q(.237,.009));
        numberPlate(m,{x,y(),z-.128},{0.,double(k),0.},{-double(k),0.,0.},"HINOTORI",.067,Stripe,Seal,false);
    }
    void lounge(Plan p,double gate,double end,Model& leaf)const{
        const double crew=3.635;
        blank(seam,crew-.2815,true);
        door(m,crew,true);
        blank(crew+.2815,p.begin(),true);
        wing(4.384,2.851);
        blank(p.end(),15.027,true);
        blank(15.027,gate-.45,false,true);
        door(leaf,gate,false);
        blank(gate+.45,end);
        wing(20.093,2.687);
    }
    void regular(Plan p,double gate,double end,Model& leaf)const{
        if(p.car==1 || p.car==4 || p.car==6){
            blank(0.,.207);
            light(1.177,1.94,1.698,2.591,.975);
            blank(2.147,gate-.45);
        }else blank(0.,gate-.45);
        door(leaf,gate,false);
        blank(gate+.45,p.begin(),false,true);
        blank(p.end(),end);
    }
};
}
void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    const auto p=plan(car);
    const auto role=roleOf(s,car);
    const double lo=p.premium()?seam:0.,end=s.length(car),h=shellHeight(s,role,car);
    const double gate=p.premium()?-s.door():-entryCenter(s,role,0,car);
    for(int k:{-1,1}){
        Wall w{m,k,h-.36,p.premium()};
        Model& leaf=doors && k==(car==7?-1:1)?(*doors)[0]:m;
        if(p.premium())w.lounge(p,gate,end,leaf);
        else w.regular(p,gate,end,leaf);
        for(int row=0;row<p.rows;row++){
            if(p.premium())w.light(p.at(row),p.pitch(),1.127,2.936,1.097);
            else w.light(p.at(row),p.pitch(),1.002,2.556,1.152);
        }
        w.fill(lo,end,.954,deck,Paint);
        m.box(Rubber,{-(lo+end)*.5,w.y(-.021),.952},{end-lo,.044,.023});
    }
    // Rounded stamped shoulder with a contrasting longitudinal crown.
    for(int j=0;j<48;j++){
        auto n=[&](V a){return V{0.,.663*std::pow(a.y/1.65,5),(a.z-h+.36)/.36}.unit();};
        V a=coachEdge(s,-lo,h,false,true,j),b=coachEdge(s,-lo,h,false,true,j+1);
        V t{lo-end,0,0};
        m.smooth(j<5 || j>=43?Paint:Body,a,a+t,b+t,b,n(a),n(a),n(b),n(b));
    }
    m.box(Iron,{-(lo+end)*.5,0,.949},{end-lo,3.248,.061});
    kintetsu::underframe(m,end*.5+(p.premium()?.675:0.),p.motor());
    gangwayEnd(m,s,h,false,role,Seal);
    interior(m,s,p,seats,separate);
}
}
