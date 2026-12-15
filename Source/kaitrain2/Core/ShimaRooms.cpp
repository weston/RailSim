#include "Shima.h"

namespace rail::shima {
namespace {
struct Salon {
    Model& m;
    Seating* seats;
    void place(V position,double facing)const{
        if(seats)seats->push_back({position,facing});
    }
    void screen(double d,double y,double span,Surface color)const{
        m.box(color,{-d,y,2.305},{.059,span,2.311});
        m.box(Oak,{-d,y,deck+.041},{.084,span,.084});
    }
    void seat(V centre,double facing,Surface color,bool towel,bool high=false)const{
        place(centre,facing);
        Model p;
        p.box(CharcoalWeave,{0,0,-.267},{.472,.583,.337});
        upholster(p,color,{.023,0,-.067},{.274,.306,.088},{.056,.023,.061},false);
        upholster(p,color,{-.212,0,.195},{.092,.306,.216},{.059,.019,.052},false);
        upholster(p,color,{-.256,0,.56},{.089,.305,.162},{.054,.018,.041},false);
        if(high)p.box(color,{-.268,0,.959},{.073,.303*2.,.529});
        if(towel){
            upholster(p,Linen,{-.16,0,.627},{.027,.136,.118},{.011,.038,.019},false);
            p.box(Stripe,{-.133,0,.631},{.005,.064,.007});
        }
        const double c=std::cos(facing),s=std::sin(facing);
        m.mount(p,{centre,{c,s,0},{-s,c,0}});
    }
    void table(double x,double y,double z,double width,double depth,Surface mat)const{
        m.tube(Alloy,{x,y,deck},{x,y,deck+.036},.219,14);
        m.tube(Oak,{x,y,deck+.033},{x,y,z-.033},.103,14);
        upholster(m,mat,{x,y,z},{.5*width,.5*depth,.034},{.077,.153,.018},false);
    }
    void compartments()const{
        // Sliding partitions are separated from the window wall by
        // a continuous passage. The two rooms share one bulkhead.
        for(double d:{2.659,6.015,8.982})screen(d,-.395,2.378,CamphorWood);
        for(auto [d,w]:{std::pair{4.335,3.354},std::pair{7.499,2.968}}){
            m.box(CherryWood,{-d,.792,2.297},{w,.084,2.298});
            m.box(Oak,{-d,.785,2.309},{.864,.153,2.256});
            m.box(Alloy,{-d-.378,.689,2.044},{.026,.054,.294});
            m.box(StripLamp,{-d,-1.341,3.327},{w-.038,.047,.024});
            m.box(Linen,{-d,-1.442,3.295},{w,.177,.133});
        }
        // L-shaped sofa, stool, mirror and a low table.
        for(int i=0;i<2;i++){
            seat({-4.814-.632*i,.224,1.624},-pi*.5,PlumWeave,true);
            seat({-5.544,-.434-.632*i,1.624},0.,PlumWeave,true);
        }
        m.box(PlumWeave,{-5.829,.194,1.661},{.269,.636,.951});
        m.tube(CocoaWeave,{-3.367,-.612,deck},{-3.367,-.612,1.507},.211,16);
        m.tube(PlumWeave,{-3.367,-.612,1.508},{-3.367,-.612,1.602},.233,19);
        table(-4.466,-.681,1.813,1.243,.668,Linen);
        m.box(Oak,{-2.855,-.596,1.998},{.284,1.786,.066});
        m.box(Bronze,{-2.707,-.457,2.573},{.053,1.411,.824});
        m.box(Silver,{-2.74,-.457,2.573},{.018,1.368,.776});
        // Sunken leg well between four low, indigo lounge seats.
        m.box(CocoaWeave,{-japanese,-.401,deck+.107},{2.88,2.316,.214});
        m.box(Seal,{-japanese,-.483,deck+.196},{1.23,1.741,.057});
        for(int k:{-1,1}){
            for(int i:{-1,1}){
                double u=-japanese+.936*k,v=-.498+.328*i;
                seat({u,v,1.664},k==1?pi:0.,IndigoWeave,false);
                m.box(Carmine,{-japanese+.247*k,v,1.923},{.253,.412,.008});
                m.tube(Stripe,{-japanese+.327*k,v,1.929},{-japanese+.327*k,v,1.945},.031,8);
            }
            m.box(CherryWood,{-japanese+.725*k,-.482,1.575},{.083,1.285,.412});
        }
        table(-japanese,-.48,1.885,.913,1.722,Console);
        m.box(Seal,{-6.072,-.339,2.428},{.08,1.035,.613});
        m.box(Console,{-6.121,-.339,2.428},{.021,.988,.568});
        m.box(Carmine,{-8.936,-1.143,2.341},{.069,.815,2.23});
        m.box(DeckLamp,{-8.886,-1.107,2.347},{.035,.104,2.225});
        m.box(DeckLamp,{-japanese,-1.107,3.442},{2.824,.101,.023});
    }
    void boothAt(int n)const{
        const double d=saloon+n*booth;
        for(int k:{-1,1}){
            const double x=-d+.747*k;
            for(int i=-1;i<=1;i++)seat({x,-.491+i*.619,1.608},k==1?pi:0.,RiverWeave,true,true);
            m.box(CharcoalWeave,{x,-1.454,1.756},{.704,.049,.197});
            m.box(Silver,{x+.276*k,.536,2.179},{.048,.046,2.038});
            m.box(Glazing,{x+.311*k,-.448,2.257},{.026,2.025,2.164});
            m.box(Glazing,{x,-.483,2.926},{.497,1.976,.042});
            for(int j:{-1,1})
                m.tube(Alloy,{x+.188*j,-1.515,2.933},{x+.188*j,.491,2.933},.019,9);
            m.tube(StripLamp,{x+.244*k,-1.448,3.113},{x+.244*k,.466,3.113},.018,8);
        }
        table(-d,-.516,1.886,.524,1.887,Linen);
    }
};
}
void rooms(Model& m,Seating* seats){
    Salon salon{m,seats};
    m.box(Linen,{-9.964,0,3.473},{19.888,3.087,.084});
    m.box(StripLamp,{-9.996,1.131,3.426},{19.842,.044,.019});
    salon.compartments();
    for(int i=0;i<3;i++)salon.boothAt(i);
    m.box(CamphorWood,{-1.254,1.057,2.242},{2.278,.956,2.187});
    m.box(CamphorWood,{-1.254,-1.057,2.242},{2.278,.957,2.187});
    salon.screen(18.143,-.442,2.256,Oak);
    m.box(CamphorWood,{-19.181,-.259,2.263},{1.42,.125,2.223});
}
}
