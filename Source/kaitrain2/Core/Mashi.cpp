#include "Swallow.h"
#include "NumberPlate.h"

namespace rail::swallow {
namespace {
void chair(Model& m,V c,double facing){
    constexpr double h=.418;
    for(double x:{-.144,.144})for(double y:{-.166,.166})
        m.beam(CherryWood,c+V{x,y,-.017},c+V{x*1.141,y*1.076,-h},.041,.041);
    m.box(PersimmonWood,c-up*.081,{.409,.448,.046});
    upholster(m,PlumWeave,c-up*.026,{.218,.219,.057},{.039,.044,.029},false);
    for(double y:{-.212,.212})
        m.beam(CherryWood,c+V{-.173*facing,y,-.089},c+V{-.264*facing,y,.584},.053,.046);
    m.box(CherryWood,c+V{-.257*facing,0,.534},{.054,.445,.104});
    m.box(PersimmonWood,c+V{-.209*facing,0,.226},{.049,.431,.057});
    upholster(m,PlumWeave,c+V{-.189*facing,0,.363},{.037,.194,.127},{.019,.033,.043},false);
}

void water(Model& m,V tray){
    // Open drinking glass. Keep the lip thin and the surface of
    // the water visibly below it when seen from a dining chair.
    constexpr int sides=16;
    auto radial=[](int i){
        double a=i*2.*pi/sides;
        return V{std::cos(a),std::sin(a),0};
    };
    for(int i=0;i<sides;i++){
        V p=radial(i),q=radial(i+1),top=tray+up*.117;
        m.smooth(Glazing,tray+p*.026,tray+q*.026,top+q*.034,top+p*.034,p,q,q,p);
        m.quad(Silver,top+p*.034,top+q*.034,top+q*.032+up*.001,top+p*.032+up*.001);
    }
    m.tube(Silver,tray,tray+up*.005,.026,sides);
    m.tube(CabMist,tray+up*.005,tray+up*.074,.028,sides);
    for(double y:{-.004,.005})
        m.tube(Linen,tray+V{-.028,y,.015},tray+V{-.033,y,.111},.0008,5);
}
void cutlery(Model& m,V c,double facing){
    V fork=c+V{0,.151*facing,0};
    m.box(Silver,fork,{.155,.013,.009});
    V spoon=c+V{0,-.148*facing,0};
    m.box(Silver,spoon,{.174,.013,.01});
    for(int i=-1;i<=1;i++)
        m.box(Alloy,fork+V{facing*.091,.007*i,0},{.041,.004,.009});
    m.tube(Alloy,spoon+V{facing*.089,0,0},spoon+V{facing*.089,0,.008},.021,10);
}
void diningTable(Model& m,int j,int side){
    // Five two-place tables opposite five four-place tables. Car 9 is
    // a shared room. These chairs are not extra reservations.
    const bool small=side>0;
    V c{-tableAt(j),small?.926:-.689,1.92};
    double w=small?.648:1.137;
    m.box(Bronze,c-up*.669,{.338,.371,.057});
    m.tube(Iron,c-up*.651,c-up*.046,.048,10);
    m.box(CherryWood,c-up*.038,{.793,w,.069});
    m.box(Linen,c,{.811,w,.019});
    m.box(Linen,c+V{0,-side*(w*.5-.01),-.072},{.814,.026,.158});
    for(int dir:{-1,1}){
        m.box(Linen,c+V{dir*.399,0,-.073},{.027,w,.132});
        m.box(CabTurquoise,c+V{dir*.309,0,.01},{.008,w,.005});
        for(int i=0;i<(small?1:2);i++){
            double y=small?0:(i-.5)*.519;
            chair(m,c+V{-.674*dir,y,-.295},dir);
            V place=c+V{-.183*dir,y,.014};
            cutlery(m,place+up*.003,dir);
            if(!(small&&j==2&&dir>0)){
                m.tube(CabMist,place,place+up*.019,.117,15);
                m.tube(Bronze,place+up*.019,place+up*.021,.111,15);
                m.tube(Linen,place+up*.021,place+up*.024,.106,15);
                for(int fold=0;fold<3;fold++){
                    V tip=place+V{0,fold*.004,.027+.005*fold};
                    m.box(Linen,tip,{.133,.08,.005});
                    for(double x:{-.051,.051})
                        m.box(CabTurquoise,tip+V{x,0,.0027},{.003,.08,.0008});
                }
            }
            water(m,place+V{dir*.092,-dir*.221,.003});
        }
    }
    V lamp=c+V{0,side*(w*.5-.107),.01};
    m.tube(Bronze,lamp,lamp+up*.024,.071,14);
    m.tube(Bronze,lamp+up*.024,lamp+up*.308,.014,9);
    m.tube(Plaster,lamp+up*.246,lamp+up*.357,.086,16);
    m.tube(StripLamp,lamp+up*.241,lamp+up*.251,.085,16);
    m.tube(Bronze,lamp+up*.351,lamp+up*.361,.087,16);
}
void galley(Model& m){
    m.box(CherryWood,{-15.486,-.269,1.644},{6.593,.235,.883});
    m.box(Plaster,{-15.486,-.312,1.647},{6.426,.185,.792});
    m.box(Alloy,{-15.486,-.294,2.107},{6.622,.503,.041});
    m.box(Plaster,{-15.683,-.249,3.185},{6.771,.232,.619});
    for(double x:{-12.424,-15.743,-18.801})
        m.box(CherryWood,{x,-.276,2.535},{.113,.128,1.031});
    for(double x:{-14.643,-17.139}){
        m.box(Plaster,{x,.911,1.66},{2.471,.699,.913});
        m.box(Alloy,{x,.884,2.145},{2.485,.802,.067});
        for(int j=0;j<3;j++){
            double a=x-.78+j*.771;
            m.box(Iron,{a,.511,1.721},{.727,.091,.682});
            m.box(CabSlate,{a,.464,1.703},{.662,.051,.585});
            m.box(Silver,{a,.418,1.898},{.363,.043,.042});
            V c{a,.866,2.173};
            if(x<-16){
                m.tube(Iron,c,c+up*.043,.225,13);
                m.tube(Silver,c+up*.043,c+up*(.263+j*.072),.162,16);
                m.tube(Iron,c+up*(.263+j*.072),c+up*(.286+j*.072),.185,16);
                m.tube(CabSlate,c+up*(.28+j*.072),c+up*(.316+j*.072),.044,9);
            }else{
                for(int v=0;v<6;v++){
                    V b=c+up*(.014+v*.031);
                    m.tube(CabMist,b,b+up*.026,.144,15);
                    m.tube(Linen,b+up*.021,b+up*.028,.149,15);
                }
            }
        }
    }
    m.box(CabSlate,{-17.232,.781,3.125},{2.474,.884,.202});
    m.box(Iron,{-17.232,.746,3.349},{1.273,.577,.394});
    m.box(CabMist,{-12.184,.812,2.101},{.922,.844,1.8});
    m.box(Alloy,{-12.184,.374,2.116},{.846,.041,1.752});
    m.box(Seal,{-12.184,.344,2.397},{.819,.029,.027});
    m.box(Silver,{-11.862,.309,2.223},{.112,.053,.042});
    for(int j=0;j<9;j++){
        V c{-12.848-.239*j,-.35,2.137};
        m.tube(Linen,c,c+up*.134,.062,11);
        m.tube(CocoaWeave,c+up*.13,c+up*.135,.056,11);
        m.tube(Bronze,c+up*.09,c+up*.108,.064,11);
    }
}
}

void restaurant(Model& m){
    for(int i=0;i<11;i++){
        double d=1.162+i*1.624;
        V c{-d,0,3.546};
        m.tube(Bronze,c,c+up*.157,.185,16);
        m.tube(Linen,c-up*.066,c,.17,16);
        m.tube(StripLamp,c-up*.082,c-up*.063,.146,16);
    }
    for(int k:{-1,1}){
        m.box(PersimmonWood,{-9.727,k*1.17,3.168},{19.23,.203,.107});
        m.box(Bronze,{-9.727,k*1.074,3.156},{19.22,.041,.017});
        m.box(CherryWood,{-1.172,k*.914,2.139},{.091,.884,2.148});
        m.box(Plaster,{-1.172,k*.914,2.145},{.109,.704,1.793});
        m.box(CherryWood,{-10.991,k*.883,2.246},{.119,.934,2.198});
        m.box(Plaster,{-10.991,k*.883,2.231},{.149,.784,1.881});
        m.box(CherryWood,{-10.991,k*.405,2.235},{.174,.062,2.176});
        m.tube(Bronze,{-10.897,k*.416,1.659},{-10.897,k*.416,2.448},.024,9);
        m.box(CherryWood,{-10.991,k*.312,3.195},{.126,.637,.313});
        m.box(PersimmonWood,{-1.172,k*.306,3.183},{.124,.716,.206});
        for(int j=0;j<5;j++)diningTable(m,j,k);
    }
    for(double x:{-1.238,-10.904}){
        int k=x>-5?-1:1;
        numberPlate(m,{x,0,3.174},{double(k),0,0},{0,double(k),0},"DINING CAR",.076,Stripe,PersimmonWood);
    }
    for(int i=0;i<35;i++)for(int j=-4;j<=4;j++)
        m.box((i+j)%2?CocoaWeave:SandWeave,{-1.261-.278*i,j*.28,1.201},{.277,.279,.011});
    galley(m);
}
}
