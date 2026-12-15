#include "Ginza.h"
#include "CoachPanes.h"

namespace rail::ginza {
namespace {
void leaf(Model& m,const Spec& s,int k,double gate,int side){
    double d=gate-side*.325;
    auto at=[&](double y,double z){return V{-d,k*y,z};};
    const bool old=s.ginzaRetro();
    panes::Field f;
    f.light(d,2.494,.426,1.036,.151);
    f.build(m,k,Paint,old?CamphorWood:Silver,[](double){return 1.589;},d-.324,d+.324,
            floor+.018,3.195,{},.064,0.,.026);
    if(!old)m.box(Stripe,at(1.591,1.919),{.647,.012,.034});
    m.box(Silver,at(1.516,1.276),{.642,.024,.026});
    m.box(Rubber,{-gate+.011*side,1.553*k,2.221},{.019,.079,1.939});
    V lock=at(1.597,1.591)+V{-.218*side,0.,0.};
    m.box(old?Bronze:Alloy,lock,{.067,.013,.126});
    m.box(Seal,lock+V{0,k*.01,0},{.034,.012,.093});
    m.box(Paint,lock+V{0,k*.013,0},{.017,.014,.072});
    for(double y:{1.526,1.575}){
        V label=at(y,2.881);
        m.box(Linen,label,{.133,.011,.141});
        m.box(Carmine,label+V{0,(y<1.54?-.005:.005)*k,.017},{.069,.009,.081});
        m.box(Linen,label+V{0.,(y<1.54?-.009:.009)*k,.017},{.033,.008,.034});
    }
    if(old)for(double z:{1.376,1.837})m.box(PersimmonWood,at(1.524,z),{.592,.013,.026});
}

void gate(Model& m,const Spec& s,Car role,int k,double d,Doors* doors){
    const int open=role==Car::Tail?-1:1;
    for(int n:{-1,1})leaf(doors && k==open?(*doors)[n==open?1:0]:m,s,k,d,n);
    auto at=[&](double y,double z){return V{-d,k*y,z};};
    m.box(Paint,at(1.574,1.093),{1.302,.153,.301});
    m.box(Paint,at(1.574,3.325),{1.302,.153,.25});
    m.box(Seal,at(1.58,3.198),{1.303,.13,.014});
    m.box(Alloy,at(1.626,floor),{1.304,.327,.038});
    for(int j=0;j<7;j++)m.box(Silver,at(1.501+.043*j,1.266),{1.296,.019,.009});
    m.box(Yellow,at(1.429,1.249),{1.303,.064,.014});
    m.box(s.ginzaRetro()?Paint:Alloy,at(1.664,3.246),{1.377,.035,.039});
    m.box(Light,at(1.681,3.316),{.144,.016,.034});
    // Inside an architrave conceals the door motors. The original
    // contains two monitors, the heritage stock has a third centre panel.
    Surface wall=s.ginzaRetro()?CamphorWood:Shell;
    m.box(wall,at(1.406,3.351),{1.539,.214,.293});
    m.box(s.ginzaRetro()?PersimmonWood:Alloy,at(1.321,3.207),{1.54,.062,.034});
    int n=s.ginzaRetro()?3:2;
    for(int j=0;j<n;j++){
        V screen=at(1.288,3.347)+V{.446*(j-.5*(n-1)),0.,0.};
        m.box(Seal,screen,{.442,.03,.234});
        m.box(Linen,screen-V{0,k*.017,0},{.412,.018,.208});
        if(j==0){
            m.box(CabTurquoise,screen+V{0,-k*.028,-.034},{.411,.012,.134});
            m.tube(Yellow,screen+V{.074,-k*.029,.044},screen+V{.074,-k*.036,.044},.047,16);
            m.triangle(CabBlue,screen+V{-.183,-k*.035,-.094},screen+V{-.043,-k*.035,.054},screen+V{.071,-k*.035,-.094});
        }else{
            m.box(Paint,screen-V{0,k*.028,.025},{.41,.011,.027});
            for(int a=-2;a<=2;a++){
                V p=screen+V{.077*a,-k*.035,-.025};
                m.tube(a==1?Carmine:Iron,p,p-V{0,k*.009,0},.019,9);
                m.box(Iron,p+V{0.,0.,.061},{.054,.011,.011});
            }
        }
    }
}

void wall(Model& m,const Spec& s,Car role,int gap,int k,double a,double b,Seating* seats){
    const double width=b-a,d=(b+a)*.5;
    const bool old=s.ginzaRetro(),end=!gap || gap==3,shallow=!gap && role!=Car::Coach;
    auto at=[&](double y,double z){return V{-d,k*y,z};};
    panes::Field g;
    Surface timber=old?CamphorWood:Shell,border=old?PersimmonWood:Alloy;
    if(!shallow){
        double mid=end?(gap?b-.884:a+.884):d,w=end?1.156:2.007;
        g.light(mid,2.564,w,.967,.095);
        V sill{-mid,k*1.459,2.028};
        m.box(border,sill,{w+.132,.079,.086});
        m.box(old?Bronze:Silver,sill-V{0,k*.046,.011},{w+.103,.021,.021});
        m.box(border,sill+V{0.,0.,1.054},{w+.121,.071,.065});
        if(!end){
            m.box(Seal,{-mid,k*1.651,2.564},{.045,.043,.984});
            m.box(border,{-mid,k*1.48,2.564},{.049,.069,1.046});
        }
        for(double n:{-1.,1.}){
            m.box(border,{-mid+n*(w*.5+.017),k*1.471,2.561},{.073,.067,1.034});
            if(n>0 && !gap)continue;
            if(n<0 && gap==3)continue;
            double x=n>0?-a-.354:.354-b;
            V p{x,1.471*k,2.557};
            if(old && end){
                m.box(PersimmonWood,p,{.164,.078,.585});
                m.box(Bronze,p-V{0,k*.038,0},{.121,.052,.558});
                m.box(DeckLamp,p-V{0,k*.059,0},{.091,.048,.487});
                for(double u:{-.227,.227})m.box(Bronze,p+V{0,-k*.081,u},{.127,.024,.023});
            }else{
                m.box(border,p,{.424,.052,.441});
                m.box(Linen,p-V{0,k*.032,0},{.39,.028,.412});
                if(!old){
                    m.box(CabTurquoise,p-V{0,k*.047,.149},{.38,.018,.103});
                    m.tube(Paint,p+V{.066,-k*.046,.046},p+V{.066,-k*.055,.046},.099,22);
                    for(int j=0;j<5;j++)m.box(Iron,p+V{-.112,-k*.046,.126-j*.039},{.074,.017,.012});
                }
            }
        }
        bench(m,s,role,gap,k,a,b,seats);
    }
    g.build(m,k,Paint,timber,[](double){return 1.65;},a,b,floor,3.45,{},.153,0,.031);
    m.box(Paint,at(1.571,1.092),{width,.158,.305});
    if(old){
        for(double z:{1.955,3.172}){
            m.box(Paint,at(1.661,z),{width,.039,.069});
            m.box(Stripe,at(1.658,z-.041),{width,.023,.008});
        }
    }else{
        m.box(Stripe,at(1.654,1.95),{width,.013,.035});
        m.box(Silver,at(1.656,1.997),{width,.019,.049});
    }
    for(int n:{-1,1}){
        if(n<0 && !gap)continue;
        if(n>0 && gap==3)continue;
        const double x=-d-n*(width*.5-.013);
        m.box(Seal,{x,k*1.629,2.237},{.028,.035,1.976});
        m.box(border,{x,k*1.48,2.234},{.031,.033,1.976});
    }
}
}

void saloon(Model& m,const Spec& s,int car,Seating* seats,Doors* doors){
    const auto role=roleOf(s,car);
    const double L=s.length(car),a=role==Car::Coach?0.:s.nose();
    double edge=a?.277:0.;
    m.box(Carpet,{-(L+edge)*.5,0.,floor-.063},{L-edge-.02,3.071,.126});
    m.box(Iron,{-(L+.277)*.5,0.,1.045},{L-.331,3.117,.178});
    // A red cap wraps over the cab. Low ventilation slots and a
    // shallow cooling tray keep clear of the tunnel roof.
    auto arc=[](double y,double x){
        return V{x,y,3.45+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)))};
    };
    auto normal=[](V p){return V{0.,1.08*std::pow(p.y/1.65,5)/1.65,(p.z-3.45)/.36}.unit();};
    auto profile=[](int n){return std::sin(n*pi/44.)*1.65;};
    for(int j=-22;j<22;j++){
        double p=profile(j),q=profile(j+1);
        V b=arc(p,-a),c=arc(q,-a);
        m.smooth(Stripe,b,c,arc(q,-L),arc(p,-L),normal(b),normal(c),normal(c),normal(b));
    }
    for(double k:{-1.,1.}){
        V c{-.5*L+k*3.337,0.,3.819};
        m.box(Rubber,c,{5.922,2.466,.043});
        m.box(Stripe,c+V{0.,0.,.021},{5.876,2.45,.072});
        for(int n:{-1,1}){
            V panel=c+V{n*1.362,0.,.061};
            m.box(Body,panel,{2.583,2.168,.039});
            for(int j:{-1,1}){
                V grille=panel+V{j*.602,0,.029};
                m.box(Iron,grille,{.835,1.967,.024});
                for(int t=-8;t<=8;t++)m.box(Stripe,grille+V{.048*t,0,.013},{.026,1.951,.026});
                for(int r:{-1,1})m.box(Body,grille+V{0.,r*.424,.026},{.845,.034,.023});
            }
        }
    }
    for(int k:{-1,1}){
        double from=a;
        for(int gap=0;gap<=3;gap++){
            double d=gap==3?L+halfDoor:jamb(s,role,gap);
            wall(m,s,role,gap,k,from,d-halfDoor,seats);
            if(gap!=3)gate(m,s,role,k,d,doors);
            from=d+halfDoor;
        }
        m.box(s.ginzaRetro()?Paint:Stripe,{-(L+.44)*.5,k*1.658,3.432},{L-.48,.046,.044});
        m.box(Iron,{-.5*L,k*1.567,.941},{L-.387,.094,.039});
        // Electrical boxes behind the long low sill, with access
        // panels, bolt strips and a bundle of exposed cables.
        for(int i=0;i<4;i++){
            V c{-.5*L+(i-1.5)*1.746,k*1.041,.673};
            if((i==3 && k<0) || (i==1 && k>0)){
                for(double y:{1.162,.831}){
                    V p{c.x+.694,y*k,.659};
                    m.tube(Iron,p,p-V{1.395,0.,0.},.164,14);
                    for(double x:{.18,1.19})m.tube(Alloy,p-V{x,0.,0.},p-V{x+.071,0.,0.},.173,14);
                }
            }else{
                m.box(Body,c,{1.624,.761,.524});
                m.box(Iron,c+V{0,k*.394,0},{1.581,.037,.468});
                for(int n:{-1,1}){
                    V p=c+V{n*.381,k*.419,0.};
                    m.box(Alloy,p,{.746,.036,.437});
                    m.box(Body,p+V{0.,.026*k,0.},{.71,.027,.395});
                    if(i%2){
                        for(int j=-3;j<=3;j++)m.box(Iron,p+V{0.,.04*k,.037*j},{.536,.013,.018});
                    }else m.box(Iron,p+V{n*.292,.041*k,.023},{.024,.024,.104});
                }
            }
            m.tube(Iron,{-1.5,1.532*k,.873-i*.04},{1.5-L,1.532*k,.873-i*.04},.016,7);
        }
    }
    cabin(m,s,role);
}

void truck(Model& m,Car role,double x,int k){
    // SC101-inspired frame. One wheelset has guide links. A contact
    // shoe sits beside the fixed axle except underneath the driver's cab.
    const double dir=x> -7?1.:-1.;
    auto at=[&](double t,double y,double z){return V{x+dir*t,k*y,z};};
    m.box(Body,at(0,1.063,.568),{1.449,.231,.164});
    m.box(Alloy,at(0,1.076,.632),{1.488,.247,.039});
    m.tube(Body,at(0,1.061,.593),at(0,1.061,.733),.321,18);
    for(int i=0;i<3;i++)
        m.tube(Rubber,at(0,1.061,.727+i*.076),at(0,1.061,.798+i*.076),.322+(i%2)*.022,18);
    m.tube(Body,at(0,1.061,.948),at(0,1.061,.99),.361,18);
    for(int n:{-1,1}){
        m.beam(Body,at(n*.548,1.061,.584),at(n*1.196,1.061,.761),.219,.182);
        m.beam(Alloy,at(n*.822,1.181,.732),at(n*1.266,1.181,.758),.113,.062);
        m.box(Body,at(n,1.065,.468),{.332,.252,.333});
        for(int j=0;j<3;j++)m.tube(Iron,at(n,1.067,.574+.05*j),at(n,1.067,.613+.05*j),.151,14);
        for(int i=0;i<3;i++)
            m.tube(i==1?Body:Iron,at(n,.877+.274*(i>0)+.042*(i>1),.43),
                   at(n,1.153+i*.042,.43),.194-.045*i,18);
        for(int j=0;j<6;j++){
            const double a=j*pi/3;
            double t=n+.117*std::cos(a),z=.43+.117*std::sin(a);
            m.tube(Silver,at(t,1.191,z),at(t,1.219,z),.017,7);
        }
        m.beam(Body,at(n*.937,1.188,.387),at(n*.519,1.203,.452),.061,.075);
    }
    m.tube(Alloy,at(.267,1.213,.587),at(.607,1.213,.829),.067,12);
    m.tube(Silver,at(.592,1.213,.818),at(.748,1.213,.934),.027,9);
    // The metal shoe is set to the same height in both directions.
    if(role==Car::Coach || dir<0){
        m.beam(Iron,at(-.623,1.135,.665),at(-.708,1.36,.391),.086,.076);
        m.box(Body,at(-.968,1.362,.378),{1.038,.122,.094});
        m.box(Rubber,at(-.966,1.388,.286),{.882,.104,.101});
        for(int j:{-1,1}){
            V p=at(-.954+j*.226,1.392,.225);
            m.tube(Bronze,p,p+V{0.,0.,.082},.067,10);
            m.beam(Copper,p,at(-.954+j*.322,1.431,.13),.056,.063);
        }
        m.box(Iron,at(-.954,1.433,.119),{.837,.151,.047});
        m.box(Silver,at(-.954,1.436,.087),{.646,.141,.021});
    }
}
}
