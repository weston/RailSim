#include "Ginga.h"
#include "NumberPlate.h"

namespace rail::ginga {
namespace {
void stool(Model& m,double d,double y,double r=.203){
    V c{-d,y,1.273};
    m.tube(Seal,c,c+up*.109,r*.825,16);
    m.tube(PersimmonWood,c+up*.081,c+up*.371,r,20);
    m.tube(Stripe,c+up*.322,c+up*.338,r+.003,20);
    m.tube(PersimmonWood,c+up*.348,c+up*.411,r*1.04,20);
    m.tube(CherryWood,c+up*.408,c+up*.43,r*.886,20);
}
void cases(Model& m,double d,int k,int seed){
    const V n{0,-double(k),0},across{double(k),0,0};
    auto p=[&](double x,double y,double z){return V{-d+x,k*y,z};};
    m.box(CherryWood,p(0,1.201,2.093),{1.584,.119,1.671});
    m.box(PersimmonWood,p(0,1.037,1.418),{1.607,.437,.361});
    for(double x:{-.773,.773})m.box(CamphorWood,p(x,1.021,2.073),{.045,.486,1.623});
    for(int i=0;i<3;i++){
        double h=1.601+.409*i;
        m.box(CamphorWood,p(0,1.042,h),{1.53,.431,.034});
        m.tube(Stripe,p(-.755,.841,h+.091),p(.755,.841,h+.091),.008,7);
        for(double x:{-.629,.014,.636})m.tube(Stripe,p(x,.841,h+.012),p(x,.841,h+.093),.011);
        constexpr Surface book[]={PlumWeave,Carpet,Carmine,PersimmonWood,BoilerBlack,IndigoWeave,CherryWood,Plaster,MossFabric,Copper};
        int first=(seed+i*3)%12;
        for(int j=0;j<19;j++){
            if(j>=first && j<first+3)continue;
            double x=-.691+.076*j;
            double tall=.248+.046*std::cos(332.7*i+11.38*j+seed);
            double depth=.887+.026*std::sin(2.461*j+seed);
            m.box(book[(j*7+i*3+seed)%10],p(x,depth+.118,h+.016+tall*.5),{.071,.239,tall});
            for(double y:{.036,.047,.169})m.box(Stripe,p(x,depth-.003,h+y),{.061,.009,.005});
        }
    }
    m.box(PersimmonWood,p(0,1.018,2.878),{1.621,.502,.139});
    numberPlate(m,p(0,.753,2.877),n,across,seed>3?"KAMAISHI":"HANAMAKI",.083,Stripe,CherryWood,false);
}

void poster(Model& m,double d,int k,int shape){
    auto p=[&](double x,double z,double h=0.){return V{-d+x,k*(1.248-h),z};};
    m.box(CamphorWood,p(0,2.494),{.831,.041,.873});
    m.box(Linen,p(0,2.494,.024),{.787,.009,.836});
    m.box(IndigoWeave,p(0,2.514,.033),{.689,.011,.671});
    m.tube(shape%2?Stripe:Silver,p(-.159,2.627,.039),p(-.159,2.627,.046),.117,29);
    for(int i=0;i<5;i++){
        double x=-.249+.124*i;
        double y=2.428+.154*std::sin(shape+i*12.23);
        V a=p(x,y,.047);
        m.tube(Stripe,a,a+V{0,-k*.007,0},i%2?.014:.009,8);
        if(i)m.tube(Iron,p(x-.124,2.428+.154*std::sin(shape+(i-1)*12.23),.05),a,.003,5);
    }
    for(int i=0;i<2;i++)m.box(PersimmonWood,p(0,2.114+.018*i,.036),{.437-.089*i,.011,.007});
}
void sofa(Model& m,double d,int k,int count){
    auto p=[&](double x,double y,double z){return V{-d+x,k*y,z};};
    double half=count*.216;
    m.box(PersimmonWood,p(0,.987,1.439),{2*half,.48,.381});
    for(int i=0;i<count;i++){
        double x=(i+.5)*.432-half;
        upholster(m,CherryWood,p(x,.925,1.638),{.211,.258,.069},{.017,.05,.038},false);
        upholster(m,PersimmonWood,p(x,1.169,1.841),{.212,.063,.253},{.029,.023,.048},false);
        m.tube(CamphorWood,p(x-.116,1.102,2.061),p(x+.117,1.102,2.061),.006,5);
    }
    for(int j:{-1,1}){
        m.box(CherryWood,p(half*j,.961,1.594),{.062,.592,.651});
        m.box(CamphorWood,p(half*j,.961,1.936),{.073,.597,.04});
    }
}

void dial(Model& m,V pos){
    m.tube(CamphorWood,pos-up*.59,pos,.257,24);
    m.tube(CherryWood,pos,pos+up*.064,.334,32);
    V center=pos+up*.443;
    m.tube(Bronze,pos,center,.041);
    m.tube(Stripe,center-up*.051,center+up*.051,.076,16);
    const V right{.901,.434,0},normal{-.434,.901,0};
    for(int j=0;j<5;j++){
        auto at=[&](int i){
            double angle=i*pi/20.,a=j*.696,r=j?.259:.316;
            return center+right*(r*std::cos(angle))+(up*std::cos(a)+normal*std::sin(a))*(r*std::sin(angle));
        };
        for(int i=0;i<40;i++)m.tube(j?Bronze:Stripe,at(i),at(i+1),j?.008:.015,6);
        if(j)m.tube(Bronze,at(11),at(11)+right*.032,.025,8);
    }
}
void planetarium(Model& m){
    // An enclosed room with a side passage, leather stools and a
    // spherical projector under the arched ceiling. The screen and
    // projection are lit separately in the showroom.
    for(double d:{3.041,5.983}){
        m.box(Linen,{-d,-.371,2.591},{.069,1.824,1.662});
        m.box(CherryWood,{-d,-.371,1.619},{.071,1.827,.738});
        m.box(PersimmonWood,{-d,-.371,1.976},{.081,1.83,.039});
    }
    m.box(CherryWood,{-4.511,.545,2.288},{3.012,.058,2.098});
    m.box(Linen,{-4.511,.49,2.687},{2.916,.056,1.376});
    m.box(PersimmonWood,{-3.551,.581,2.206},{.818,.054,1.937});
    m.box(Stripe,{-3.878,.627,2.188},{.043,.073,.224});
    m.box(PersimmonWood,{-4.512,-.369,1.26},{2.909,1.683,.035});
    m.box(IndigoWeave,{-4.521,-.384,1.287},{2.833,1.689,.019});
    numberPlate(m,{-4.981,.597,2.486},{0,1,0},{-1,0,0},"STARS",.127,Stripe,BoilerBlack);
    for(double y:{-.924,.163})for(double d:{3.428,5.491})stool(m,d,y);
    for(double d:{3.159,5.872}){
        m.box(Stripe,{-d,-.371,2.504},{.103,.181,.249});
        m.box(Linen,{-d+(d<4?-.067:.067),-.371,2.519},{.088,.147,.197});
    }
    V c{-4.486,-.389,2.354};
    m.tube(CamphorWood,c-up*1.06,c-up*.207,.181,31);
    m.tube(CherryWood,c-up*.235,c-up*.192,.329,34);
    m.tube(Stripe,c-up*.209,c-up*.205,.331,34);
    for(int i=0;i<14;i++){
        auto at=[&](int j){double a=(i+j-7)*pi/16.;return c+up*(.236*std::sin(a));};
        auto radius=[](int t){return .236*std::cos((t-7)*pi/16.);};
        auto point=[&](int j,int k){return at(j)+V{std::cos(pi*k/18.),std::sin(pi*k/18.),0}*radius(i+j);};
        for(int k=0;k<36;k++){
            V a=point(0,k),b=point(0,k+1),v=point(1,k+1),w=point(1,k);
            m.smooth(BoilerBlack,a,b,v,w,(a-c).unit(),(b-c).unit(),(v-c).unit(),(w-c).unit());
        }
    }
    m.tube(Seal,c+up*.162,c+up*.248,.084,17);
    m.tube(Iron,c+up*.239,c+up*.257,.092,24);
    m.tube(CabMist,c+up*.256,c+up*.26,.06,20);
    numberPlate(m,c+V{-.241,0,0},{-1,0,0},{0,-1,0},"SKY",.032,Linen,Seal);
}

void shop(Model& m){
    auto p=[](double u,double y,double z){return V{-11.688+u,y,z};};
    m.box(PersimmonWood,p(0,-.883,1.667),{2.743,.743,.862});
    m.box(CamphorWood,p(0,-.873,2.094),{2.821,.843,.079});
    m.box(CherryWood,p(0,-1.198,2.514),{2.853,.113,1.246});
    m.box(CherryWood,p(0,-.891,3.092),{2.784,.874,.163});
    numberPlate(m,p(0,-.448,3.104),{0,1,0},{-1,0,0},"GINGA",.119,Stripe,CherryWood,false);
    for(int i=0;i<3;i++){
        const double h=2.133+i*.289;
        m.box(CamphorWood,p(0,-1.019,h),{2.719,.297,.047});
        for(int j=-4;j<5;j++){
            const double x=.288*j;
            m.box((i+j)%2?Carmine:IndigoWeave,p(x,-1.015,h+.126),{.254,.21,.189});
            m.box(Stripe,p(x,-.908,h+.161),{.177,.013,.014});
            m.box(Linen,p(x,-.909,h+.117),{.04,.013,.055});
        }
    }
    m.box(Seal,p(.93,-.718,2.196),{.443,.319,.115});
    m.box(CabSlate,p(.93,-.706,2.346),{.338,.056,.204});
    m.box(Display,p(.93,-.675,2.346),{.307,.012,.146});
    m.box(CherryWood,p(3.01,-1.197,2.465),{1.163,.137,1.291});
    for(int i=0;i<2;i++)poster(m,13.683+.905*i,-1,i+1);
}
}
void galleries(Model& m,Plan plan){
    if(plan.stars()){
        planetarium(m);
        cases(m,8.586,-1,2);
        dial(m,{-6.812,-.813,1.902});
        poster(m,6.959,1,3);
        poster(m,8.041,1,4);
        stool(m,8.024,.948);
        stool(m,7.312,.948);
    }else if(plan.shop()){
        // Six places on the lounge sofa are shared space. They do not
        // increase the number of bookable seats.
        shop(m);
        sofa(m,12.811,1,6);
        for(int i=0;i<3;i++)poster(m,11.963+i*.924,1,i);
        for(int i=0;i<3;i++)stool(m,9.377+i*.593,.891);
        m.box(PersimmonWood,{-15.555,-.626,2.242},{1.784,1.291,2.057});
        m.box(Linen,{-15.512,.039,2.252},{1.633,.058,1.921});
        m.tube(Stripe,{-16.131,.084,2.103},{-16.131,.084,2.383},.024);
    }else if(plan.library()){
        cases(m,1.958,1,3);
        m.box(CherryWood,{-1.43,-.757,2.223},{1.968,1.058,2.019});
        m.box(Linen,{-1.43,-.211,2.223},{1.876,.038,1.988});
        m.box(CamphorWood,{-1.423,-.181,2.284},{.847,.041,1.846});
        m.box(Stripe,{-1.762,-.14,2.187},{.044,.062,.211});
    }else{
        cases(m,1.386,-1,4);
        for(int i=0;i<3;i++){
            double d=1.133+i*.692;
            stool(m,d,.909);
            if(i<2)poster(m,d+.376,1,i);
        }
    }
}
}
