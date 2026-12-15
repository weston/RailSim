#include "Rapid.h"
#include "NumberPlate.h"

namespace rail {
namespace {
// T1's broad silver upper back flares above the armrests. Under it,
// the patterned seat pan curves up into a matching lumbar pad.
void seatBack(Model& m){
    constexpr double z[]={-.075,.007,.104,.168,.185,.203,.226,.41,.531,.638,.711,.744,.753};
    constexpr double x[]={-.126,-.116,-.104,-.122,-.131,-.136,-.133,-.17,-.187,-.209,-.232,-.241,-.242};
    constexpr double width[]={.204,.225,.229,.225,.219,.219,.225,.218,.232,.251,.247,.227,.194};
    constexpr double depth[]={.044,.086,.092,.077,.063,.063,.074,.079,.074,.074,.065,.046,.011};
    constexpr int n=28;
    auto point=[&](int i,int j){
        const double a=j*2*pi/n;
        auto round=[](double u){return std::copysign(std::pow(std::abs(u),.521),u);};
        const double u=round(std::cos(a)),v=round(std::sin(a));
        const double wing=v*v*v*v*.074*std::clamp((i-6)*.29,0.,1.);
        return V{x[i]+depth[i]*u+wing,width[i]*v,z[i]};
    };
    auto normal=[&](int i,int j){
        auto upward=point(std::min(i+1,12),j)-point(std::max(i-1,0),j);
        return (point(i,j+1)-point(i,j-1)).cross(upward).unit();
    };
    for(int j=0;j<n;j++){
        for(int i=0;i<12;i++){
            m.smooth(i<4?PlumWeave:IvoryWeave,
                     point(i,j),point(i,j+1),point(i+1,j+1),point(i+1,j),
                     normal(i,j),normal(i,j+1),normal(i+1,j+1),normal(i+1,j));
        }
        for(int i:{0,12})
            m.triangle(i?IvoryWeave:PlumWeave,{x[i],0,z[i]},point(i,j+(!i)),point(i,j+bool(i)));
    }
    // White cloth draped over the top of the flared cushion.
    constexpr double px[]={-.305,-.303,-.279,-.218,-.169,-.146,-.111,-.099};
    constexpr double pz[]={.687,.719,.748,.764,.744,.687,.59,.526};
    auto cover=[&](int i,int j){
        const double f=j/5.;
        return V{px[i]+.017*f*f+.003*std::sin(12*f+i*.365),.144*f,
                 pz[i]+(i==7?.013*f*f+.004*std::cos(4*f):-.003*f*f)};
    };
    auto up=[&](int i,int j){
        return (cover(std::min(i+1,7),j)-cover(std::max(0,i-1),j)).cross(cover(i,j+1)-cover(i,j-1)).unit();
    };
    for(int j=-5;j<5;j++){
        for(int i=0;i<7;i++)m.smooth(Linen,cover(i,j),cover(i+1,j),cover(i+1,j+1),cover(i,j+1),
                                     up(i,j),up(i+1,j),up(i+1,j+1),up(i,j+1));
        if(j%2==0)continue;
        auto a=cover(7,j),b=cover(7,j+1);
        for(int k:{-1,1})m.beam(Silver,(a+b)*.5+V{.001,0,.013},(k>0?a:b)+V{.001,0,.026},.002,.002);
    }
}

void tray(Model& m){
    // Round latch, two hinge pins and a three-sided leaflet pocket.
    Model panel;
    upholster(panel,Shell,{0,0,0},{.019,.194,.134},{.006,.029,.024},false);
    panel.box(Console,{-.021,0,.142},{.018,.096,.037});
    panel.tube(Alloy,{-.035,0,.148},{-.012,0,.148},.027,9);
    panel.box(Shell,{-.046,0,.126},{.016,.024,.064});
    panel.box(CabGreen,{-.021,0,.043},{.005,.176,.067});
    for(int i=0;i<3;i++)panel.box(Shell,{-.024,0,.064-.019*i},{.003,.106-.009*i,.006});
    for(int k:{-1,1}){
        panel.box(Alloy,{.003,k*.201,-.139},{.029,.019,.232});
        panel.tube(Console,{.001,k*.194,-.119},{.001,k*.217,-.119},.013,9);
    }
    panel.box(Iron,{.008,0,-.273},{.031,.414,.169});
    panel.box(Seal,{-.013,0,-.197},{.034,.403,.018});
    panel.box(Linen,{-.006,0,-.164},{.006,.248,.067});
    panel.box(Paint,{-.01,0,-.151},{.004,.23,.012});
    constexpr double angle=.177;
    m.mount(panel,{{-.254,0,.372},{std::cos(angle),0,std::sin(angle)},{0,1,0},{-std::sin(angle),0,std::cos(angle)}});
}

void ticketReaders(Model& m,double x,double roof,int k){
    // Each pair has separate overhead readers and indicator lenses.
    double y=rapidPivot*k;
    m.box(Plaster,{x,y,roof-.019},{.276,.461,.052});
    for(int s:{-1,1}){
        double middle=y+s*.116;
        m.box(Console,{x,middle,roof-.049},{.178,.178,.021});
        m.box(CabGreen,{x,middle,roof-.065},{.13,.131,.018});
        m.box(Linen,{x,middle,roof-.075},{.019,.094,.005});
        m.box(Display,{x+.104,middle,roof-.056},{.021,.075,.014});
    }
}

struct Cabin {
    Model& m;
    Seating* seats;
    const Model* chair;
    void pair(double x,int side,double floor,double roof)const{
        double center=rapidPivot*side;
        m.box(Seal,{x,center,floor+.011},{.31,.361,.021});
        m.box(Iron,{x,center,floor+.158},{.218,.303,.306});
        m.tube(Alloy,{x,center,floor+.305},{x,center,floor+.339},.184,12);
        for(int k:{-1,1}){
            V position{x,center+k*.269,floor+.483};
            if(seats)seats->push_back({position,0.});
            if(chair)m.mount(*chair,{position});
        }
        ticketReaders(m,x,roof,side);
    }

    void deck(bool upstairs)const{
        const double floor=upstairs?greenUpper:greenLower;
        const double ceiling=upstairs?4.102:2.205;
        constexpr double run=10*rapidPitch;
        m.box(Carpet,{-10,0,floor-.041},{10.16,3.123,.082});
        m.box(Plaster,{-10,0,ceiling+.021},{run,1.24,.042});
        for(int k:{-1,1}){
            const double top=ceiling-(upstairs?.119:.043);
            m.box(Console,{-10,k*.914,floor+.003},{run,1.17,.006});
            m.box(Oak,{-10,k*.319,floor+.005},{run,.022,.008});
            m.box(Shell,{-10,k*.949,top},{run,.812,.077});
            m.box(Silver,{-10,k*.507,ceiling-.054},{run,.251,.111});
            m.box(Light,{-10,k*.507,ceiling-.106},{run,.195,.026});
            if(upstairs){
                m.beam(Linen,{-10,k*1.211,top-.036},{-10,k*1.448,top-.276},run,.059);
                m.box(Plaster,{-10,k*1.548,floor+.187},{run,.064,.366});
            }else m.box(Timber,{-10,k*1.489,floor+.207},{run,.047,.401});
            m.box(Silver,{-10,k*1.491,floor+.416},{run,.041,.032});
            for(int i=0;i<10;i++){
                double x=-10+(4.5-i)*rapidPitch;
                if(i)m.box(Alloy,{x+.5*rapidPitch,k*.507,ceiling-.06},{.026,.243,.133});
                if(!upstairs && i==9 && k==1){
                    m.box(Plaster,{x-.163,k*.979,floor+.374},{.859,1.091,.747});
                    m.box(Timber,{x-.163,k*.961,floor+.756},{.896,1.132,.028});
                }else pair(x,k,floor,top-.04);
            }
        }
        // Wood veneer either side of the communicating stairs.
        for(int d:{-1,1}){
            const double x=-10+d*5.016;
            const double y=d*(upstairs?-1.141:1.085);
            m.box(Timber,{x,y,floor+.851},{.025,.715,1.701});
            for(double offset:{-.188,.188})
                m.box(Seal,{x-.014*d,y+offset,floor+.851},{.004,.007,1.562});
        }
    }

    void end(int d,bool washroom)const{
        auto at=[&](double u,double y,double h){return V{-10+d*(10-u),y*d,h};};
        for(int k:{-1,1}){
            if(washroom){
                m.box(Timber,at(1.142,k*1.045,2.346),{2.054,1.057,2.131});
                m.box(Seal,at(1.174,k*.514,2.246),{.862,.034,1.901});
                m.box(Plaster,at(1.174,k*.492,2.232),{.815,.018,1.85});
                m.box(Silver,at(1.44,k*.475,2.143),{.038,.031,.246});
                numberPlate(m,at(1.161,k*.48,2.819),{0.,-double(k*d),0},{double(k*d),0,0},
                            k>0?"WC":"4",.117,Linen,Seal);
            }else{
                for(int i=0;i<2;i++)pair(at(.675+i*rapidPitch,0,0).x,k,1.27,3.253);
                m.box(Linen,at(1.16,k*1.253,3.197),{2.149,.534,.074});
                m.tube(Silver,at(.164,k*.979,3.232),at(2.21,k*.979,3.232),.022);
            }
        }
    }
};
}

Model rapidSeat(){
    Model m;
    m.box(Console,{.005,0,-.129},{.331,.531,.044});
    upholster(m,PlumWeave,{.021,0,-.05},{.244,.234,.063},{.059,.039,.045});
    seatBack(m);
    tray(m);
    for(int k:{-1,1}){
        const double y=k*.253;
        m.beam(Shell,{-.094,y,-.113},{-.126,y,.153},.028,.136);
        upholster(m,Console,{.024,y,.166},{.194,.016,.031},{.037,.009,.018},false);
        m.box(Seal,{.208,y,.163},{.031,.026,.039});
        for(int j:{-1,1})m.box(Silver,{.226,y+.005*j,.163},{.004,.003,.016});
    }
    return m;
}

void rapidCabin(Model& m,int car,Seating* seats,bool separateChairs){
    const auto chair=separateChairs?Model{}:rapidSeat();
    const Cabin salon{m,seats,separateChairs?nullptr:&chair};
    salon.end(1,false);
    salon.end(-1,car==3);
    salon.deck(true);
    salon.deck(false);
}
}
