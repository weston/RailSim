#include "Shima.h"
#include "NumberPlate.h"

namespace rail::shima {
namespace {
void swivel(Model& m,double x){
    const double z=upper+.581;
    m.tube(Alloy,{x,-.269,upper},{x,-.269,upper+.029},.238,17);
    m.tube(Silver,{x,-.269,upper+.032},{x,-.269,z-.102},.073,13);
    m.tube(Linen,{x,-.269,z-.136},{x,-.269,z-.04},.249,21);
    upholster(m,SafflowerWeave,{x,-.261,z},{.243,.254,.068},{.17,.163,.039},false);
    // A continuous half-ring curls back around every orange stool.
    for(int j=0;j<10;j++){
        auto p=[&](int i){
            const double a=pi*i/10.;
            return V{x+.224*std::cos(a),-.262+.225*std::sin(a),z+.157+.13*std::sin(a)};
        };
        m.tube(SafflowerWeave,p(j),p(j+1),.059,7);
        const auto a=p(j),b=p(j+1);
        m.quad(SafflowerWeave,{a.x,a.y,z-.035},{b.x,b.y,z-.035},b,a);
    }
}
void drinkRail(Model& m,bool balcony){
    const int count=balcony?13:6;
    const double start=balcony?firstChair:9.563;
    const double pitch=balcony?stoolPitch:.932;
    const double z=balcony?upper+.899:lower+.742;
    for(int i=0;i<count;i++){
        const double x=-start-pitch*i;
        if(balcony)swivel(m,x);
        else{
            m.box(CocoaWeave,{x,.011,lower+.154},{.723,.534,.303});
            upholster(m,RedFabric,{x,.011,lower+.384},{.389,.335,.078},{.087,.056,.044});
            upholster(m,RedFabric,{x,.274,lower+.692},{.39,.102,.416},{.063,.068,.079});
            upholster(m,SandWeave,{x,.142,lower+.936},{.186,.056,.147},{.048,.039,.034},false);
            for(int k:{-1,1})
                upholster(m,CocoaWeave,{x+k*.358,-.023,lower+.573},{.044,.299,.131},{.027,.036,.033},false);
        }
        // Scalloped ivory top. Brass nosing and a small call button.
        for(int j=0;j<8;j++){
            auto lip=[&](int n){
                double a=n/8.;
                return V{x+(a-.5)*pitch,-.735+.079*std::cos(2*pi*a),z};
            };
            const V a=lip(j),b=lip(j+1);
            m.quad(Linen,a,b,{b.x,-1.582,z},{a.x,-1.582,z});
            m.quad(Oak,a,b,b-V{0,0,.064},a-V{0,0,.064});
            m.beam(Stripe,a,b,.021,.026);
        }
        m.box(CharcoalWeave,{x+.27,-1.372,z+.012},{.108,.081,.022});
        m.tube(Bronze,{x+.27,-1.372,z+.019},{x+.27,-1.372,z+.028},.029,10);
        m.box(Oak,{x,-1.397,z-.177},{pitch,.148,.338});
        m.box(Silver,{x,-1.439,z+.048},{pitch,.027,.037});
        for(double d:{-.233,.236})m.box(Silver,{x+d,-1.437,z+.023},{.017,.023,.05});
    }
}
void plants(Model& m,double x,double y){
    m.box(Linen,{x,y,upper+.409},{.422,.247,.923});
    m.box(CharcoalWeave,{x,y,upper+.871},{.37,.193,.021});
    for(int i=0;i<12;i++){
        double a=i*2.4;
        V start{x+.091*std::cos(a),y+.04*std::sin(a),upper+.876};
        V tip=start+V{.108*std::cos(a),.119*std::sin(a),.15+.037*(i%5)};
        m.beam(MossFabric,start,tip,.039,.015);
        if(i%2)continue;
        for(int j=0;j<5;j++){
            auto p=tip+V{.034*std::cos(j*2*pi/5.),0.,.041*std::sin(j*2*pi/5.)};
            m.tube(i%4?Linen:VioletFabric,p-V{0,.018,0},p+V{0,.012,0},.029,6);
        }
        m.tube(Stripe,tip-V{0,.022,0},tip+V{0,.022,0},.018,7);
    }
}
void stairs(Model& m,double at,double direction,double z,double y){
    for(int i=0;i<5;i++){
        const double x=-at-direction*(.133+i*.266);
        const double h=deck+(z-deck)*(.2+i*.2);
        m.box(CocoaWeave,{x,y,h-.055},{.267,.797,.11});
        m.box(Oak,{x-.126*direction,y,h-.015},{.023,.796,.03});
        m.box(Plaster,{x,y,h-.123},{.263,.791,.028});
    }
    for(int k:{-1,1})m.tube(Silver,{-at,y+.404*k,deck+.667},{-at-direction*1.332,y+.404*k,z+.669},.022,9);
}
}
void cafe(Model& m){
    // A full-height side passage lets travellers bypass both bars.
    for(auto [a,b]:{std::pair{0.,3.356},std::pair{18.951,19.95}})
        m.box(Carpet,{-(a+b)*.5,0,deck-.045},{b-a,3.178,.09});
    m.box(Carpet,{-11.152,1.117,deck-.065},{15.599,.946,.13});
    m.box(CocoaWeave,{-11.139,-.447,upper-.065},{13.039,2.221,.13});
    m.box(Linen,{-11.139,.618,upper+.353},{12.957,.09,.869});
    m.box(CherryWood,{-11.139,.616,upper+.793},{12.952,.133,.033});
    m.tube(Silver,{-4.665,.613,upper+.911},{-17.613,.613,upper+.911},.019,10);
    for(int j=0;j<13;j++)
        m.box(Silver,{-firstChair-j*stoolPitch,.617,upper+.835},{.022,.022,.139});
    m.box(Plaster,{-11.139,-.444,upper-.154},{13.039,2.199,.049});
    m.box(CocoaWeave,{-12.106,-.418,lower-.024},{6.079,2.307,.049});
    m.box(CamphorWood,{-12.106,.748,1.096},{6.089,.075,1.681});
    for(double x:{-8.999,-15.159}){
        m.box(Glazing,{x,-.411,1.145},{.024,2.207,1.652});
        for(double t:{.349,-.493,-1.472})m.box(Silver,{x,t,1.124},{.041,.038,1.603});
    }
    for(int k:{-1,1}){
        m.box(Plaster,{-11.096,k*.816,3.96},{13.286,1.041,.097});
        m.box(StripLamp,{-11.09,k*1.234,3.886},{13.201,.067,.041});
    }
    m.box(Linen,{-11.096,0,3.982},{13.279,1.196,.104});
    for(double y:{-.88,.274})m.box(StripLamp,{-12.067,y,1.862},{5.911,.036,.015});
    for(double at:{4.979,11.298,17.271})plants(m,-at,.516);
    for(int i=0;i<8;i++){
        double x=-counter-(i+.5)*bay;
        m.tube(Bronze,{x,-1.431,3.471},{x,-1.579,3.471},.073,12);
        m.tube(DeckLamp,{x,-1.425,3.405},{x,-1.425,3.532},.068,13);
        m.tube(Stripe,{x,-1.425,3.469},{x,-1.425,3.482},.079,13);
    }
    drinkRail(m,true);
    drinkRail(m,false);
    stairs(m,3.299,1.,upper,-.064);
    stairs(m,18.959,-1.,upper,-.056);
    stairs(m,7.705,1.,lower,-.139);
    m.box(Carpet,{-5.491,-.435,deck-.037},{4.527,2.216,.074});
    m.box(Carpet,{-17.065,-.434,deck-.037},{3.911,2.211,.074});
    for(double x:{-4.596,-17.682}){
        m.box(CamphorWood,{x,-1.069,2.957},{.084,.899,1.852});
        m.box(Seal,{x,-1.055,3.339},{.107,.677,.413});
        m.box(Console,{x,-1.055,3.339},{.11,.637,.377});
    }
    // Pantry, till and stacked cups by the stair landing.
    m.box(CamphorWood,{-3.345,-1.128,1.573},{2.611,.813,.838});
    m.box(Plaster,{-3.346,-1.083,2.029},{2.715,.981,.081});
    m.box(Alloy,{-3.623,-1.266,2.327},{.612,.452,.533});
    m.box(Console,{-3.623,-1.036,2.373},{.567,.042,.351});
    for(int j=0;j<4;j++){
        double x=-2.349-j*.179;
        m.tube(Linen,{x,-.949,2.07},{x,-.949,2.186},.059,12);
        m.tube(CocoaWeave,{x,-.949,2.186},{x,-.949,2.19},.052,12);
    }
}
}
