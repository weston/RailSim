#include "NumberPlate.h"

namespace rail {
namespace {
constexpr double base=1.756;
constexpr Surface wool[]={LilacWeave,IndigoWeave,IvoryWeave,SandWeave};

// Close to the body wall the rack sweeps down, leaving a light cove
// above the continuous rail. Each window has its own blind head box.
void ceiling(Model& m,int side,double start,double end,const RowPlan& plan){
    const double x=(start+end)*.5,span=start-end;
    m.box(Plaster,{x,side*1.264,3.187},{span,.638,.071});
    m.box(Linen,{x,side*.95,3.222},{span,.066,.132});
    m.box(Alloy,{x,side*.908,3.193},{span,.018,.057});
    m.box(Silver,{x,side*1.247,3.229},{span,.468,.007});
    m.box(Seal,{x,side*.788,3.351},{span,.165,.044});
    m.box(Light,{x,side*.788,3.321},{span,.132,.018});
    m.box(Plaster,{x,side*.64,3.351},{span,.053,.101});
    m.box(Alloy,{x,side*1.528,2.296},{span,.073,.041});
    m.box(Seal,{x,side*1.515,1.385},{span,.051,.214});
    for(int i=0;i<plan.rows;i++){
        const double pos=-plan.start-(i+.5)*plan.pitch;
        m.box(Linen,{pos,side*1.518,3.026},{.731,.071,.195});
        m.box(Silver,{pos,side*1.477,2.936},{.728,.022,.015});
        m.box(Linen,{pos,side*1.34,3.14},{.284,.196,.024});
        for(int j=-1;j<=1;++j)m.box(Iron,{pos,side*(1.347+j*.036),3.127},{.165,.012,.011});
        if(i){
            const auto at=V{pos+.5*plan.pitch,side*1.5,2.96};
            m.tube(Alloy,at,at+V{0,-.054*side,.029},.016,6);
        }
    }
}

void partition(Model& m,double x,int side,bool original){
    for(double k:{-1.,1.}){
        m.box(Linen,{x,k*1.023,2.229},{.062,1.122,1.926});
        m.box(Iron,{x,k*.467,2.22},{.074,.039,1.911});
        m.box(Seal,{x,k*1.012,1.355},{.068,1.069,.167});
        m.box(Alloy,{x-side*.034,k*.713,2.596},{.019,.28,.409});
        m.box(Plaster,{x-side*.047,k*.713,2.597},{.011,.267,.388});
        m.box(Stripe,{x-side*.056,k*.713,2.731},{.009,.249,.072});
        for(int j=0;j<6;j++)m.box(Iron,{x-side*.058,k*.713,2.62-.024*j},{.011,.191,.008});
    }
    m.box(Plaster,{x,0,3.276},{.058,3.154,.23});
    m.box(Console,{x-side*.033,0,3.267},{.027,1.326,.141});
    numberPlate(m,{x-side*.05,0,3.268},{-double(side),0,0},{0,-double(side),0},
                original?"W9":"V9",.081,Yellow,Console,false);
}

// The W set had footrests with a padded face and a tread for shoes.
// They mount to the back of the seat ahead, clear of the rotating table.
void footrest(Model& m){
    constexpr V front{-.472,0,-.373},rear{-.261,0,-.31};
    m.beam(Alloy,front,rear,.410,.033);
    V lift{-.006,0,.017};
    m.beam(SandWeave,front+lift,rear+lift,.379,.014);
    m.beam(Iron,front+V{.068,0,.049},rear+V{-.071,0,.009},.377,.008);
    for(double k:{-1.,1.}){
        V support{-.167,k*.214,-.188};
        m.beam(Silver,support,front+V{0,k*.214,0},.019,.034);
        m.tube(Iron,support,support+V{0,-k*.105,0},.023,10);
    }
}
}

// Seat coordinates use the cushion as the origin. The low-profile
// trays fit even when the pitch decreases near either driver's cab.
Model chair500(int style){
    Model m;
    const auto fabric=wool[style];
    const bool green=style==3,first=style>=2;
    const double w=first?.269:style?.248:.229;
    const auto arm=green?CherryWood:first?Iron:style?Plaster:Console;
    auto panel=[](double z,double d){return V{-.16-.145*z+d,0,z};};
    m.box(Console,{0,0,-.168},{.38,w*1.83,.089});
    upholster(m,fabric,{.053,0,-.059},{.225,w,.065},{.072,.048,.052},false);
    m.beam(fabric,panel(-.098,0),panel(.737,0),2*w,.073);
    upholster(m,fabric,panel(.108,.071),{.077,w,.159},{.057,.056,.055},false);
    upholster(m,fabric,panel(.402,.073),{.079,w,.177},{.061,.059,.049},false);
    upholster(m,fabric,panel(.661,.07),{.092,w,.162},{.067,.055,.079},false);
    if(style==2)for(double k:{-1.,1.})
        upholster(m,fabric,panel(.645,.124)+V{0,.233*k,0},{.085,.038,.143},{.069,.016,.052},false);
    if(green){
        upholster(m,fabric,{-.053,0,.641},{.073,.206,.124},{.054,.039,.033});
        footrest(m);
    }

    // White cloth folds over the seat crown.
    constexpr V drape[]={{-.042,0,.539},{-.062,0,.614},{-.083,0,.705},{-.089,0,.751},
                         {-.109,0,.804},{-.151,0,.828},{-.225,0,.829},{-.262,0,.804},
                         {-.279,0,.748},{-.287,0,.711}};
    const auto fold=[&](size_t i,int n){
        constexpr V pillow[]={{.023,0,.488},{.029,0,.565},{.029,0,.686},{.024,0,.742},
                              {-.018,0,.775},{-.095,0,.788},{-.151,0,.828},{-.224,0,.829},
                              {-.261,0,.804},{-.279,0,.748}};
        V at=green?pillow[i]:drape[i];
        double d=(n-6.)/6.;
        at.y=(first?.17:.15)*d;
        double hang=std::max(0.,(.79-at.z)*4.);
        at.x+=hang*(.0023*std::cos(12.*d)+.006*std::cos(3.*d));
        at.z+=hang*(.01*d*d+.004*std::sin(7.*d));
        return at;
    };
    for(size_t i=1;i<std::size(drape);i++)for(int j=0;j<12;j++)
        m.quad(Shell,fold(i-1,j),fold(i-1,j+1),fold(i,j+1),fold(i,j));
    if(green){
        const V peg=panel(.602,-.042);
        m.tube(Iron,peg,peg+V{-.029,0,0},.014,8);
        m.tube(Silver,peg+V{-.029,0,0},peg+V{-.037,0,.012},.019,8);
    }else{
        m.beam(Iron,panel(.238,-.058),panel(.558,-.058),.399,.03);
        m.beam(Plaster,panel(.247,-.078),panel(.545,-.078),.379,.019);
        m.box(Silver,panel(.559,-.075),{.029,.067,.058});
        m.tube(Seal,panel(.57,-.085),panel(.57,-.11),.019,8);
        m.box(Linen,panel(.563,-.114),{.013,.024,.073});
    }
    m.box(Console,panel(.138,-.072),{.066,.392,.137});
    m.box(Iron,panel(.184,-.099),{.031,.388,.039});
    for(int k:{-1,1}){
        const double y=k*(w+.002);
        m.beam(Alloy,{-.124,y,-.158},{.128,y,.139},.04,.037);
        if(style){
            m.box(fabric,{.041,y,.029},{.355,.048,.241});
            m.box(first?Plaster:Linen,{.046,y,.139},{.382,.055,.051});
            m.box(Iron,{.205,y,.093},{.051,.062,.126});
        }
        upholster(m,arm,{.05,y,.174},{.208,.024,.031},{.025,.009,.018},false);
        m.box(Silver,{.238,y,.174},{.017,.048,.031});
        if(green){
            m.box(Seal,{.146,y,.206},{.167,.022,.005});
            m.box(Iron,{.029,y-.026*k,.092},{.162,.008,.058});
            for(int i=0;i<4;i++)m.box(i==2?Yellow:Linen,{-.021+.029*i,y-.032*k,.093},{.018,.005,.018});
            m.tube(Silver,{.238,y,.094},{.249,y,.094},.018,10);
        }
    }
    return m;
}

void saloon500(Model& m,const Spec& s,const RowPlan& p,int car,Seating* seats,bool draw){
    const int style=style500(s,car);
    const double front=-p.start+.054,back=-p.back()-.054;
    const bool reverse=car==s.cars-1;
    const double direction=reverse?-1.:1.;
    for(int k:{-1,1})ceiling(m,k,front,back,p);
    if(!juniorCar(s,car))partition(m,front,1,s.nozomi500());
    partition(m,back,-1,s.nozomi500());
    if(p.green){
        for(double k:{-1.,1.}){
            m.box(CherryWood,{(front+back)*.5,1.562*k,2.035},{front-back,.051,.367});
            m.box(Oak,{(front+back)*.5,1.549*k,2.229},{front-back,.048,.035});
            for(int r=0;r<p.rows;++r){
                const double x=-p.start-p.pitch*(r+.572);
                m.box(Iron,{x,1.136*k,3.143},{.122,.276,.034});
                for(double side:{-1.,1.}){
                    const V at{x,1.136*k+.063*side,3.13};
                    m.tube(Alloy,at,at-V{0,0,.026},.046,10);
                    m.tube(Light,at-V{0,0,.026},at-V{0,0,.028},.032,10);
                }
            }
        }
    }
    const Model chair=draw?chair500(style):Model{};
    constexpr double regular[]={-1.291,-.773,-.255,.751,1.269};
    constexpr double reserved[]={-1.226,-.638,.638,1.226};
    constexpr double wide[]={-1.223,-.61,.61,1.223};
    const double* centres=style>=2?wide:style==1?reserved:regular;
    for(int r=0;r<p.rows;++r){
        const double x=-p.start-p.pitch*(r+.5);
        const int mask=places500(s,car,r);
        for(int j=0;j<(style?4:5);++j){
            if(!(mask&(1<<j)))continue;
            const V at{x,centres[j]*direction,base};
            if(seats)seats->push_back({at,reverse?-pi:0.});
            if(draw)m.mount(chair,{at,{direction,0,0},{0,direction,0},{0,0,1}});
            m.box(Iron,{x,at.y,1.396},{.266,.224,.232});
            m.box(Alloy,{x,at.y,1.542},{.342,.366,.084});
        }
    }
}
}
