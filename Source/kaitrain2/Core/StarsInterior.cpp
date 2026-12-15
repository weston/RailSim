#include "SevenStars.h"
#include "Piano.h"

namespace rail::stars {
void light(Model& m,V foot,double r){
    auto disc=[&](Surface mat,double lo,double hi,double width){
        m.tube(mat,foot+V{0.,0.,lo},foot+V{0.,0.,hi},r*width,12);
    };
    disc(Bronze,0,.03,1.02);
    disc(Stripe,.026,.064,.641);
    disc(Bronze,.046,.271,.201);
    disc(Stripe,.211,.241,.327);
    disc(Stripe,.256,.273,1.12);
    for(int j=0;j<3;j++){
        double z=.267+.047*j;
        disc(DeckLamp,z,z+.047,1.061-.21*j);
    }
    disc(Bronze,.401,.418,.324);
}

// Flared ceramic tea bowl with a narrow foot and a wavy blue underglaze.
void ceramic(Model& m,V c,double r,Surface liquid){
    auto pt=[&](int j,double z,double radius){
        double t=j*pi/8.;
        return c+V{radius*std::cos(t),radius*std::sin(t),z}*r;
    };
    for(int j=0;j<16;j++){
        const double a=.698+.107*std::cos(j*pi/2),b=.698+.107*std::cos((j+1)*pi/2);
        m.quad(Enamel,pt(j,.116,.513),pt(j+1,.116,.513),pt(j+1,.39,.83),pt(j,.39,.83));
        m.quad(Enamel,pt(j,.39,.83),pt(j+1,.39,.83),pt(j+1,b,.931),pt(j,a,.931));
        m.quad(IndigoWeave,pt(j,a,.931),pt(j+1,b,.931),pt(j+1,b+.126,.971),pt(j,a+.126,.971));
        m.quad(Enamel,pt(j,a+.126,.971),pt(j+1,b+.126,.971),pt(j+1,1.155,1.),pt(j,1.155,1.));
        m.quad(Stripe,pt(j,1.155,1.),pt(j+1,1.155,1.),pt(j+1,1.155,.916),pt(j,1.155,.916));
        m.quad(Enamel,pt(j,1.155,.916),pt(j+1,1.155,.916),pt(j+1,.874,.862),pt(j,.874,.862));
        m.triangle(liquid,pt(j,.881,.872),pt(j+1,.881,.872),pt(0,.881,0));
    }
    m.tube(Enamel,c,c+V{0.,0.,r*.125},r*.56,12);
}
void chair(Model& m,V c,double yaw,Surface cloth){
    Model piece;
    for(int k:{-1,1}){
        for(int j:{-1,1}){
            V foot{k*.258,j*.273,-.459};
            piece.beam(CherryWood,foot,foot+V{-.036*k,-.017*j,.367},.043,.044);
            piece.tube(Bronze,foot,foot+V{0.,0.,.087},.032,7);
        }
        V arm{.221,k*.324,-.131};
        piece.tube(CherryWood,arm,arm+V{0.,0.,.385},.037,8);
        piece.tube(Stripe,arm+V{0,0,.271},arm+V{0,0,.29},.041,8);
        piece.beam(CherryWood,{-.292,k*.323,.21},{.25,k*.323,.21},.078,.064);
        piece.box(cloth,{-.039,k*.323,.246},{.467,.073,.031});
    }
    piece.box(CherryWood,{0.,0.,-.132},{.559,.632,.116});
    upholster(piece,cloth,{.031,0.,-.051},{.292,.29,.069},{.082,.067,.043},false);
    for(int n=-6;n<6;n++){
        auto back=[](int j,bool top,double offset){
            double u=j/6.;
            return V{-.294+.094*u*u-(top?.095:0.)+offset,u*.331,(top?.585-.139*u*u:-.143)};
        };
        V a=back(n,false,.051),b=back(n+1,false,.051),d=back(n,true,0),e=back(n+1,true,0);
        piece.quad(cloth,a,b,e,d);
        piece.quad(CherryWood,back(n,false,-.027),back(n+1,false,-.027),back(n+1,true,-.054),back(n,true,-.054));
        piece.beam(CamphorWood,d,e,.054,.052);
        piece.quad(CherryWood,d,e,back(n+1,true,-.054),back(n,true,-.054));
        if(n==-6 || n==5){
            int j=n<0?n:n+1;
            piece.beam(CherryWood,back(j,false,.023),back(j,true,-.019),.079,.061);
        }
    }
    m.mount(piece,{c,{std::cos(yaw),std::sin(yaw),0.},{-std::sin(yaw),std::cos(yaw),0.}});
}
void divider(Model& m,double d,int corridor){
    const double w=corridor?2.387:3.149;
    V c{-d,-corridor*.376,2.365};
    m.box(CherryWood,c,{.091,w,2.348});
    if(corridor){
        m.box(CamphorWood,{-d,.827*corridor,2.389},{.155,.071,2.387});
        m.box(CherryWood,{-d,1.156*corridor,3.387},{.11,.85,.241});
    }
    for(int i:{-1,1}){
        V side=c+V{i*.053,0.,.054};
        for(int j:{-1,1}){
            m.box(CamphorWood,side+V{0.,j*(w*.5-.143),0},{.021,.034,1.84});
            m.box(CamphorWood,side+V{0.,0.,j*.887},{.021,w-.283,.034});
        }
    }
}
namespace {
void vault(Model& m,Plan p){
    double L=p.end();
    if(!p.saloon()){
        m.box(CamphorWood,{-L*.5,0.,ceiling+.047},{L-.037,3.183,.094});
        for(int k:{-1,1}){
            m.box(CherryWood,{-L*.5,k*1.405,3.387},{L,.356,.188});
            m.box(DeckLamp,{-L*.5,k*1.222,3.351},{L,.021,.042});
        }
        for(int i=0;i<14;i++)m.box(CherryWood,{-1.097-i*1.386,0.,ceiling},{.059,2.531,.045});
        return;
    }
    // Open lattice following the ceiling curve. The salon uses white
    // lit inserts. The Blue Moon lounge has darker wooden coffers.
    const bool moon=p.car==1;
    auto ring=[](int i,double d){
        double t=i*pi/33.;
        return V{-d,1.851*std::sin(t),3.668-.864*(1.-std::cos(t))};
    };
    for(int n=-11;n<11;n++){
        V a=ring(n,.038),b=ring(n+1,.038),step{.076-L,0.,0.};
        m.quad(moon || std::abs(n+.5)>5.?CherryWood:DeckLamp,a,b,b+step,a+step);
        if(n%2==0)m.beam(CamphorWood,a,a+step,.039,.044);
    }
    for(int i=0;i<32;i++){
        const double d=.306+.623*i;
        for(int j=-10;j<10;j+=2)m.beam(CherryWood,ring(j,d),ring(j+2,d),.042,.052);
    }
    for(int k:{-1,1}){
        m.box(CherryWood,{-L*.5,k*1.523,3.305},{L,.261,.105});
        for(int j=0;j<14;j++){
            if(j==(moon?0:13))continue;
            V v{-1.184-j*1.356,k*1.443,3.142};
            m.tube(CherryWood,v+V{0.,0.,.041},v+V{0.,0.,.113},.073,9);
            m.tube(Bronze,v,v+V{0.,0.,.043},.08,9);
            m.tube(DeckLamp,v-V{0.,0.,.036},v,.063,9);
        }
    }
}
void moon(Model& m,bool separate){
    for(int k:{-1,1})for(int j=0;j<4;j++){
        const double d=2.827+2.269*j;
        V c{-d,1.018*k,floor+.734};
        for(int n:{-1,1}){
            V seat=c+V{.669*n,0.,-.275};
            chair(m,seat,n==1?pi:0.,j%2==0?PlumWeave:CharcoalWeave);
        }
        m.box(CherryWood,c-V{0.,0.,.046},{.717,.908,.079});
        m.box(CamphorWood,c,{.738,.921,.019});
        m.tube(CherryWood,c-V{0,0,.746},c-V{0,0,.069},.085,10);
        m.tube(Bronze,c-V{0,0,.731},c-V{0,0,.709},.271,12);
        light(m,c+V{0,.328*k,.009});
        m.box(Linen,c+V{0.,-.124*k,.013},{.566,.406,.011});
        for(int n:{-1,1}){
            V v=c+V{n*.195,-.121*k,.02};
            m.tube(Enamel,v,v+V{0.,0.,.011},.074,9);
            m.tube(Enamel,v+V{0.,0.,.011},v+V{0.,0.,.091},.046,9);
            m.tube(Tea,v+V{0.,0.,.091},v+V{0.,0.,.092},.039,9);
        }
    }
    const V keys{-keyboard,center,keyHeight};
    uprightPiano(m,keys,keyPitch,separate,CherryWood);
    V lamp=keys+V{-.238,-.468,.35};
    light(m,lamp,.108);
    m.box(CherryWood,{-14.671,-.784,1.697},{4.011,1.446,.963});
    m.box(CamphorWood,{-14.66,-.729,2.187},{4.165,1.599,.058});
    for(int j=0;j<4;j++){
        V c{-13.439-.821*j,.425,1.948};
        m.tube(Bronze,c-V{0,0,.75},c,.052,9);
        m.tube(Bronze,c-V{0,0,.749},c-V{0,0,.71},.218,12);
        m.tube(PlumWeave,c-V{0,0,.036},c+V{0,0,.035},.233,18);
    }
    light(m,{-13.122,-.718,2.212});
    divider(m,17.89,1);
}
void salon(Model& m){
    divider(m,3.914,1);
    divider(m,12.513,1);
    divider(m,16.814,1);
    for(int k:{-1,1}){
        const Surface cloth=k==1?CharcoalWeave:PlumWeave;
        m.box(CherryWood,{-8.276,1.117*k,1.397},{7.614,.802,.314});
        for(int j=0;j<8;j++){
            V c{-5.001-.935*j,1.094*k,1.676};
            upholster(m,cloth,c,{.455,.339,.089},{.053,.086,.051},false);
            upholster(m,cloth,c+V{0.,k*.335,.237},{.463,.091,.309},{.072,.069,.119},false);
            if(j%2==0)upholster(m,GoldWeave,c+V{.275,k*.113,.284},{.136,.107,.174},{.091,.081,.113},false);
        }
        for(int j=-2;j<=2;j++){
            V a{-8.283+j*1.882,k*.763,1.687};
            m.beam(CherryWood,a,a+V{0,k*.559,.62},.045,.064);
            m.box(CamphorWood,a+V{0,k*.338,.195},{.095,.724,.042});
        }
    }
    for(double d:{5.397,8.34,11.122}){
        m.box(CamphorWood,{-d,0.,1.691},{1.426,.504,.068});
        m.box(CherryWood,{-d,0.,1.637},{1.392,.476,.063});
        for(int j:{-1,1})for(int k:{-1,1})
            m.box(CherryWood,{-d+j*.591,.176*k,1.4},{.068,.063,.414});
        light(m,{-d+.515,0.,1.724});
        ceramic(m,{-d-.419,.069,1.726});
    }
    // Raised tea room. Woven tatami borders lead the eye to the
    // brazier, the kettle and the alcove opposite the paper screens.
    m.box(CamphorWood,{-14.647,-.392,1.344},{4.191,2.372,.299});
    m.box(SandWeave,{-14.632,-.393,1.491},{4.084,2.315,.051});
    for(int j=-1;j<=1;j++)
        m.box(RiverWeave,{-14.661,-.394+j*.957,1.52},{4.08,.056,.013});
    for(int j:{-1,1}){
        m.box(CherryWood,{-14.741,j*.682-.441,1.671},{1.806,.316,.04});
        m.box(CamphorWood,{-14.741,j*.682-.441,1.579},{1.71,.22,.161});
        for(double x:{-14.321,-15.12})ceramic(m,{x,j*.682-.441,1.691},.084);
        V tray{-14.727,j*.682-.441,1.694};
        m.box(Body,tray,{.426,.181,.018});
        for(int n:{-1,1}){
            V cake=tray+V{n*.112,0.,.016};
            m.tube(Enamel,cake-V{0.,0.,.009},cake,.073,14);
            for(int q=0;q<5;q++){
                V c=cake+V{.024*std::cos(2*pi*q/5),.024*std::sin(2*pi*q/5),.018};
                upholster(m,j>0?Linen:Carmine,c,{.026,.025,.021},{.019,.019,.018},false);
            }
            m.tube(CamphorWood,cake,cake+V{0.,0.,.041},.012,9);
        }
        upholster(m,MossFabric,{-14.744+j*1.414,-.466,1.574},{.324,.298,.069},{.079,.083,.054},false);
    }
    const V c{-14.77,-.487,1.557};
    m.box(CherryWood,c,{.591,.634,.079});
    m.box(Seal,c+V{0,0,.037},{.518,.56,.022});
    m.tube(Iron,c+V{0,0,.038},c+V{0,0,.239},.189,18);
    m.tube(BoilerBlack,c+V{0,0,.068},c+V{0,0,.199},.214,20);
    m.tube(Bronze,c+V{0,0,.233},c+V{0,0,.267},.169,18);
    m.tube(CherryWood,c+V{0,0,.259},c+V{0,0,.31},.037,12);
    auto bow=[&](int j){return c+V{0.,.216*std::cos(pi*j/16),.163+.3*std::sin(pi*j/16)};};
    for(int j=0;j<16;j++)m.tube(BoilerBlack,bow(j),bow(j+1),.017,8);
    m.box(Linen,{-14.63,.727,2.491},{4.191,.028,2.012});
    for(int j=-17;j<=17;j++)m.box(CherryWood,{-14.64+j*.121,.701,2.476},{.016,.049,1.989});
    for(int j=-7;j<=7;j++)m.box(CherryWood,{-14.64,.714,2.476+j*.127},{4.19,.045,.023});
    m.box(CherryWood,{-16.68,-.386,2.46},{.285,2.356,2.056});
    m.box(Linen,{-16.522,-.47,2.601},{.031,.668,1.441});
    compass(m,{-16.491,-.47,2.756},{1.,0.,0.},.204);
}
void gallery(Model& m){
    divider(m,12.181,1);divider(m,17.873,1);
    for(int k:{-1,1}){
        V counter{-10.309,k*1.146,1.657};
        m.box(CherryWood,counter,{3.307,.659,.897});
        m.box(CamphorWood,counter+V{0,-.044*k,.455},{3.349,.757,.055});
        for(int j=0;j<3;j++){
            V c=counter+V{(j-1)*1.046,0.,.518};
            m.box(Body,c,{.973,.633,.099});
            for(int i=-1;i<=1;i++)ceramic(m,c+V{i*.256,.021,.045},.081,Enamel);
            m.box(Glazing,c+V{0,0,.317},{.931,.606,.009});
            for(int u:{-1,1}){
                m.box(Stripe,c+V{0,u*.308,.319},{.946,.012,.016});
                for(int v:{-1,1})m.box(Bronze,c+V{v*.469,u*.304,.163},{.013,.018,.31});
            }
        }
    }
    // A display cabinet of ceramics, then a counter with three stools.
    m.box(CherryWood,{-12.002,-.38,2.307},{.301,2.281,2.213});
    for(int j=0;j<3;j++){
        V a{-11.829,-.38,1.648+.554*j};
        m.box(Body,a,{.079,2.084,.537});
        m.box(CamphorWood,a+V{.163,0.,-.227},{.436,2.196,.042});
        for(int n=-1;n<=1;n++){
            m.box(CherryWood,a+V{.155,n*.651+.312,0.},{.366,.04,.571});
            ceramic(m,a+V{.208,n*.648,-.203},j==1?.138:.112,Enamel);
        }
        m.box(DeckLamp,a+V{.216,0.,.218},{.036,2.04,.029});
    }
    m.box(CherryWood,{-15.073,-1.061,1.723},{4.829,.949,1.021});
    m.box(CamphorWood,{-15.092,-1.007,2.228},{4.861,1.091,.083});
    for(int j=-1;j<=1;j++){
        V chair{-15.04-.901*j,-.111,1.944};
        m.tube(Bronze,chair-V{0,0,.744},chair,.071);
        m.tube(CherryWood,chair,chair+V{0,0,.081},.282,20);
        m.tube(PlumWeave,chair+V{0,0,.072},chair+V{0,0,.133},.267,20);
        ceramic(m,chair+V{0.,-.712,.327});
    }
    for(int j:{-1,1})light(m,{-15.07+j*1.828,-.787,2.269},.124);
}
}

void rooms(Model& m,Plan p,Seating* seats,bool separate){
    const double length=p.end()-.102;
    m.box(p.saloon()?CocoaWeave:CharcoalWeave,{-p.end()*.5,0.,floor-.019},{length,3.243,.038});
    vault(m,p);
    if(p.car==1)moon(m,separate);
    else if(p.car==2)salon(m);
    else{
        bedrooms(m,p,seats,separate);
        if(p.car==3)gallery(m);
    }
}
}
