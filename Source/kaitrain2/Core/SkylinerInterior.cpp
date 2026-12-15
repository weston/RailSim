#include "Skyliner.h"
#include "NumberPlate.h"

namespace rail::ae {
Model chair(){
    // The exposed casting doubles as a grab loop beside the headrest.
    // Leave the opening clear all the way through the seat back.
    Model base,back;
    upholster(base,IndigoWeave,{.033,0,-.039},{.244,.235,.073},{.073,.044,.035});
    base.box(Seal,{0,0,-.133},{.428,.436,.071});
    upholster(back,IndigoWeave,{-.018,0,.347},{.071,.227,.416},{.067,.061,.092});
    upholster(back,IndigoWeave,{.034,0,.149},{.045,.208,.178},{.036,.044,.07},false);
    upholster(back,RiverWeave,{.046,0,.646},{.028,.159,.126},{.019,.009,.027},false);
    upholster(back,RiverWeave,{-.014,0,.752},{.068,.155,.019},{.023,.009,.014},false);
    for(int k:{-1,1}){
        double y=k*.251;
        auto hinge=V{-.18,y,-.076};
        base.beam(Alloy,hinge,{.208,y,-.076},.031,.041);
        base.beam(Alloy,hinge,{-.206,y,.202},.049,.043);
        // Exposed arch of the arm rest and its slim rubber pad.
        for(int i=0;i<5;i++){
            auto arch=[&](int j){return V{-.191+.061*j,y,.186+.016*std::sin(j*pi/5)};};
            base.beam(Silver,arch(i),arch(i+1),.061,.037);
            base.beam(Seal,arch(i)+V{0,0,.017},arch(i+1)+V{0,0,.017},.063,.021);
        }
        base.tube(Seal,{-.19,y-k*.016,.162},{-.19,y+k*.027,.162},.042,10);
        base.tube(Silver,{-.19,y+k*.024,.162},{-.19,y+k*.029,.162},.018,8);
        back.beam(Alloy,{-.022,y*.938,.091},{-.046,y*.938,.517},.025,.063);
        auto grip=[&](int j){
            const double t=pi*j/10.;
            return V{-.06-.114*std::sin(t),.221*k,.61-.122*std::cos(t)};
        };
        for(int i=0;i<10;i++)back.tube(Silver,grip(i),grip(i+1),.014,7);
    }
    back.box(CabMist,{-.096,0,.328},{.044,.433,.344});
    back.box(Plaster,{-.121,0,.334},{.014,.392,.265});
    back.box(Seal,{-.14,0,.449},{.039,.058,.032});
    back.box(Console,{-.098,0,.047},{.033,.329,.147});
    for(int i=0;i<4;i++)back.box(CabSlate,{-.117,0,i*.029+.025},{.016,.317,.01});
    const double a=.151;
    base.mount(back,{{-.16,0,.013},{std::cos(a),0,std::sin(a)},{0,1,0},{-std::sin(a),0,std::cos(a)}});
    return base;
}

namespace {
void saloonEnd(Model& m,double x,Plan p){
    for(int k:{-1,1}){
        m.box(Plaster,{x,k*1.069,2.265},{.067,.978,2.328});
        m.box(Alloy,{x,k*.569,2.197},{.077,.023,2.193});
        m.box(CabMist,{x-.007,k*.284,2.157},{.032,.553,2.106});
        m.box(Alloy,{x,k*.007,2.141},{.039,.009,2.055});
        m.box(Plaster,{x,k*.638,3.263},{.078,1.278,.316});
        // A 26-inch screen over the crossing.
        m.box(Iron,{x+k*.046,0,3.284},{.024,.682,.309});
        m.box(Stripe,{x+k*.06,0,3.284},{.008,.632,.277});
        numberPlate(m,{x+k*.063,0,3.284},{double(k),0,0},{0,double(k),0},"SKYLINER",.056,Body,Stripe,false);
        numberPlate(m,{x+k*.045,.591*k,3.255},{double(k),0,0},{0,double(k),0},std::to_string(1+p.car),.112,Paint,Body,false);
        m.box(CabBlue,{x+.056*k,-.687*k,3.244},{.024,.157,.093});
    }
}
void luggage(Model& m,double x,int k){
    for(int sign:{-1,1}){
        const V p{x+.748*sign,1.077*k,2.153};
        m.box(CabMist,p,{.052,.905,2.117});
        m.tube(Silver,p+V{0,-.459*k,-1.041},p+V{0,-.459*k,.924},.037,9);
    }
    m.box(Plaster,{x,1.116*k,2.073},{1.514,.827,.072});
    m.box(Alloy,{x,1.117*k,1.114},{1.524,.827,.028});
    m.box(Seal,{x,.698*k,2.066},{1.501,.022,.047});
    m.tube(Silver,{x-.749,.674*k,1.586},{x+.749,.674*k,1.586},.021,9);
    for(int j=0;j<8;j++)m.box(Alloy,{x-.576+.177*j,k*1.504,1.575},{.021,.027,.936});
    if(k==1){
        upholster(m,CabBlue,{x+.272,k*1.134,1.491},{.241,.314,.347},{.049,.062,.073},false);
        m.box(Console,{x+.272,k*.82,1.541},{.419,.024,.042});
    }
}

void serviceCorner(Model& m){
    // A drink dispenser faces the three portholes. The preview mounts
    // the cans at these same shelf heights in the service corner.
    const double x=-service;
    m.box(Plaster,{x,-1.204,2.238},{1.253,.595,2.276});
    m.box(Paint,{x,-.889,2.211},{1.172,.046,1.986});
    m.box(Seal,{x,-.847,2.472},{1.079,.051,.899});
    m.box(Linen,{x,-.816,2.474},{.994,.018,.852});
    for(int i=0;i<3;i++){
        const double z=2.085+i*.278;
        m.box(Alloy,{x,-.743,z},{.986,.144,.021});
        m.box(StripLamp,{x,-.69,z-.014},{.936,.028,.016});
    }
    m.box(Iron,{x,-.79,1.657},{.912,.192,.345});
    m.box(Rubber,{x,-.675,1.664},{.824,.066,.269});
    m.box(Alloy,{x,-.571,1.533},{.824,.193,.024});
    m.box(Silver,{x,-.481,1.556},{.841,.026,.044});
    m.box(Zinc,{x,-.649,1.792},{.813,.052,.012});
    for(int j=0;j<19;j++)
        m.box(Iron,{x-.351+j*.039,-.586,1.546},{.009,.119,.005});
    for(int k:{-1,1}){
        m.box(Zinc,{x+.411*k,-.586,1.609},{.031,.211,.201});
        m.box(Alloy,{x+.523*k,-.842,2.451},{.028,.091,.973});
    }
    for(int j=0;j<15;j++)
        m.box(Seal,{x+.396-j*.056,-.851,1.36},{.029,.053,.054});
    m.box(Plaster,{x,-.839,3.082},{1.029,.131,.165});
    numberPlate(m,{x,-.766,3.082},{0,1,0},{-1,0,0},"SKYLINER",.086,Paint,Body,false);
    m.box(Alloy,{x,.968,1.888},{1.333,.664,.05});
    m.box(Plaster,{x,1.068,1.922},{1.314,.829,.044});
    for(int k:{-1,1})m.beam(Silver,{x+k*.49,1.36,1.416},{x+k*.49,.79,1.874},.036,.048);
}
}
void interior(Model& m,Plan p,Seating* seats,bool separate){
    const double start=p.cab()?seam:0.,end=p.cab()?19.25:18.5;
    const double d=p.stop()-p.start(),x=-p.start()-.5*d;
    m.box(Carpet,{-(start+end)*.5,0,floor-.063},{end-start,3.19,.126});
    m.box(SandWeave,{x,0,floor+.002},{d,3.076,.004});
    saloonEnd(m,.051-p.start(),p);
    saloonEnd(m,-.05-p.stop(),p);
    for(int k:{-1,1}){
        m.box(Linen,{x,1.519*k,1.424},{d,.037,.643});
        m.box(Plaster,{x,k*.966,3.222},{d,1.08,.183});
        m.box(Alloy,{x,1.157*k,2.931},{d,.768,.071});
        m.box(Plaster,{x,1.157*k,2.892},{d,.786,.032});
        m.box(Linen,{x,.794*k,2.943},{d,.113,.188});
        m.box(StripLamp,{x,.484*k,3.243},{d,.113,.042});
        m.box(CabMist,{x,1.391*k,3.043},{d,.062,.161});
        luggage(m,-p.rack(),k);
        for(int j=0;j<p.rows;j++){
            m.box(Zinc,{-p.at(j),k*.798,2.847},{.099,.094,.019});
            m.box(StripLamp,{-p.at(j),k*.798,2.836},{.075,.031,.011});
        }
    }
    // A shallow curved light diffuser runs the full saloon length.
    for(int i=0;i<20;i++){
        auto q=[&](int j,double dx){
            double y=(j-10.)*.058;
            return V{x+dx,y,3.419-.514*y*y};
        };
        m.quad(i<3 || i>=17?StripLamp:Linen,q(i,d*.5),q(i,-d*.5),q(i+1,-d*.5),q(i+1,d*.5));
    }
    if(p.car==3)serviceCorner(m);
    if(p.car==4){
        for(int k:{-1,1}){
            m.box(Linen,{-1.834,k*1.056,2.181},{3.387,.897,2.162});
            m.box(Alloy,{-3.307,k*.555,2.018},{.041,.032,.874});
        }
        m.box(CabMist,{-p.first,-1.466,1.48},{1.025,.108,.635});
        m.tube(Alloy,{-p.first-.294,-1.35,1.592},{-p.first+.359,-1.35,1.592},.022,9);
    }
    const Model fixed=separate?Model{}:chair();
    const double sign=p.rear()?-1.:1.;
    for(int i=0;i<p.rows;i++)for(int j=0;j<4;j++){
        if(!p.seat(i,j))continue;
        const V pos{-p.at(i),p.side(j),floor+.449};
        m.box(Stripe,pos+V{0,0,-.3},{.316,.447,.291});
        for(int k:{-1,1}){
            m.box(Console,pos+V{k*.161,0,-.267},{.018,.107,.067});
            for(double a:{-.021,.021})m.box(Seal,pos+V{k*.174,a,-.267},{.009,.009,.031});
        }
        if(seats)seats->push_back({pos,p.rear()?-pi:0.});
        if(!separate)m.mount(fixed,{pos,{sign,0,0},{0,sign,0}});
    }
}
}
