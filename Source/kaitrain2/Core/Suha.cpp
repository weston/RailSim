#include "Swallow.h"
#include "CoachWindow.h"
#include "NumberPlate.h"

namespace rail::swallow {
namespace {
void highBack(Model& m,Plan p,double d,int k,Seating* seats){
    auto at=[&](double dx,double y,double z){return V{-d+dx,k*(.783+y),z};};
    auto wood=p.wood();
    m.box(Iron,at(0,0,1.339),{.273,.642,.182});
    m.box(wood,at(-.038,0,1.474),{.486,.889,.117});
    m.box(PersimmonWood,at(-.219,0,1.632),{.122,.894,.329});
    if(p.third()){
        // One window per row of fixed forward-facing third class seats.
        upholster(m,IndigoWeave,at(0,0,1.591),{.209,.438,.079},{.047,.06,.042},false);
        m.box(wood,at(-.237,0,1.988),{.078,.899,.718});
        upholster(m,IndigoWeave,at(-.153,0,1.976),{.077,.439,.34},{.044,.042,.064},false);
        m.box(wood,at(-.206,0,2.329),{.119,.914,.041});
        m.box(Bronze,at(-.288,0,2.018),{.023,.752,.024});
        for(double y:{-.371,.371})m.box(Bronze,at(-.284,y,1.928),{.047,.023,.197});
        m.box(wood,at(-.167,-.444,1.954),{.12,.056,.728});
        m.box(wood,at(-.022,-.451,1.651),{.334,.062,.269});
        m.box(PersimmonWood,at(-.014,-.457,1.811),{.443,.068,.057});
        m.box(Bronze,at(.154,-.457,1.727),{.046,.033,.123});
        m.box(Silver,at(-.168,-.477,2.259),{.071,.009,.041});
    }else{
        for(double y:{-.224,.224}){
            // Wide chairs in the SuRo with loose headrest covers.
            upholster(m,MossFabric,at(.036,y,1.591),{.268,.211,.088},{.071,.042,.047},false);
            m.beam(PersimmonWood,at(-.227,y,1.703),at(-.386,y,2.431),.433,.067);
            upholster(m,MossFabric,at(-.189,y,1.83),{.114,.213,.221},{.06,.053,.072},false);
            upholster(m,MossFabric,at(-.267,y,2.221),{.096,.218,.248},{.079,.063,.08},false);
            m.box(Linen,at(-.256,y,2.367),{.207,.32,.206});
            m.box(Linen,at(-.237,y,2.469),{.228,.328,.022});
            m.box(Bronze,at(-.123,y,2.334),{.013,.056,.019});
            m.box(wood,at(-.4,y,2.142),{.031,.377,.269});
            m.box(Bronze,at(-.421,y,2.253),{.021,.071,.031});
            m.beam(Iron,at(-.232,y,1.553),at(-.461,y,1.347),.071,.031);
            m.box(PersimmonWood,at(-.507,y,1.354),{.175,.369,.042});
        }
        for(int j=-1;j<=1;j++){
            double y=.452*j;
            m.box(wood,at(.015,y,1.684),{.397,.041,.298});
            m.box(Bronze,at(-.255,y,1.812),{.19,.041,.069});
            upholster(m,wood,at(.025,y,1.862),{.312,.033,.048},{.034,.018,.019},false);
        }
    }
    if(seats)for(double y:{-.222,.222})seats->push_back({at(.029,y,p.third()?1.67:1.679),0.});
}

void rack(Model& m,Plan p,int k){
    const double a=p.bay(0)-.503,b=p.bay(p.rows()-1)+.409;
    Surface mat=p.third()?Alloy:Bronze;
    for(int i=0;i<6;i++){
        V c{-a,k*(1.233-.074*i),2.993-.012*(i%3)};
        m.tube(mat,c,c+V{a-b,0,0},i==5?.022:.011,7);
    }
    for(int i=0;i<=p.rows();i+=2){
        double x=i==p.rows()?-b:-a-i*p.pitch();
        m.beam(mat,{x,k*1.263,3.314},{x,k*.875,2.981},.044,.034);
        m.beam(mat,{x,k*1.263,2.989},{x,k*.843,2.989},.043,.037);
        m.box(p.wood(),{x,1.24*k,3.153},{.072,.068,.352});
    }
    m.box(p.wood(),{-(a+b)*.5,k*1.192,3.251},{b-a,.183,.139});
    for(int i=p.third()?1:2;i<p.rows();i+=p.third()?7:5){
        V c{-p.bay(i),k*1.051,3.126};
        auto shell=(i+k)%3==0?CocoaWeave:PersimmonWood;
        m.box(shell,c,{.582,.325,.214});
        for(double x:{-.204,.204}){
            m.box(CherryWood,c+V{x,0,0},{.041,.338,.223});
            m.box(Bronze,c+V{x,k*-.177,0},{.048,.019,.038});
        }
        m.box(Iron,c+V{0,k*-.181,.019},{.176,.046,.033});
    }
}

void light(Model& m,double d){
    V c{-d,0,3.563};
    m.tube(CherryWood,c,c+up*.127,.19,16);
    m.tube(Iron,c-up*.032,c,.174,16);
    m.tube(Bronze,c-up*.063,c-up*.032,.136,16);
    for(int j=0;j<4;j++){
        double r=.137*std::sqrt(1.-j*j/16.);
        m.tube(StripLamp,c-up*(.059+.019*j),c-up*(.081+.019*j),r,16);
    }
}
void screen(Model& m,Plan p,double d,bool text){
    for(int k:{-1,1}){
        V c{-d,k*.876,2.263};
        m.box(p.wood(),c,{.097,.884,2.194});
        for(double y:{-.373,.373})m.box(PersimmonWood,c+V{0,y,-.027},{.118,.049,2.028});
        for(double z:{-.932,-.266,.917})m.box(PersimmonWood,c+up*z,{.115,.748,.044});
        if(text){
            int sign=p.guard()?-1:1;
            numberPlate(m,c+V{sign*.056,0,.277},{double(sign),0,0},{0,double(sign),0},
                        k==1?"NAGOYA":"OSAKA",.083,Linen,CabBlue);
        }
    }
    m.box(p.wood(),{-d,0,1.572},{.068,.88,.724});
    m.box(p.wood(),{-d,0,3.197},{.081,.947,.563});
    heritage::inset(m,{-d+.036,0,2.43},{0,1,0},{1,0,0},.762,1.019,.069,p.wood(),Bronze,Glazing,.034);
    for(double y:{-.403,.403})m.box(CherryWood,{-d,y,2.398},{.077,.076,1.106});
    m.box(Bronze,{-d,.378,2.033},{.132,.043,.179});
    if(text)for(int dir:{-1,1})
        numberPlate(m,{-d+dir*.048,0,3.084},{double(dir),0,0},{0,double(dir),0},
                    p.dining()?"DINING":p.first()?"FIRST":p.third()?"THIRD":"SECOND",.077,
                    p.third()?Linen:Stripe,PersimmonWood);
}
void parcels(Model& m){
    for(int k:{-1,1}){
        for(double z:{1.369,2.166,2.955})
            m.box(CherryWood,{-5.212,k*.945,z},{2.181,.68,.084});
        for(double x:{-4.181,-5.286,-6.238})
            m.box(Iron,{x,k*.629,2.146},{.062,.063,1.894});
        for(int shelf=0;shelf<2;shelf++)for(int i=0;i<3;i++){
            double z=1.511+shelf*.796,x=-4.538-i*.686;
            for(int j=0;j<2;j++){
                Surface hue=(shelf+i+j)%3==0?PlumWeave:(i+k)%2?CocoaWeave:IndigoWeave;
                V c{x,k*.94,z+j*.236};
                upholster(m,hue,c,{.305,.225,.116},{.065,.049,.036},false);
                for(double dx:{-.191,.191}){
                    m.box(CherryWood,c+V{dx,0,0},{.043,.461,.233});
                    m.box(Stripe,c+V{dx,k*-.229,0},{.072,.02,.041});
                }
                m.box(PersimmonWood,c+V{0,k*-.241,0},{.197,.062,.028});
                m.box(Linen,c+V{.096,k*-.235,-.043},{.076,.018,.086});
            }
        }
    }
    V c{-.727,-.85,1.974};
    m.box(CherryWood,c,{1.017,.816,.062});
    m.box(PersimmonWood,c+V{0,-.343,-.39},{1.003,.047,.797});
    for(int j=0;j<5;j++)m.box(Linen,c+V{.018*j,0,.034+.01*j},{.304,.391,.009});
    m.box(Body,c+V{-.271,0,.096},{.321,.228,.117});
    m.tube(Iron,c+V{-.348,.026,.098},c+V{-.348,.026,.309},.065,10);
    m.tube(Seal,c+V{-.348,-.109,.306},c+V{-.348,.192,.306},.046,12);
    for(double y:{-.11,.179})m.tube(Seal,c+V{-.348,y,.29},c+V{-.348,y,.34},.057,10);
}
}

void interior(Model& m,Plan p,Seating* seats){
    for(double y:{-.36,.36})m.tube(CherryWood,{-.179,y,3.633},{-p.end()+.152,y,3.633},.025,9);
    for(double d=1.285;d<p.end();d+=1.152){
        for(int k:{-1,1}){
            m.beam(p.wood(),{-d,k*.215,3.64},{-d,k*1.017,3.459},.043,.048);
            m.beam(p.wood(),{-d,k*1.017,3.459},{-d,k*1.326,3.231},.043,.054);
        }
    }
    if(p.first()){
        salon(m,seats);
        return;
    }
    if(p.dining()){
        restaurant(m);
        return;
    }
    for(double d=1.151;d<19.;d+=1.882)light(m,d);
    double start=p.guard()?7.836:p.third()?1.255:3.715;
    double end=18.145;
    screen(m,p,start,true);screen(m,p,end,false);
    double center=-(start+end)*.5;
    m.box(p.third()?CabSlate:Carpet,{center,0,floor+.004},{end-start,.657,.008});
    for(int k:{-1,1}){
        m.box(Bronze,{center,k*.334,floor+.014},{end-start,.026,.014});
        for(int i=0;i<p.rows();i++)highBack(m,p,p.bay(i)+.078,k,seats);
        rack(m,p,k);
    }
    if(p.guard()){
        screen(m,p,1.778,false);
        screen(m,p,6.448,false);
        parcels(m);
    }else if(p.second()){
        screen(m,p,1.221,false);
        m.box(p.wood(),{-2.52,-.366,2.213},{2.349,.079,2.188});
        m.box(CherryWood,{-2.569,-.312,2.147},{1.186,.033,1.949});
        numberPlate(m,{-2.56,-.285,2.623},{0,1,0},{-1,0,0},"WC",.099,Linen,Body);
        m.box(Bronze,{-2.166,-.249,2.05},{.045,.035,.256});
    }
}
}
