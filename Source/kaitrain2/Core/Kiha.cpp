#include "Kiha.h"
#include "CoachPanes.h"

namespace rail::kiha {
namespace {
// A single leaf runs in a pocket between the outer sheet and the
// cream lining. Its window, handle and rub strips move together.
void leaf(Model& m,int k,double d,int direction){
    panes::Field pane;
    pane.light(d,2.476,.692,.868,.124);
    pane.build(m,k,Paint,Shell,[](double){return 1.59;},d-.48,d+.48,1.069,3.125,{},.056,0.,.022);
    auto p=[&](double x,double y,double z){return V{x*direction-d,y*k,z};};
    m.box(Seal,p(.467,1.565,2.101),{.026,.064,2.052});
    m.box(Paint,p(0,1.594,1.973),{.939,.012,.043});
    m.box(Iron,p(.369,1.598,1.837),{.112,.017,.074});
    m.box(Silver,p(.358,1.611,1.831),{.082,.012,.037});
    m.box(Alloy,p(.402,1.511,2.392),{.018,.033,.457});
    for(double z:{2.176,2.611})m.box(Iron,p(.402,1.518,z),{.04,.037,.027});
    m.box(Alloy,p(0,1.522,1.391),{.945,.019,.321});
    m.box(Silver,p(0,1.594,1.134),{.945,.023,.069});
}

void entry(Model& m,int k,double d,int direction){
    m.box(Paint,{-d,1.569*k,3.194},{.969,.162,.112});
    m.box(Paint,{-d,1.568*k,1.035},{.969,.159,.049});
    m.box(Seal,{-d,1.58*k,3.131},{.971,.128,.021});
    m.box(Paint,{-d,1.667*k,3.21},{1.207,.074,.037});
    for(int j:{-1,1}){
        m.box(Paint,{-d+.506*j,1.655*k,2.083},{.044,.011,2.121});
        m.box(Seal,{-d+.483*j,1.569*k,2.091},{.017,.139,2.083});
        m.box(Alloy,{-d+.487*j,1.49*k,2.091},{.021,.047,2.081});
    }
    V rain={-d-.608*direction,k*1.663,1.208};
    m.tube(Paint,rain,rain+V{0,0,2.091},.026,8);
    for(double z:{.131,.602,1.442,1.897})
        m.box(Paint,rain+V{0,0,z},{.074,.067,.034});
    m.box(Carmine,rain+V{0,k*.047,1.92},{.067,.038,.049});
    m.box(Iron,{-d,1.415*k,1.096},{.968,.434,.071});
    m.box(Silver,{-d,1.268*k,1.138},{.951,.479,.026});
    m.box(Yellow,{-d,1.477*k,1.156},{.935,.052,.011});
    m.box(Shell,{-d,1.083*k,1.175},{.965,.088,.116});
    m.box(Yellow,{-d,1.039*k,1.243},{.979,.077,.006});
    for(double y:{1.12,1.212,1.304,1.396})
        m.box(Iron,{-d,y*k,1.152},{.876,.01,.004});
    m.box(Iron,{-d,1.146*k,3.155},{1.052,.306,.143});
    m.box(Shell,{-d,1.139*k,3.172},{1.08,.347,.121});
    m.box(Display,{-d,1.154*k,3.081},{.525,.173,.008});
    m.tube(Paint,{-d-.56*direction,1.407*k,1.684},{-d-.56*direction,1.407*k,2.604},.024,9);
}

void sash(Model& m,panes::Field& glass,int k,double d,double w){
    // Two independently sliding aluminium sashes with the meeting
    // rail just above the seated sight line. Square mitres outside.
    constexpr double z=2.532,h=.866;
    glass.cut({{d-w*.5,z-h*.5},{d+w*.5,z-h*.5},{d+w*.5,z+h*.5},{d-w*.5,z+h*.5}},.016,1,Glazing,.016,Alloy);
    for(int end:{-1,1}){
        m.box(Silver,{-d+end*w*.5,1.651*k,z},{.032,.026,h+.051});
        m.box(Silver,{-d,1.651*k,z+end*h*.5},{w+.028,.031,.038});
        m.box(Alloy,{-d+end*(w-.063)*.5,1.633*k,z},{.021,.025,h-.041});
        m.box(Alloy,{-d+end*w*.5,1.501*k,z},{.036,.026,h+.041});
        m.box(Iron,{-d+end*w*.32,1.49*k,z+.018},{.049,.044,.041});
    }
    m.box(Silver,{-d,1.587*k,z+.018},{w,.186,.037});
    m.box(Iron,{-d,1.585*k,z-.006},{w,.158,.011});
    m.box(Silver,{-d,1.482*k,z-h*.5},{w+.011,.073,.037});
    m.box(Shell,{-d,1.454*k,z+h*.5},{w+.074,.079,.062});
    m.tube(Alloy,{-d-w*.5,1.441*k,z+h*.5},{-d+w*.5,1.441*k,z+h*.5},.016,7);
}

void side(Model& m,int k,double a,double b){
    panes::Field glass;
    sash(m,glass,k,4.514,.732);
    for(int i=0;i<6;i++)sash(m,glass,k,row+pitch*(i+.5),1.082);
    sash(m,glass,k,row+pitch*6.25,.47);
    sash(m,glass,k,15.267,1.082);
    if(k>0)sash(m,glass,k,16.641,.818);
    else glass.light(16.846,2.868,.662,.327,.119,Linen);
    glass.build(m,k,Paint,Shell,[](double){return 1.65;},a,b,lip,shoulder,{},.149,0.,.031);
    m.box(Alloy,{-(a+b)*.5,1.49*k,1.288},{b-a,.042,.092});
    if(k<0){
        for(int j=-4;j<=4;j++){
            V p={-7.233,1.656*k,1.678+.032*j};
            m.box(Iron,p,{.732,.012,.011});
            m.box(Paint,p+V{0,-.011,.011},{.736,.027,.014});
        }
        m.box(Paint,{-7.233,1.676*k,1.679},{.044,.014,.296});
    }else{
        for(double x:{-5.305,-12.917}){
            m.box(Iron,{x,1.653*k,1.529},{.334,.011,.213});
            m.box(Paint,{x,1.664*k,1.529},{.317,.016,.195});
            m.box(Alloy,{x,1.68*k,1.598},{.076,.023,.014});
        }
    }
    for(double d:{3.688,17.532}){
        m.box(Iron,{-d,1.655*k,2.105},{.152,.016,.215});
        m.box(Silver,{-d,1.671*k,2.105},{.123,.021,.185});
        m.box(Carmine,{-d,1.693*k,2.134},{.065,.028,.084});
        m.box(Linen,{-d,1.666*k,1.921},{.221,.029,.066});
    }
}

// Roof fans vent through shallow slatted cowls. A separate stainless
// water tank sits over the lavatory, away from the exhaust riser.
void fittings(Model& m){
    for(int i=0;i<6;i++){
        V p={-5.017-i*2.002,0,3.699};
        m.box(Iron,p,{.585,.594,.131});
        m.box(Roof,p+V{0,0,.114},{.617,.622,.078});
        m.box(Alloy,p+V{0,0,.153},{.637,.641,.021});
        for(int k:{-1,1}){
            for(int j=0;j<5;j++)
                m.box(Zinc,p+V{0,.303*k,-.022+j*.022},{.523,.028,.009});
            for(int j:{-1,1})
                m.box(Alloy,p+V{.261*j,.303*k,.025},{.052,.059,.138});
        }
    }
    m.box(Seal,{-16.917,0,3.661},{2.174,1.364,.098});
    m.box(Roof,{-16.917,0,3.742},{2.024,1.284,.147});
    m.box(Zinc,{-16.917,0,3.829},{1.917,1.046,.189});
    for(int k:{-1,1}){
        V p={-16.917,.522*k,3.775};
        m.tube(Zinc,p-V{.954,0,0},p+V{.954,0,0},.147,16);
        for(int j:{-1,1})m.box(Iron,{-16.917+.541*j,.68*k,3.721},{.068,.033,.164});
    }
    for(double x:{-17.47,-16.38})m.box(Alloy,{x,0,3.927},{.054,1.051,.016});
    for(double x:{-18.546,-2.759}){
        m.box(Zinc,{x,0,3.685},{.363,.283,.101});
        m.tube(Iron,{x,0,3.704},{x,0,3.882},.066,14);
        m.tube(Zinc,{x,0,3.866},{x,0,4.054},.03,10);
    }
    m.tube(Roof,{-12.808,.878,3.591},{-12.808,.878,3.907},.106,18);
    m.tube(Iron,{-12.808,.878,3.901},{-12.808,.878,3.966},.091,16);
    m.tube(Seal,{-12.808,.878,3.963},{-12.808,.878,3.967},.074,16);
    m.tube(Alloy,{-12.808,.878,3.756},{-12.808,.878,3.791},.112,16);
}
}

void body(Model& m,const Spec& s,bool rear,Doors* doors,Seating* seats){
    const double a=s.nose(),b=s.length()-face-a;
    const double fore=-s.door(),aft=s.length()-face-fore;
    // Leave a shallow step on each side of all four entrances.
    for(int k:{-1,1}){
        for(bool atRear:{false,true}){
            const double d=atRear?aft:fore;
            const int sign=atRear?-1:1;
            const int track=atRear!=rear;
            Model& part=doors && k==(rear?-1:1)?(*doors)[track]:m;
            leaf(part,k,d,sign);
            entry(m,k,d,sign);
            const double gap=fore-doorHalf-a;
            m.box(Paint,{-d+sign*(doorHalf+gap*.5),1.575*k,(lip+shoulder)*.5},{gap,.15,shoulder-lip});
            m.box(Shell,{-d+sign*(doorHalf+gap*.5),1.49*k,(floor+shoulder)*.5},{gap,.024,shoulder-floor});
        }
        side(m,k,fore+doorHalf,aft-doorHalf);
        m.box(Paint,{-(b+a)*.5,1.657*k,3.248},{b-a,.045,.038});
        m.box(Iron,{-(b+a)*.5,1.667*k,3.278},{b-a,.028,.021});
    }
    // Crown meets the end sheet on the same tessellation, including
    // the tangent to the vertical rounded corner on each cheek.
    auto at=[&](double x,int i){
        double y=i==7?-1.403:i==33?1.403:1.65*std::sin(pi*(i/40.-.5));
        return V{-x,y,crown(y)};
    };
    auto normal=[](V p){return V{0,1.6*std::pow(p.y/1.65,7)/1.65,(p.z-shoulder)/.4}.unit();};
    for(int i=0;i<40;i++){
        auto p=at(a,i),q=at(a,i+1),r=at(b,i+1),t=at(b,i);
        auto u=normal(p),v=normal(q);
        m.smooth(i<7 || i>=33?Paint:Roof,p,q,r,t,u,v,v,u);
    }
    m.box(Shadow,{-(b+a)*.5,0,1.093},{b-a,2.131,.195});
    m.box(Carpet,{-(b+a)*.5,0,floor-.049},{b-a,2.078,.098});
    m.box(Seal,{-(b+a)*.5,0,1.081},{aft-fore-2*doorHalf,3.163,.15});
    m.box(Carpet,{-(b+a)*.5,0,floor-.046},{aft-fore-2*doorHalf,3.092,.092});
    fittings(m);
    diesel(m,s);
    cabin(m,s,rear,seats);
}
}
