#include "Osaka400.h"

namespace rail::osaka400 {
void partition(Model& m,const Spec& s,int car){
    const bool cab=car==0 || car==5;
    for(int end:{-1,1}){
        const bool front=cab && end<0;
        const double x=end>0?.086-s.length(car):-(front?s.nose()+.071:.086);
        auto p=[&](double depth,double y,double z){return V{x+depth*end,y,z};};
        if(front){
            m.box(Shell,p(0,0,1.597),{.081,2.981,.708});
            m.box(Console,p(0,0,3.379),{.081,2.981,.247});
            for(double y:{-1.451,-.492,.492,1.451})
                m.box(Shell,p(0,y,2.585),{.08,.096,1.385});
            for(int j=-1;j<=1;j++){
                double y=.967*j;
                m.box(Glazing,p(0,y,2.583),{.021,.861,1.312});
                for(double z:{1.93,3.236})
                    m.box(Iron,p(.052,y,z),{.031,.904,.037});
                for(double n:{-.435,.435})
                    m.box(Iron,p(.047,n+y,2.586),{.018,.021,1.323});
                if(j)for(double z:{2.023,2.175})
                    m.tube(Silver,p(.071,y-.419,z),p(.071,y+.419,z),.014,9);
            }
            m.box(Alloy,p(.046,-.442,1.611),{.033,.023,.736});
            m.box(Alloy,p(.046,.442,1.611),{.033,.023,.736});
            m.box(Silver,p(.073,-.411,2.088),{.059,.039,.309});
            m.box(Seal,p(.054,-.634,3.342),{.021,.413,.103});
            continue;
        }
        m.box(Console,p(0,0,3.374),{.106,2.946,.224});
        // Glass inter-car door with a tall bar handle and tiny edge strips.
        m.box(Glazing,p(0,0,2.247),{.022,.894,1.934});
        for(double z:{1.273,3.221})m.box(Alloy,p(0,0,z),{.114,.967,.062});
        m.tube(Silver,p(.073,.351,1.978),p(.073,.351,2.557),.018,9);
        for(double z:{1.978,2.557})m.box(Alloy,p(.046,.351,z),{.074,.038,.037});
        for(int k:{-1,1}){
            m.box(Silver,p(0,k*.465,2.254),{.112,.045,2.012});
            m.box(Shell,p(0,k*.986,1.656),{.099,.987,.827});
            m.box(Shell,p(0,k*.986,3.11),{.099,.987,.32});
            for(double y:{.556,1.422})m.box(Shell,p(0,k*y,2.527),{.103,.132,.904});
            m.box(Glazing,p(0,k*.987,2.512),{.018,.773,.918});
            for(double z:{2.05,2.946})m.box(Alloy,p(.041,k*.987,z),{.033,.783,.032});
            m.box(Alloy,p(.051,k*.987,1.854),{.033,.863,.034});
            for(int j=0;j<2;j++){
                V c=p(.061,k*.655,1.779-j*.342);
                m.box(Iron,c,{.013,.041,.051});
                m.box(Alloy,c+V{.01*end,0.,0.},{.016,.019,.044});
            }
        }
    }
}

void truck(Model& m,double x,int k,bool motor){
    // WS400-style outside monolinks and a collector shoe beneath a
    // separate bracket. The steel wheelsets are the rotating parts.
    auto p=[&](double u,double v,double w){return V{x+u,k*v,w};};
    m.box(Iron,p(0,1.044,.564),{1.684,.245,.178});
    m.box(Alloy,p(0,1.044,.619),{1.579,.268,.042});
    m.tube(Iron,p(0,1.059,.591),p(0,1.059,.685),.301,20);
    for(int i=0;i<3;i++)
        m.tube(Rubber,p(0,1.059,.683+i*.086),p(0,1.059,.755+i*.086),i==1?.343:.322,20);
    m.tube(Alloy,p(0,1.059,.919),p(0,1.059,.956),.358,18);
    if(motor){
        m.tube(Iron,p(.266,.207,.51),p(.266,.814,.51),.209,14);
        m.tube(Alloy,p(.266,.666,.51),p(.266,.731,.51),.222,14);
    }
    for(int n:{-1,1}){
        double u=1.05*n;
        m.beam(Iron,p(n*.526,1.046,.584),p(n*1.228,1.046,.78),.213,.168);
        m.beam(Alloy,p(n*.692,1.046,.723),p(n*1.236,1.046,.81),.263,.039);
        for(int i=0;i<3;i++)m.tube(Iron,p(u,1.04,.557+i*.059),p(u,1.04,.609+i*.059),.171,14);
        m.tube(Iron,p(u,.881,.43),p(u,1.159,.43),.198,20);
        m.tube(Alloy,p(u,1.158,.43),p(u,1.191,.43),.152,18);
        m.tube(Iron,p(u,1.189,.43),p(u,1.225,.43),.098,15);
        for(int j=0;j<6;j++){
            const double a=pi*(j+.5)/3;
            double t=u+.12*std::cos(a),z=.43+.12*std::sin(a);
            m.tube(Silver,p(t,1.184,z),p(t,1.209,z),.015,6);
        }
        m.beam(Alloy,p(.538*n,1.083,.479),p(u,1.036,.346),.158,.094);
        m.tube(Iron,p(.527*n,1.063,.467),p(.527*n,1.211,.467),.075,12);
        m.tube(Alloy,p(.527*n,1.198,.467),p(.527*n,1.233,.467),.045,9);
    }
    m.box(Iron,p(0.,1.258,.476),{.975,.147,.129});
    for(double u:{-.306,.306}){
        m.tube(Console,p(u,1.186,.614),p(u,1.186,.376),.065,12);
        m.beam(Body,p(u,1.229,.489),p(u*.46,1.45,.254),.056,.043);
    }
    m.tube(Copper,p(-.486,1.231,.474),p(-.571,1.062,.623),.019,8);
    m.box(Copper,p(.0,1.462,.241),{.624,.118,.032});
    m.box(Alloy,p(.0,1.462,.215),{.673,.157,.024});
    for(int n:{-1,1})
        m.beam(Alloy,p(n*.335,1.462,.215),p(n*.421,1.462,.266),.153,.021);
}
}
