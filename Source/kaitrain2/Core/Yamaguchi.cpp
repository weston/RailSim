#include "Yamaguchi.h"
#include "Janney.h"
#include "NumberPlate.h"
#include "Bogie.h"

namespace rail::yama {
namespace {
constexpr V up={0,0,1};
constexpr Frame reverse={{-span,0,0},{-1,0,0},{0,-1,0}};
constexpr double belt=1.826,skin=1.384,inside=1.29,lintel=3.19;
struct Wall {
    Model& m;
    Plan plan;
    int k;
    V p(double d,double z,double y=half)const{return {-d,k*y,z};}
    void panel(double a,double b,double bottom,double top)const{
        if(b-a<.001)return;
        const double d=(a+b)*.5,z=(bottom+top)*.5;
        m.box(Body,p(d,z,skin),{b-a,.032,top-bottom});
        m.box(plan.wood()?CherryWood:CamphorWood,p(d,z,inside+.018),{b-a,.036,top-bottom});
        if(plan.green() && bottom<belt && top>belt)
            m.box(Linen,p(d,belt,1.403),{b-a,.007,.116});
        if(bottom<sill && top>=sill){
            m.box(Body,p(d,sill-.076,1.406),{b-a,.013,.056});
            m.box(PersimmonWood,p(d,1.958,1.261),{b-a,.064,.047});
            m.box(PersimmonWood,p(d,1.179,1.277),{b-a,.029,.087});
        }
    }
    void window(double d,double width,bool frosted=false)const{
        const double h=head-sill,z=(sill+head)*.5;
        // Leave the centre of the reveal open. The outside stamping
        // and inside sash are different colours.
        for(int j:{-1,1}){
            double x=d+j*(width*.5-.024);
            m.box(Body,p(x,z,1.391),{.048,.047,h});
            m.box(Seal,p(x-j*.022,z,1.353),{.035,.092,h});
            m.box(PersimmonWood,p(x,z,1.283),{.053,.091,h});
            const double t=z+j*(h*.5-.022);
            m.box(Body,p(d,t,1.391),{width,.047,.044});
            m.box(Seal,p(d,t-j*.021,1.353),{width-.063,.092,.029});
            m.box(PersimmonWood,p(d,t,1.287),{width,.092,.044});
        }
        m.box(Bronze,p(d,sill+.063,1.306),{.186,.017,.018});
        m.quad(frosted?CabMist:Glazing,p(d-width*.5+.04,sill+.039,1.353),
               p(d+width*.5-.04,sill+.039,1.353),p(d+width*.5-.04,head-.039,1.353),
               p(d-width*.5+.04,head-.039,1.353));
    }
    void door(double d,int group,Doors* moving,int openSide)const{
        const double w=plan.wood()?1.047:.84;
        const double pane=w-.188,low=2.039,high=2.793,z=(low+high)*.5;
        Model& leaf=k==openSide && moving?(*moving)[group]:m;
        auto fill=[&](double l,double h){
            leaf.box(Body,p(d,(l+h)*.5,1.348),{w,.032,h-l});
            leaf.box(CherryWood,p(d,(l+h)*.5,1.326),{w,.014,h-l});
        };
        fill(floor,low);
        fill(high,lintel);
        leaf.box(Seal,p(d,z,1.348),{pane,.031,.042});
        for(double a:{-1.,1.}){
            const double edge=d+a*w*.5;
            leaf.box(Body,p(edge-.047*a,z,1.348),{.094,.032,high-low});
            leaf.box(CherryWood,p(edge-.047*a,z,1.326),{.094,.014,high-low});
            leaf.box(Seal,p(edge-.102*a,z,1.348),{.024,.036,high-low});
            // The leaf passes through the pocket between the two skins.
            m.box(Body,p(edge+.016*a,(floor+lintel)*.5,1.402),{.056,.039,lintel-floor});
            m.box(PersimmonWood,p(edge+.036*a,(floor+lintel)*.5,1.292),{.107,.035,lintel-floor});
            auto handle=[&](double h,double y){return p(edge+a*.128,h,y);};
            for(double h:{1.922,2.443})m.tube(Iron,handle(h,1.404),handle(h,1.502),.021,9);
            m.tube(BoilerBlack,handle(1.92,1.502),handle(2.445,1.502),.02,9);
            for(double h:{1.35,1.826})leaf.box(BoilerBlack,p(d+w*.212*a,h,1.367),{w*.335,.011,.027});
            leaf.box(BoilerBlack,p(edge-.08*a,1.588,1.367),{.026,.012,.488});
        }
        if(plan.green())leaf.box(Linen,p(d,belt,1.37),{w,.012,.116});
        leaf.quad(Glazing,p(d-.5*pane,low,1.346),p(d+.5*pane,low,1.346),
                  p(d+.5*pane,high,1.346),p(d-.5*pane,high,1.346));
        m.box(Silver,p(d,floor-.022,1.353),{w+.112,.206,.047});
        m.box(Iron,p(d,.972,1.378),{w+.106,.163,.074});
        for(double a:{-1.,1.})m.box(Iron,p(d+a*w*.454,.79,1.291),{.044,.088,.344});
        m.box(Zinc,p(d,.654,1.341),{w*.947,.184,.04});
        double sign=d+(d>10.?-.801:.801);
        numberPlate(m,p(sign,3.077,1.421),{0,double(k),0},{-double(k),0,0},
                    std::to_string(plan.no),.102,Body,Linen,false);
    }
};

void side(Model& m,const Spec& train,int car,Plan plan,int k,Doors* doors,int openSide){
    const double a=plan.front(),b=plan.rear();
    Wall w{m,plan,k};
    // Long upper and lower courses outside a continuous vestibule
    // opening. These openings coincide with the saloon tables.
    auto windows=[&](double l,double h){
        w.panel(l,h,floor,sill);
        w.panel(l,h,head,lintel);
        double last=l;
        auto pane=[&](double d,double width,bool frosted=false){
            w.panel(last,d-width*.5,sill,head);
            w.window(d,width,frosted);
            last=d+width*.5;
        };
        if(plan.green()){
            if(k<0)pane(2.54,.591,true);
            pane(booth,1.419);
            for(int i=0;i<6;i++)pane(greenSeat(i),.944);
            pane(14.012,.92);
            for(double d:{16.092,18.088})pane(d,1.44);
        }else{
            if(plan.wood())pane(2.115,.579);
            for(int j=0;j<plan.bays();j++){
                if(plan.wood())for(int sign:{-1,1})pane(plan.window(j)+sign*.39,.759);
                else pane(plan.window(j),1.457);
            }
            if(plan.wood()){
                if(k>0)pane(16.929,.546,true);
            }else if(plan.museum()){
                if(k<0)for(int j=0;j<5;j++)pane(plan.window(5+j),1.44);
                else for(int j:{5,6,7})pane(plan.window(j),1.44,true);
                pane(19.569,.637);
            }else if(plan.no==2){
                pane(16.784,1.011);
                if(k>0)pane(18.034,.606,true);
            }else if(k<0)pane(18.383,.556,true);
        }
        w.panel(last,h,sill,head);
    };

    Car type=roleOf(train,car);
    double last=a;
    for(int j=0;j<doorGroups(train,type,car);j++){
        double d=-entryCenter(train,type,j,car),r=plan.wood()?.5235:.42;
        if(d-r-last>4.)windows(last,d-r);
        else w.panel(last,d-r,floor,lintel);
        w.door(d,j,doors,openSide);
        last=d+r;
    }
    if(b-last>4.)windows(last,b);
    else w.panel(last,b,floor,lintel);
    const double mid=(a+b)*.5;
    w.panel(a,b,lintel,3.499);
    m.box(Body,w.p(mid,1.067,1.374),{b-a,.052,.146});
    m.box(Body,w.p(mid,3.198,1.404),{b-a,.024,.056});
    m.box(Seal,w.p(mid,3.485,1.415),{b-a,.051,.051});
    for(double end:{a+.026,b-.026}){
        m.box(Body,w.p(end,2.248,1.401),{.047,.049,2.452});
        for(int j=0;j<16;j++){
            V c=w.p(end,1.171+j*.145,1.424);
            m.tube(Body,c,c+V{0,.009*k,0},.012,6);
        }
    }
    const char* mark=plan.green()?"OROTE":plan.no==2?"SUHA":plan.no==3?"NAHA":plan.no==4?"OHA":"SUHATE";
    V n={0,double(k),0},r={-double(k),0,0};
    numberPlate(m,w.p(10.4,1.286,1.405),n,r,std::string(mark)+"35 4001",.096,Linen,Body,false);
    if(plan.green()){
        V c=w.p(1.971,2.499,1.409);
        for(int j:{-1,1}){
            m.beam(MossFabric,c+r*(.094*j)-up*.104,c-r*(.094*j)+up*.104,.103,.039);
            m.beam(Linen,c+n*.03+r*(.126*j)-up*.138,c+n*.03-r*(.126*j)+up*.138,.018,.012);
        }
    }
}

void roof(Model& m,Plan plan){
    // Rolled roof with a tucked eave. The clerestory on car 5
    // conceals the equipment boxes behind the upper row of lights.
    auto profile=[](double a,double d,bool inner){
        const double z=3.459+(inner?.269:.406)*std::sin(a);
        return V{-d,(inner?1.292:1.427)*std::cos(a),z};
    };
    auto normal=[](double a){
        return V{0,.406*std::cos(a),1.427*std::sin(a)}.unit();
    };
    for(int j=0;j<28;j++){
        double a=pi*j/28.,b=pi*(j+1)/28.;
        auto p=profile;
        m.smooth(BoilerBlack,p(a,0,false),p(a,span,false),p(b,span,false),p(b,0,false),
                 normal(a),normal(a),normal(b),normal(b));
        m.quad(Linen,p(a,0,true),p(a,span,true),p(b,span,true),p(b,0,true));
        for(int end:{0,1}){
            double d=span*end;
            m.quad(BoilerBlack,p(a,d,false),p(a,d,true),p(b,d,true),p(b,d,false));
            m.tube(Body,p(a,d,false),p(b,d,false),.021,6);
            if((end?plan.green():plan.wood()))
                m.triangle(BoilerBlack,p(a,d,true),p(b,d,true),{-d,0,3.456});
        }
    }
    bool high=plan.wood();
    const double base=high?3.973:3.866;
    for(int k:{-1,1}){
        m.box(BoilerBlack,{-span*.5,1.349*k,3.471},{span,.139,.073});
        if(high){
            m.box(BoilerBlack,{-10.419,.914*k,3.821},{18.082,.064,.345});
            for(int j=0;j<21;j++){
                double d=1.978+.842*j;
                m.box(CabSlate,{-d,.942*k,3.84},{.806,.016,.221});
                m.box(CabMist,{-d,.949*k,3.84},{.732,.011,.175});
                for(double y:{-.186,0.,.186})
                    m.box(Iron,{-d+y,.958*k,3.84},{.019,.017,.187});
            }
            m.box(Seal,{-10.413,.956*k,3.997},{18.246,.079,.043});
        }
    }
    if(high){
        m.box(BoilerBlack,{-10.4,0,3.927},{18.189,1.872,.195});
        for(double d:{1.412,19.388})m.box(BoilerBlack,{-d,0,3.791},{.187,1.814,.333});
        for(double k:{-1.,1.})
            m.beam(BoilerBlack,{-10.4,k*.984,4.01},{-10.4,0,4.064},18.177,.04);
    }
    auto fan=[&](double d){
        const double top=high?4.081:3.983;
        m.box(Iron,{-d,0,top-.11},{3.416,1.707,.184});
        m.box(BoilerBlack,{-d,0,top-.022},{3.47,1.724,.048});
        for(double k:{-1.,1.})for(int j=0;j<24;j++)
            m.box(Seal,{-d+1.433-.121*j,.861*k,top-.076},{.061,.015,.069});
        if(!high){
            for(double k:{-1.,1.}){
                V c={-d+k*.826,0,top};
                m.tube(Seal,c,c+up*.017,.534,22);
                for(int j=-5;j<=5;j++){
                    double x=.086*j,side=std::sqrt(.271-x*x);
                    m.box(CabSlate,c+V{x,0,.024},{.03,2*side,.018});
                }
            }
        }
    };
    for(double d:{4.076,16.723})fan(d);
    for(int i=0;i<5;i++){
        V c={-6.97-i*1.716,0,base};
        if(high){
            for(double k:{-1.,1.}){
                m.box(BoilerBlack,c+V{0,.952*k,-.083},{.445,.095,.129});
                m.box(Seal,c+V{0,.998*k,-.112},{.382,.029,.106});
            }
        }else{
            m.tube(Iron,c-up*.018,c+up*.054,.218,15);
            m.tube(Seal,c+up*.052,c+up*.104,.171,15);
            m.tube(BoilerBlack,c+up*.097,c+up*.145,.234,16);
            m.box(Iron,c+up*.162,{.46,.292,.041});
        }
    }
}

void endWall(Model& m,Plan plan,int sign,bool separate,bool turned){
    const double d=sign>0?plan.front():plan.rear();
    const bool view=sign>0?plan.wood():plan.green();
    auto p=[&](double y,double z,double t=0.){return V{-d+sign*t,y,z};};
    m.box(Body,p(0,3.252),{.104,2.738,.433});
    m.box(CamphorWood,p(0,3.23,-.066),{.039,2.611,.386});
    for(int j=0;j<22;j++){
        auto a=[&](int i){return p(1.373*std::cos(pi*i/22.),3.45+.319*std::sin(pi*i/22.));};
        m.triangle(view?CamphorWood:Body,p(0,3.42),a(j),a(j+1));
    }
    for(int k:{-1,1}){
        if(view){
            m.box(Body,p(.917*k,1.483),{.092,.929,.7});
            m.box(CherryWood,p(.918*k,1.48,-.055),{.039,.932,.723});
            for(double y:{.46,1.316})m.box(PersimmonWood,p(y*k,2.421),{.098,.088,1.377});
            m.quad(Glazing,p(.471*k,1.817),p(1.317*k,1.817),p(1.317*k,3.043),p(.471*k,3.043));
            m.box(CherryWood,p(.903*k,1.826),{.121,.836,.06});
            for(double h:{2.076,2.44})m.box(Iron,p(.904*k,h,.043),{.019,.859,.024});
            m.box(Body,p(1.369*k,2.049,.02),{.117,.088,1.966});
        }else{
            m.box(Body,p(.898*k,2.083),{.072,.992,1.915});
            m.box(CamphorWood,p(.917*k,2.085,-.05),{.043,.955,1.924});
            for(int j=0;j<6;j++){
                m.box(j%2?Seal:Rubber,p(k*.535,2.147,.046+.035*j),{.038,.131+.032*(j%2),2.043});
                m.box(j%2?Seal:Rubber,p(0,3.153,.046+.035*j),{.038,1.133,.119+.026*(j%2)});
            }
            m.box(Iron,p(.904*k,2.223,.068),{.064,.126,1.528});
        }
    }
    if(!view)m.box(Seal,p(0,2.021,.119),{.015,.934,1.73});
    if(view && plan.green()!=turned){
        if(!separate)m.mount(deckDoor(),turned?reverse:Frame{});
        return;
    }
    for(double k:{-1.,1.})m.box(CherryWood,p(k*.385,2.077),{.077,.096,1.938});
    m.box(CherryWood,p(0,1.481),{.079,.781,.69});
    m.box(PersimmonWood,p(0,1.476,-.041),{.01,.639,.535});
    m.box(CherryWood,p(0,3.004),{.079,.784,.106});
    m.quad(Glazing,p(-.382,1.823),p(.382,1.823),p(.382,2.985),p(-.382,2.985));
    m.box(Stripe,p(.362,1.966,-.061),{.026,.03,.242});
}

void deck(Model& m,bool green,bool tail){
    double sign=green?-1:1;
    auto p=[&](double d,double y,double z){return V{(green?-span:0.)-d*sign,y,z};};
    for(int j=0;j<15;j++){
        m.box(Timber,p(.086+.1*j,0,1.149),{.097,2.693,.025});
    }
    for(double k:{-1.,1.}){
        m.tube(Body,p(.046,k*1.356,1.083),p(.046,k*1.356,3.49),.031,12);
        for(double z:{1.228,2.562,3.404})
            m.tube(BoilerBlack,p(.046,k*1.356,z-.028),p(.046,k*1.356,z+.028),.046,10);
        for(double d:{.103,.697,1.411})
            m.box(Body,p(d,k*1.342,1.868),{.039,.039,1.467});
        m.box(Body,p(.749,k*1.339,2.576),{1.488,.062,.053});
        for(double y:{.318,.971,1.292})m.box(Body,p(.071,k*y,1.852),{.036,.037,1.447});
        for(double d:{.234,1.213})
            m.box(Iron,p(d,k*1.326,1.167),{.097,.079,.086});
        // Tail lamp castings are hung from the outer railing.
        V c=p(.062,k*.949,1.649),n={sign,0,0};
        m.tube(Body,c-n*.082,c+n*.056,.149,20);
        m.tube(BoilerBlack,c+n*.053,c+n*.078,.105,18);
        m.tube(tail?RedLight:Carmine,c+n*.077,c+n*.096,.085,19);
        if(tail)m.lamps.push_back({c+n*.096,.085,n});
        m.tube(Seal,c-n*.091,c-n*.11,.093,15);
        m.tube(Rubber,p(.032,k*.952,1.192),p(.032,k*.952,1.52),.018,7);
    }
    m.box(Body,p(.069,0,2.58),{.066,2.701,.061});
    for(int j=0;j<9;j++){
        double z=1.217+.151*j;
        m.box(Body,p(.069,0,z),{.024,2.692,.026});
        for(double k:{-1.,1.})m.box(Body,p(.776,k*1.341,z),{1.378,.024,.026});
    }
    if(tail){
        Model mark;
        nameboard(mark,true);
        m.mount(mark,green?Frame{}:reverse);
    }
}

void underframe(Model& m,Model& trucks,const Spec& s,int car,Plan plan){
    const double centre=-span*.5;
    m.box(BoilerBlack,{centre,0,1.047},{span,2.753,.165});
    m.box(plan.green()?Carpet:PersimmonWood,{centre,0,1.129},{span-.04,2.661,.019});
    if(!plan.green()){
        for(int j=0;j<20;j++){
            double end=plan.rear()-.065,begin=plan.front()+.065;
            m.box((j%3)==0?CherryWood:Timber,{-(begin+end)*.5,-1.202+.127*j,1.137},
                  {end-begin,.123,.006});
        }
    }
    const auto wheels=axles(s,roleOf(s,car),car);
    for(int i:{0,2})truckFrame(trucks,s,roleOf(s,car),(wheels[i]+wheels[i+1])*.5,bogiePitch(s,car)*.5,car);
    for(double k:{-1.,1.}){
        m.box(Iron,{centre,.648*k,.939},{span-.331,.139,.122});
        m.tube(Iron,{-.041,1.101*k,.946},{-span+.041,1.101*k,.946},.028,8);
        for(int j=0;j<3;j++){
            V c={-6.264-j*1.28,k*.712,.662};
            m.box(Iron,c,{1.138,.921,.601});
            m.box(j==0?Body:CabSlate,c+V{0,.455*k,0},{1.091,.047,.539});
            for(double y:{-.381,.381}){
                m.box(Zinc,c+V{y,.49*k,.168},{.081,.029,.043});
                m.box(Iron,c+V{y,0,0},{.051,1.003,.66});
            }
        }
        for(double x:{-10.458,-11.886}){
            m.tube(CabSlate,{x-.627,.918*k,.64},{x+.627,.918*k,.64},.225,15);
            for(double j:{-1.,1.}){
                m.tube(Iron,{x+j*.433,.918*k,.64},{x+j*.501,.918*k,.64},.247,15);
                m.tube(Seal,{x+j*.648,.918*k,.64},{x+j*.811,.918*k,.64},.054,9);
            }
        }
        if(plan.generator()){
            m.box(CabSlate,{-13.923,k*.633,.644},{2.738,1.216,.668});
            for(int i=0;i<4;i++){
                V f={-12.92-i*.67,k*1.243,.65};
                m.box(CabMist,f,{.653,.032,.599});
                for(double a:{-.238,.238})m.box(Body,f+V{a,.026*k,0},{.046,.034,.108});
            }
        }else{
            m.box(CabSlate,{-13.424,.806*k,.614},{1.306,.862,.596});
            for(int i=0;i<11;i++)m.box(Iron,{-12.972-.091*i,k*1.24,.608},{.029,.036,.521});
        }
    }
    for(double k:{-1.,1.}){
        auto p=[&](double x,double y,double z){return V{centre+k*(10.4+x),k*y,z};};
        m.box(BoilerBlack,p(-.125,0,.874),{.315,2.487,.232});
        knuckle(m,p(.25,0,0).x,int(k),plan.wood() || plan.green());
        for(double y:{-.777,.777}){
            V start=p(-.021,y,.829);
            for(int j=1;j<=7;j++){
                double t=j/7.;
                V next=p(-.013+.172*t,y-.448*t,.826-.322*std::sin(t*pi)-.167*t);
                m.tube(Rubber,start,next,.029,7);
                start=next;
            }
            m.tube(Iron,start,p(.172,y-.474,.731),.041,9);
            m.tube(Alloy,p(.172,y-.474,.719),p(.168,y-.431,.753),.046,9);
            m.tube(Iron,p(.168,y-.431,.751),p(.033,y-.451,.924),.008,6);
            m.tube(CabSlate,p(.037,y,.729),p(.033,y,.858),.042,10);
            m.tube(Iron,p(.026,y,.857),p(.079,y,.857),.061,9);
        }
        if((k<0 && plan.green()) || (k>0 && plan.wood()))
            for(double y:{-1.12,1.12})for(double a:{-.105,.105})
                m.beam(Yellow,p(.043,y+a,.946),p(.043,y,.861),.042,.055);
    }
}
}

Model deckDoor(){
    Model m;
    const double x=balcony-span+.158;
    for(int k:{-1,1}){
        m.box(PersimmonWood,{x,k*.392,2.09},{.072,.088,1.948});
        m.box(Bronze,{x+.023,k*.345,2.39},{.041,.014,1.131});
    }
    m.box(CherryWood,{x,0,1.441},{.078,.741,.659});
    m.box(PersimmonWood,{x,0,1.742},{.094,.769,.098});
    for(double y:{-.296,.296})m.box(CamphorWood,{x+.042,y,1.416},{.025,.033,.468});
    m.box(PersimmonWood,{x,0,3.027},{.077,.767,.146});
    m.box(CherryWood,{x,0,2.193},{.058,.788,.065});
    m.quad(Glazing,{x,-.379,1.787},{x,.379,1.787},{x,.379,2.974},{x,-.379,2.974});
    m.box(Stripe,{x+.079,.387,1.985},{.039,.027,.248});
    for(double z:{1.861,2.101})m.box(Stripe,{x+.052,.387,z},{.08,.03,.034});
    return m;
}

Model coach(const Spec& s,int car,Seating* seats,Model* trucks,Doors* doors,bool separateInterior){
    Plan plan{s.number35(car)};
    // Same train on the return trip. Use the original floor plans in
    // reverse and change the platform side before separating the doors.
    const bool turned=s.tandem();
    const auto outbound=ridePreset(Series::C57);
    const int slot=6-plan.no;
    Model m,bogies;
    for(int k:{-1,1}){
        side(m,outbound,slot,plan,k,doors,turned?-1:1);
        endWall(m,plan,k,separateInterior,turned);
    }
    if(plan.wood() || plan.green())deck(m,plan.green(),car==s.cars-1);
    roof(m,plan);
    underframe(m,trucks?bogies:m,outbound,slot,plan);
    trim(m,plan,seats,separateInterior);
    if(trucks)*trucks=std::move(bogies);
    if(turned){
        auto rotate=[](Model& piece){
            for(auto& [surface,mesh]:piece.meshes)for(auto& v:mesh.vertices){
                v.x=-float(span)-v.x;
                v.y=-v.y;
                v.nx=-v.nx;
                v.ny=-v.ny;
            }
            for(auto& lamp:piece.lamps){
                lamp.center=reverse.point(lamp.center);
                lamp.normal=lamp.normal*-1.;
            }
        };
        rotate(m);
        if(trucks)rotate(*trucks);
        if(doors)for(auto& leaf:*doors)rotate(leaf);
        if(seats)for(auto& seat:*seats){
            seat.position=reverse.point(seat.position);
            seat.facing=seat.facing>.5?0:pi;
        }
    }
    return m;
}
}
