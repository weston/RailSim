#include "Ginga.h"
#include "CoachWindow.h"
#include "NumberPlate.h"

namespace rail::ginga {
namespace {
constexpr double doorHalf=.493,threshold=1.125,lintel=3.276;
struct Wall {
    Model& m;
    Plan plan;
    int k;
    V p(double d,double z,double h=0.)const{return {-d,k*(width+h),z};}
    V n()const{return {0,double(k),0};}
    V read()const{return {-double(k),0,0};}
    void panel(double a,double b,double l=1.014,double h=hip)const{
        if(a>=b || h<=l)return;
        auto patch=[&](Surface s,double x,double lo,double hi){
            if(hi<=lo)return;
            m.quad(s,p(a,lo,x),p(b,lo,x),p(b,hi,x),p(a,hi,x));
        };
        patch(plan.lacquer(),0.,l,h);
        patch(CherryWood,-.129,std::max(floor,l),std::min(h,2.055));
        patch(Linen,-.129,std::max(2.055,l),h);
        patch(PersimmonWood,-.131,std::max(floor,l),std::min(h,1.369));
    }
    void window(double d,double w,double l=sill,double h=head,bool crew=false)const{
        auto skin=plan.lacquer();
        const double a=d-w*.5,b=d+w*.5;
        panel(a,b,1.014,l);
        panel(a,b,h,hip);
        heritage::inset(m,p(d,(l+h)*.5),read(),n(),w,h-l,.081,skin,crew?Seal:Alloy,
                        crew && plan.motor()?CabMist:Glazing,.052);
        for(double z:{l,h}){
            m.quad(CherryWood,p(a,z,-.136),p(b,z,-.136),p(b,z,-.048),p(a,z,-.048));
            m.box(CamphorWood,p(d,z,-.136),{w+.034,.039,.03});
        }
        for(double x:{a,b}){
            m.quad(CherryWood,p(x,l,-.136),p(x,h,-.136),p(x,h,-.048),p(x,l,-.048));
            m.box(PersimmonWood,p(x,(l+h)*.5,-.138),{.032,.044,h-l});
        }
        if(crew){
            for(double x:{d-.363,d+.363})m.box(Seal,p(x,2.234,.003),{.017,.015,2.138});
            for(double z:{1.17,3.305})m.box(Seal,p(d,z,.003),{.736,.013,.019});
            m.box(Alloy,p(d+.271,2.064,.017),{.084,.038,.059});
            m.tube(Iron,p(d-.422,1.397,.036),p(d-.422,2.244,.036),.017);
            for(double z:{1.397,2.244})m.box(Iron,p(d-.422,z,.023),{.052,.048,.034});
        }else{
            m.box(CamphorWood,p(d,l-.029,-.165),{w+.066,.122,.048});
            m.box(Alloy,p(d,l+.007,-.027),{w,.058,.037});
        }
    }
    void gate(double d,int j,Doors* moving)const{
        Model& leaf=moving && k==1?(*moving)[j]:m;
        auto skin=plan.lacquer();
        auto part=[&](double x,double z,double w,double h){
            leaf.box(skin,p(x,z,-.051),{w,.042,h});
            leaf.box(PersimmonWood,p(x,z,-.077),{w,.012,h});
        };
        const double lo=2.256,hi=3.048;
        part(d,(lo+threshold)*.5,doorHalf*2,lo-threshold);
        part(d,(hi+lintel)*.5,doorHalf*2,lintel-hi);
        for(double i:{-1.,1.}){
            part(d+i*.421,(hi+lo)*.5,.148,hi-lo);
            m.box(Seal,p(d+i*doorHalf,2.197,-.026),{.026,.046,2.178});
            m.box(CherryWood,p(d+i*(doorHalf+.029),2.22,-.146),{.078,.095,2.054});
            m.box(skin,p(d+i*.441,.928,-.092),{.075,.186,.331});
        }
        heritage::inset(leaf,p(d,(lo+hi)*.5,-.03),read(),n(),.694,hi-lo,.083,skin,Alloy,Glazing,.041);
        for(double z:{1.173,2.116})leaf.box(Alloy,p(d,z,-.019),{.934,.027,.028});
        leaf.box(Seal,p(d-.414,1.927,-.026),{.063,.024,.207});
        leaf.box(Silver,p(d-.414,1.93,-.011),{.03,.021,.161});
        panel(d-doorHalf,d+doorHalf,lintel,hip);
        m.box(Iron,p(d,.972,-.124),{1.066,.201,.302});
        m.box(BoilerBlack,p(d,.928,.004),{.824,.067,.27});
        m.box(CabSlate,p(d,.809,.016),{.957,.19,.046});
        m.box(Yellow,p(d,threshold,-.067),{.937,.151,.029});
        const double x=d+(plan.stars()&&!j?.62:-.62);
        m.box(Alloy,p(x,2.113,.014),{.101,.033,.182});
        m.tube(Midori,p(x,2.141,.038),p(x,2.141,.054),.029,12);
        m.tube(Seal,p(x,2.068,.037),p(x,2.068,.055),.028,12);
        numberPlate(m,p(x,3.121,.023),n(),read(),std::to_string(plan.car),.097,Linen,skin);
    }
    void build(const Spec& s,Doors* gates)const{
        const Car role=roleOf(s,plan.car);
        double last=.028;
        auto light=[&](double d,double w,double l=sill,double h=head,bool crew=false){
            panel(last,d-w*.5);
            window(d,w,l,h,crew);
            last=d+w*.5;
        };
        auto entry=[&](int j){
            double d=-entryCenter(s,role,j,plan.car);
            panel(last,d-doorHalf);
            gate(d,j,gates);
            last=d+doorHalf;
        };
        if(plan.stars()){
            light(.827,.436,2.253,3.112,true);
            entry(0);
        }
        const bool shop=plan.shop();
        if(shop)light(2.897,.611);
        for(int i=plan.first();i<plan.panes();i++)light(plan.window(i),1.121);
        if(!shop)light(16.662,.624,2.142,2.904);
        entry(plan.stars()?1:0);
        double len=plan.length();
        if(shop)light(len-.974,.436,2.253,3.112,true);
        panel(last,len-.028);
        for(double d:{.046,len-.046}){
            m.box(plan.lacquer(),p(d,2.223,-.054),{.094,.103,2.414});
            m.tube(plan.lacquer(),p(d,1.014,-.044),p(d,hip,-.044),.048,9);
        }
        m.box(BoilerBlack,p(len*.5,hip,.008),{len-.073,.043,.021});
        m.box(plan.lacquer(),p(len*.5,hip+.022,.014),{len-.081,.055,.036});
        m.box(Seal,p(len*.5,1.003,-.048),{len-.074,.071,.023});
        numberPlate(m,p(shop?6.423:11.333,1.356,.008),n(),read(),plan.code(),.074,Stripe,plan.lacquer(),false);
        sideArt(m,plan,k);
    }
};
}
Model coach(const Spec& s,int car,Seating* seats,Model* trucks,Doors* doors){
    Plan plan{car};
    Model m;
    for(int k:{-1,1}){
        Wall{m,plan,k}.build(s,doors);
        coachEnd(m,plan,k);
    }
    machinery(m,s,plan,trucks);
    inhabit(m,plan,seats);
    return m;
}
}
