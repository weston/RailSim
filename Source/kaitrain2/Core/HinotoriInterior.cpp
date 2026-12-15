#include "Hinotori.h"
#include "Kintetsu.h"
#include "NumberPlate.h"

namespace rail::hino {
namespace {
void counter(Model& m){
    // Recessed coffee machine alongside the lockers in the end lobbies.
    const double x=-16.177;
    m.box(Oak,{x,-1.481,2.219},{1.412,.185,2.154});
    m.box(CamphorWood,{x,-1.181,1.581},{1.412,.744,.882});
    m.box(Linen,{x,-1.175,2.038},{1.459,.792,.046});
    m.box(Console,{x-.247,-1.238,2.499},{.561,.463,.872});
    m.box(Silver,{x-.247,-1.002,2.473},{.523,.046,.706});
    m.box(Seal,{x-.247,-.969,2.362},{.368,.029,.443});
    m.box(Iron,{x-.247,-.909,2.153},{.388,.146,.036});
    m.box(Alloy,{x-.247,-.913,2.519},{.142,.102,.083});
    for(int j=-1;j<=1;j++){
        const double u=x-.247+.124*j;
        m.tube(j?Plaster:Display,{u,-.994,2.693},{u,-.963,2.693},.033,12);
        m.tube(Carmine,{x+.254+.119*j,-1.154,2.079},{x+.254+.119*j,-1.154,2.316},.05,12);
        for(int i=0;i<6;i++)
            m.tube(Linen,{x+.254+.119*j,-1.154,2.236+.016*i},{x+.254+.119*j,-1.154,2.24+.016*i},.055,12);
    }
}
void raised(Model& m,const Plan& p){
    double length=p.end()-p.begin(),x=-p.begin()-length*.5;
    m.box(CamphorWood,{x,0,1.487},{length+.127,3.085,.694});
    m.box(PlumWeave,{x,0,high-.024},{length+.127,3.107,.048});
    for(int j=0;j<4;j++){
        double x=-p.end()-.921+j*.244,z=deck+.09+j*.18;
        m.box(PlumWeave,{x,0,z},{.246,1.047,.18});
        m.box(Bronze,{x-.107,0,z+.091},{.029,1.047,.012});
    }
    for(int k:{-1,1}){
        m.box(CherryWood,{-p.end()-.659,k*1.028,2.067},{1.333,1.013,1.849});
        m.box(CamphorWood,{-p.end()-.054,k*1.028,3.382},{.124,1.017,.967});
        m.tube(Silver,{-p.end()-.016,k*.498,2.579},{-p.end()-1.118,k*.498,1.874},.019,10);
        m.box(CamphorWood,{-19.925,k*1.032,2.276},{2.52,.999,2.271});
    }
    kintetsu::lobby(m,15.319,.109);
    kintetsu::lockers(m,15.711,1.,4);
    counter(m);
}
void vestibule(Model& m,const Plan& p){
    kintetsu::lobby(m,p.begin()-.048,.092);
    kintetsu::lobby(m,p.end()+.047,.092);
    if(p.car==1 || p.car==4 || p.car==6){
        // Bench under the low picture window. A red corner return
        // follows the bulkhead beside the free-standing luggage lockers.
        upholster(m,PlumWeave,{-1.22,-1.241,1.532},{.894,.307,.073},{.062,.069,.047},false);
        m.box(Oak,{-1.22,-1.259,1.299},{1.784,.523,.311});
        upholster(m,PlumWeave,{-.36,-.916,1.532},{.239,.429,.073},{.062,.048,.043},false);
        m.box(Oak,{-.36,-.921,1.299},{.471,.796,.311});
        kintetsu::lockers(m,.423,1.,4);
    }else{
        for(int k:{-1,1})m.box(CamphorWood,{-1.148,1.041*k,2.241},{2.097,.97,2.187});
    }
    if(p.car==3 || p.car==5){
        kintetsu::lockers(m,4.589,-1.,p.car==3?3:2);
        for(int i=0;i<3;i++)m.box(Oak,{-4.889,1.147,1.239+.671*i},{1.051,.734,.046});
    }
    if(p.car==5){
        m.box(CharcoalWeave,{-p.at(0)-.552,1.044,deck+.008},{2.191,.937,.016});
        m.tube(Silver,{-p.at(0)+.404,1.467,1.85},{-p.at(1)-.487,1.467,1.85},.019,9);
        for(int j=0;j<=1;j++)m.box(Alloy,{-p.at(j),1.164,deck+.023},{.074,.39,.03});
    }
}
void rack(Model& m,const Plan& p){
    const double start=p.begin(),length=p.end()-start,x=-start-length*.5,h=p.premium()?4.017:3.592;
    const Surface timber=p.premium()?CherryWood:CamphorWood;
    // The premium ceiling is independently dimmed to blue for arrival.
    m.box(p.premium()?CabMist:Linen,{x,0,h+.039},{length,2.857,.078});
    m.box(p.premium()?CabMist:Plaster,{x,0,h-.006},{length,.203,.021});
    for(int k:{-1,1}){
        m.box(timber,{x,k*.831,h-.056},{length,.452,.123});
        m.box(p.premium()?CabMist:StripLamp,{x,k*.554,h-.026},{length,.096,.033});
        m.box(Plaster,{x,k*.873,h-.124},{length,.374,.038});
        m.box(Glazing,{x,k*1.224,h-.222},{length,.669,.033});
        m.box(Silver,{x,k*.893,h-.204},{length,.041,.065});
        for(int i=0;i<p.rows;i++){
            const double d=-p.at(i);
            m.box(Alloy,{d+p.pitch()*.5,k*1.207,h-.128},{.029,.675,.199});
            for(int j:{-1,1}){
                m.box(Seal,{d+.191*j,k*.817,h-.148},{.062,.052,.014});
                m.box(StripLamp,{d+.191*j,k*.817,h-.157},{.042,.038,.009});
            }
        }
    }
    // Twin route monitors, car number and lit strip above the glass door.
    const double d=-p.end()+.026,z=h-.247;
    m.box(Seal,{d,0,z},{.097,1.695,.381});
    for(int k:{-1,1}){
        m.box(Enamel,{d+.052,.141+.303*k,z},{.019,.56,.283});
        m.box(CabBlue,{d+.063,.141+.303*k,z+.106},{.007,.56,.071});
        m.box(Carmine,{d+.063,.141+.303*k,z-.039},{.007,.476,.017});
        for(int j=-3;j<=3;j++)
            m.box(Seal,{d+.071,.141+.303*k+.073*j,z-.039},{.009,.017,.032});
    }
    numberPlate(m,{d+.051,-.571,z},{1,0,0},{0,1,0},std::to_string(p.car+1),.15,Linen,Seal,false);
}
}
void interior(Model& m,const Spec& s,Plan p,Seating* seats,bool separate){
    const double hi=s.length(p.car),lo=p.premium()?seam:0.;
    m.box(Carpet,{-(lo+hi)*.5,0,deck-.046},{hi-lo,3.134,.092});
    if(p.premium())raised(m,p);
    else vestibule(m,p);
    rack(m,p);
    const Model fixed=separate?Model{}:upright(chair(p.premium()),p.premium());
    const double sign=p.car==7?-1.:1.;
    for(int j=0;j<p.rows;j++)for(int col=0;col<p.cols();col++){
        if(!p.fitted(j,col))continue;
        const V at{-p.at(j),p.lateral(col),p.floor()+.47};
        m.box(Console,at+V{0,0,-.309},{.271,.288,.237});
        m.box(Alloy,at+V{0,0,-.435},{.361,.314,.068});
        if(seats)seats->push_back({at,p.car==7?-pi:0.});
        if(!separate)m.mount(fixed,{at,{sign,0,0},{0,sign,0}});
    }
}
}
