#include "Kiha.h"
#include "CoachPanes.h"

namespace rail::kiha {
namespace {
void compartment(Model& m,int k,int index,Seating* seats){
    // Each pair backs onto the previous pair. Number thirteen faces
    // a cream partition at the end of the half-width light.
    const int f=index%2?1:-1;
    const double x=-row-.5*pitch*(index+(f>0?1.:0.));
    auto p=[&](double d,double y,double z){return V{x+f*d,y*k,z};};
    for(double y:{.491,1.328}){
        for(double d:{.076,.478}){
            m.box(Zinc,p(d,y,1.392),{.053,.058,.291});
            m.box(Alloy,p(d,y,1.252),{.089,.084,.022});
        }
        m.box(Alloy,p(.281,y,1.552),{.539,.061,.031});
    }
    m.box(IndigoWeave,p(.27,.943,1.614),{.457,1.054,.136});
    m.tube(IndigoWeave,p(.495,.42,1.615),p(.495,1.466,1.615),.068,10);
    m.beam(IndigoWeave,p(.142,.942,1.672),p(.071,.942,2.148),1.051,.138);
    m.box(IndigoWeave,p(.071,.942,2.225),{.117,1.05,.208});
    m.tube(IndigoWeave,p(.07,.425,2.328),p(.07,1.456,2.328),.059,10);
    m.box(Silver,p(.064,.401,1.945),{.079,.044,.907});
    m.beam(Iron,p(.077,.401,1.535),p(.219,.401,1.884),.034,.061);
    m.box(Alloy,p(.2,.401,1.878),{.373,.087,.031});
    m.box(Linen,p(.334,.396,1.916),{.304,.092,.069});
    m.tube(Linen,p(.489,.351,1.916),p(.489,.441,1.916),.035,10);
    if(index%2==0){
        V loop[]={{x,.391*k,2.392},{x,.369*k,2.437},{x,.309*k,2.478},
                  {x,.203*k,2.478},{x,.177*k,2.45},{x,.177*k,2.188},{x,.391*k,2.188}};
        for(int i=0;i<6;i++)m.tube(Silver,loop[i],loop[i+1],.015,7);
        m.box(Alloy,p(.015,.39,2.237),{.058,.031,.175});
    }
    if(seats)for(double y:{.68,1.203})seats->push_back({p(.293,y,1.683),f>0?0.:pi});
}

void bench(Model& m,int k,double a,double b,int places,Seating* seats){
    const double center=-(a+b)*.5,length=b-a;
    auto p=[&](double d,double y,double z){return V{center+d,y*k,z};};
    for(double d:{length*.411,0.,-length*.411}){
        m.box(Zinc,p(d,1.055,1.397),{.051,.047,.287});
        m.box(Alloy,p(d,1.055,1.26),{.117,.094,.034});
    }
    m.box(Alloy,p(0,1.157,1.548),{length,.595,.036});
    m.box(IndigoWeave,p(0,1.144,1.622),{length,.54,.136});
    m.tube(IndigoWeave,p(-length*.5,.876,1.623),p(length*.5,.876,1.623),.066,10);
    m.beam(IndigoWeave,p(0,1.351,1.685),p(0,1.434,2.016),length,.129);
    m.tube(IndigoWeave,p(-length*.5,1.434,2.011),p(length*.5,1.434,2.011),.064,10);
    for(int i=0;i<places;i++){
        const double x=length*((i+.5)/places-.5);
        if(seats)seats->push_back({p(x,1.125,1.69),-k*pi*.5});
        V rail=p(x,.847,3.111);
        m.box(Iron,rail,{.043,.057,.061});
        m.box(Shell,rail-V{0,0,.095},{.036,.023,.196});
        auto ring=[&](int j){
            double u=j*pi/6.;
            return rail+V{std::cos(u)*.071,0,-.253+.071*std::sin(u)};
        };
        for(int j=0;j<12;j++)m.tube(Linen,ring(j),ring(j+1),.011,6);
    }
    for(double d:{-length*.5,length*.5}){
        m.tube(Alloy,p(d,.84,1.489),p(d,.84,2.046),.018,8);
        m.tube(Alloy,p(d,.84,2.046),p(d,1.386,2.046),.018,8);
    }
    m.tube(Silver,p(-length*.55,.847,3.111),p(length*.55,.847,3.111),.019,9);
}

void washroom(Model& m){
    m.box(Shell,{-16.974,-.576,2.247},{1.677,.059,2.014});
    m.box(Shell,{-16.132,-1.014,2.247},{.061,.97,2.014});
    m.box(Shell,{-17.82,-1.014,2.247},{.061,.97,2.014});
    m.box(Alloy,{-16.944,-.528,2.186},{.819,.059,1.868});
    m.box(CabMist,{-16.944,-.497,2.186},{.751,.018,1.784});
    for(double z:{1.592,2.905})for(int j=0;j<6;j++)
        m.box(Iron,{-16.944,-.481,z-.024*j},{.427,.012,.008});
    m.box(Seal,{-16.944,-.481,2.421},{.175,.013,.137});
    for(int dx:{-1,1}){
        V p={-16.944+.046*dx,-.468,2.436};
        m.tube(Shell,p,p+V{0,.011,0},.014,8);
        m.box(Shell,p-V{0,0,.047},{.024,.01,.054});
    }
    m.tube(Alloy,{-16.656,-.444,1.985},{-16.656,-.444,2.252},.021,9);
    for(double z:{1.999,2.238})m.box(Alloy,{-16.656,-.467,z},{.029,.052,.032});
}

void ticketMachine(Model& m){
    // The game's stamp dispenser stands next to the inner entrance of
    // the first car. Its printing surface looks into the aisle.
    V p={-17.703,1.109,2.081};
    m.box(Iron,p-V{0,0,.794},{.497,.501,.094});
    m.box(Zinc,p-V{0,0,.413},{.367,.416,.711});
    m.box(Seal,p-V{0,0,.561},{.282,.441,.184});
    for(int j=0;j<4;j++)
        m.box(Alloy,p-V{0,.228,.509+j*.036},{.247,.019,.018});
    m.box(CabGreen,p,{.667,.491,.946});
    m.box(Seal,p+V{0.,-.235,.029},{.627,.052,.827});
    m.box(Alloy,p+V{0.,-.171,.476},{.638,.121,.031});
    m.box(Paint,p+V{0.,-.143,.518},{.543,.083,.052});
    for(int k:{-1,1}){
        m.box(Silver,p+V{k*.324,-.248,.026},{.024,.037,.891});
        m.box(Zinc,p+V{0,-.247,k*.424+.029},{.648,.034,.031});
        for(double z:{-.39,.445})m.tube(Iron,p+V{k*.323,-.259,z},p+V{k*.323,-.277,z},.009,6);
        m.box(Alloy,p+V{k*.341,-.046,-.233},{.023,.287,.052});
    }
    m.box(Iron,p+V{0,-.268,.049},{.47,.03,.061});
    m.box(Shadow,p+V{0,-.297,.049},{.384,.048,.042});
    m.box(Alloy,p+V{0,-.296,.081},{.461,.045,.015});
    m.box(Silver,p+V{0,-.271,-.312},{.547,.046,.044});
}

void ceiling(Model& m,double a,double b){
    const double x=-(a+b)*.5,len=b-a;
    m.box(Linen,{x,0,3.341},{len,3.089,.182});
    for(int k:{-1,1}){
        m.box(Iron,{x,.491*k,3.222},{len-.761,.197,.067});
        for(int j=0;j<11;j++){
            const double d=(len-.866)/11.,p=a+.433+d*(j+.5);
            m.box(Shell,{-p,.491*k,3.204},{d-.024,.194,.071});
            for(double y:{.449,.533})
                m.tube(Display,{-p-d*.461,y*k,3.162},{-p+d*.461,y*k,3.162},.028,9);
        }
        const double end=k<0?16.091:17.612;
        for(int j=0;j<9;j++){
            double y=k*(.93+.061*j);
            m.tube(j?Zinc:Silver,{-3.531,y,3.02},{-end,y,3.02},j?.008:.021,6);
        }
        for(int j=0;j<=6;j++){
            const double d=std::lerp(3.531,end,j/6.);
            m.box(Alloy,{-d,1.193*k,3.036},{.048,.611,.047});
            m.tube(Silver,{-d,.935*k,3.021},{-d,.962*k,3.256},.019,7);
            m.tube(Zinc,{-d,1.197*k,3.032},{-d,1.49*k,3.171},.016,6);
        }
    }
    for(int j=0;j<7;j++){
        V p={-4.787-j*2.019,0,3.209};
        m.box(Shell,p,{.623,.533,.091});
        for(int l=-7;l<=7;l++)
            m.box(Iron,p+V{l*.034,0,-.048},{.017,.465,.009});
    }
}
}

void cabin(Model& m,const Spec& s,bool rear,Seating* seats){
    for(int k:{-1,1}){
        for(int j=0;j<13;j++)compartment(m,k,j,seats);
        for(double d:{row,row+6.5*pitch}){
            m.box(Shell,{-d,.946*k,1.937},{.043,1.094,.903});
            m.box(Zinc,{-d,.946*k,2.398},{.048,1.104,.027});
            m.box(Alloy,{-d,.397*k,1.937},{.056,.027,.931});
        }
        bench(m,k,3.276,row-.033,4,seats);
        if(k>0)bench(m,k,row+6.5*pitch+.042,17.317,6,seats);
    }
    if(!rear)ticketMachine(m);
    washroom(m);
    ceiling(m,s.nose(),s.length()-face-s.nose());
}
}

namespace rail::kiha {
void diesel(Model& m,const Spec& s){
    // Drive at the cab end, trailer at the gangway. Keep the
    // transmission clear of the two swinging bogie frames.
    const double shaft=-s.bogieInset()-bogiePitch(s)*.5;
    m.tube(Iron,{shaft,0,.43},{-7.418,0,.682},.067,10);
    for(double x:{-5.18,-6.91}){
        V p={x,0,.43-(x-shaft)*.091};
        m.tube(Zinc,p-V{.083,0,0},p+V{.082,0,0},.097,10);
    }
    m.tube(Iron,{-6.556,0,.658},{-7.874,0,.658},.331,14);
    m.tube(Zinc,{-7.771,0,.658},{-8.119,0,.658},.385,16);
    m.box(Iron,{-9.339,0,.696},{2.814,1.377,.612});
    m.box(Seal,{-10.723,.586,.661},{1.614,.901,.694});
    for(int j=0;j<6;j++){
        V p={-8.206-.426*j,-.774,.579};
        m.box(BoilerBlack,p,{.391,.578,.452});
        m.tube(Iron,p-V{0,.227,0},p-V{0,.527,0},.173,12);
        m.tube(Zinc,p-V{0,.469,0},p-V{0,.508,0},.179,12);
        m.tube(Alloy,p-V{0,.538,0},p-V{0,.583,0},.052,7);
        m.tube(Copper,p-V{0,.328,0},p+V{-.146,-.354,.274},.024,7);
    }
    for(int k:{-1,1}){
        m.box(Seal,{-12.774,.756*k,.675},{1.906,.952,.689});
        m.box(Zinc,{-12.774,1.24*k,.651},{1.765,.104,.631});
        m.box(Iron,{-12.774,1.303*k,.662},{1.617,.036,.503});
        for(int j=-10;j<=10;j++)m.box(Alloy,{-12.774+j*.072,1.328*k,.662},{.018,.025,.467});
        m.box(Iron,{-14.692,.819*k,.681},{1.346,.614,.576});
        m.box(Zinc,{-14.692,1.129*k,.683},{1.26,.041,.516});
        for(double x:{-15.246,-14.137}){
            m.box(Iron,{x,1.166*k,.624},{.081,.027,.122});
            m.box(Silver,{x,1.192*k,.678},{.061,.043,.028});
        }
        m.tube(Iron,{-5.439,.902*k,.646},{-7.562,.902*k,.646},.273,16);
        for(double x:{-5.795,-7.282})m.tube(Zinc,{x,.902*k,.646},{x-.076,.902*k,.646},.285,16);
        for(int j=0;j<3;j++)
            m.tube(Iron,{-5.428,1.286*k,.992-.039*j},{-15.882,1.286*k,.992-.039*j},.016,7);
    }
}
}
