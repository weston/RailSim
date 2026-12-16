#include "Umekoji.h"
#include "Bogie.h"
#include "Janney.h"
#include "NumberPlate.h"
#include "CoachWindow.h"

namespace rail::kyoto {
// Both end marks are cast reliefs. Five small brass stamens sit in
// a flower-shaped opening in the white medallion.
void blossom(Model& m,V c,int dir,double r){
    V n{double(dir),0,0},u{0,double(dir),0};
    auto disc=[&](Surface s,V p,double radius,double from,double to){
        m.tube(s,c+p+n*(r*from),c+p+n*(r*to),radius*r,30);
    };
    disc(Iron,{},1.03,-.131,.013);
    disc(Linen,{},1.,.012,.061);
    disc(Stripe,{},.931,.06,.082);
    disc(CabSlate,{},.889,.081,.099);
    for(int i=0;i<5;i++){
        double t=i*2*pi/5.;
        V d=(u*std::sin(t)+up*std::cos(t))*r;
        disc(Linen,d*.456,.349,.102,.143);
        disc(Body,d*.464,.243,.144,.151);
        m.beam(Stripe,c+n*(.161*r),c+n*(.161*r)+d*.495,.069*r,.069*r);
        disc(Stripe,d*.486,.108,.148,.199);
    }
    disc(Linen,{},.327,.142,.16);
    disc(Stripe,{},.182,.16,.223);
}
namespace {
constexpr double crown=4.583,clear=3.918;
double height(double y){return crown-(crown-eaves)*y*y/(half*half);}

void canopy(Model& m){
    // Enamelled transverse ribs below the arched steel roof, plus a
    // timber liner and two straight gutters. No window panes interrupt
    // the open sides of the two sightseeing cars.
    for(int j=0;j<14;j++){
        auto point=[](int i){
            double y=(i-7)*.2;
            return V{0,y,height(y)};
        };
        V p=point(j),q=point(j+1),a{.024,0,0},b{-body-.024,0,0};
        m.quad(Iron,p+a,q+a,q+b,p+b);
        p.z-=.081;q.z-=.081;
        m.quad(Plaster,p+b,q+b,q+a,p+a);
        for(int i=0;i<19;i++){
            V v{-body*i/18.,0,-.024};
            m.beam(Plaster,p+v,q+v,.071,.069);
        }
        for(int k:{-1,1}){
            V d{k<0?-body:0.,0,0};
            m.quad(Body,p+d+up*.081,q+d+up*.081,{d.x,q.y,clear-.121},{d.x,p.y,clear-.121});
        }
    }
    for(int k:{-1,1}){
        auto g=[&](double z){return V{-body*.5,k*1.333,z};};
        m.box(Plaster,g(4.11),{body,.086,.357});
        m.box(Body,g(4.097)+V{0,k*.039,0},{body,.047,.392});
        m.tube(Silver,{.029,k*1.393,4.303},{-body-.029,k*1.393,4.303},.019,9);
        m.box(Body,g(clear),{body,.172,.098});
    }
    for(int i=0;i<6;i++){
        V c{-.886-i*3.133,0,4.374};
        m.tube(Silver,c+up*.05,c+up*.173,.103,14);
        m.tube(Bronze,c,c+up*.066,.184,18);
        m.tube(StripLamp,c-up*.064,c,.164,18);
        m.tube(Linen,c-up*.083,c-up*.061,.122,16);
    }
}

void rail(Model& m,double a,double b,double y){
    double width=b-a;
    V r{-(a+b)*.5,y,rim+.314};
    const double halfSpan=width*.5-.075;
    for(int k:{-1,1}){
        V z=up*(k*.091),h{halfSpan,0,0};
        m.tube(Iron,r+z-h,r+z+h,.022,8);
        auto loop=[&](int i){
            const double t=i*pi/6.;
            return r+V{k*(halfSpan+.062*std::sin(t)),0,.091*std::cos(t)};
        };
        for(int i=0;i<6;i++)m.tube(Iron,loop(i),loop(i+1),.022,7);
        V end=r+V{halfSpan*.749*k,0,0};
        m.tube(Iron,end-up*.315,end+up*.088,.019,8);
    }
    if(width>1.3)m.tube(Iron,r-up*.319,r+up*.09,.019,7);
}
void post(Model& m,double d,int side){
    V c{-d,side*1.346,(rim+clear)*.5};
    m.box(Body,c,{.126,.098,clear-rim+.046});
    m.box(Body,c+V{0,-side*.051,0},{.084,.146,clear-rim+.031});
    // The rolled rain screen ties to the post in fair weather.
    for(int i=0;i<3;i++){
        V f=c+V{.027*(i-1),-side*(.139+(i%2)*.018),0};
        m.tube(i==1?Linen:CabMist,f-up*.897,f+up*.913,.022,6);
    }
    m.box(Iron,c+V{0,-side*.143,.027},{.114,.086,.058});
    for(int k:{-1,1})m.box(Body,c+up*(.951*k),{.168,.141,.082});
}
void panel(Model& m,double a,double b,int side){
    if(b-a<.04)return;
    V c{-.5*(a+b),side*1.356,(floor+rim)*.5};
    m.box(Body,c,{b-a,.082,rim-floor});
    m.box(CamphorWood,c+V{0,-side*.047,0},{b-a,.022,rim-floor-.051});
    m.box(Stripe,c+V{0,side*.043,.222},{b-a,.005,.078});
    m.box(Body,c+up*.349,{b-a,.108,.044});
    m.box(Seal,c-up*.342,{b-a,.081,.035});
}
void sides(Model& m,const Spec& s,int car,Doors* doors){
    const auto role=roleOf(s,car);
    panel(m,.051,body-.051,-1);
    double last=.051;
    for(int i=0;i<9;i++){
        const double d=-entryCenter(s,role,i,car);
        double a=d-.4,b=d+.4;
        panel(m,last,a,1);
        Model& gate=doors?(*doors)[i]:m;
        panel(gate,a+.011,b-.011,1);
        rail(gate,a+.025,b-.025,hingeY);
        V c{-d,hingeY,1.773};
        m.box(Silver,c+V{-.291,.057,0},{.114,.022,.148});
        m.box(Iron,c+V{-.291,.071,.019},{.079,.019,.057});
        m.box(Linen,c+V{-.291,-.065,-.012},{.083,.011,.099});
        for(double z:{floor+.037,rim-.064}){
            V h{-a-.007,hingeY,z};
            m.tube(Iron,h-up*.061,h+up*.062,.029,9);
        }
        last=b;
        if(i<bays(car)){
            rail(m,d-.847,d+.847,-1.352);
            post(m,d-.94,-1);
            post(m,d-.94,1);
        }
    }
    panel(m,last,body-.046,1);
    for(int k:{-1,1}){
        post(m,bays(car)*1.88+.29,k);
        V n{0,double(k),0},r{double(-k),0,0};
        m.box(Body,{-body*.5,1.355*k,1.189},{body,.091,.228});
        numberPlate(m,{-8.75,1.402*k,1.185},n,r,car==1?"OHATE 321-1":"OHATEFU 310-1",.112,Linen,Body,false);
        for(double d:{.37,body-.37}){
            numberPlate(m,{-d,1.396*k,4.111},n,r,car==1?"1":"2",.163,Body,Linen);
        }
    }
}

void end(Model& m,int car,int dir){
    const bool deck=car==2 && dir<0;
    const double d=dir>0?0.:body;
    V n{double(dir),0,0},r{0,double(dir),0};
    auto at=[&](double y,double z,double u=0.){return V{-d+dir*u,y,z};};
    m.box(Iron,at(0,1.108,-.023),{.161,2.784,.227});
    for(int k:{-1,1}){
        m.box(Body,at(k*1.325,2.674,-.067),{.141,.15,2.961});
        m.box(Body,at(k*1.242,1.608,-.053),{.145,.189,.756});
    }
    if(deck){
        // A narrow guard's cab on one side allows a view from the
        // full-height folding seats through the open railing.
        m.box(Body,at(.867,1.629,-.074),{.139,.853,.873});
        m.box(Body,at(.867,3.668,-.074),{.139,.853,.412});
        for(double y:{.477,1.246})m.box(Body,at(y,2.741,-.074),{.139,.104,1.56});
        heritage::inset(m,at(.865,2.752),r,n,.673,1.367,.049,Body,Seal,Glazing,.065);
        m.box(Body,at(.43,2.18,-.558),{1.112,.147,1.901});
        m.box(Body,at(.43,3.527,-.095),{.177,.147,1.196});
        m.box(Body,at(1.297,3.628,-.598),{1.156,.204,.519});
        m.box(Body,at(1.335,2.75,-1.116),{.144,.124,1.748});
        heritage::inset(m,at(1.385,2.716,-.632),{-1,0,0},{0,1,0},.819,1.303,.036,Body,Seal,Glazing,.044);
        m.tube(Iron,at(-1.34,2.504),at(.443,2.504),.039,11);
        m.tube(Iron,at(-1.34,1.27),at(.443,1.27),.039,11);
        for(int i=0;i<15;i++){
            double y=-1.253+i*.115;
            m.tube(Iron,at(y,1.259),at(y,2.504),.018,8);
        }
        blossom(m,at(-.434,1.908,.062),dir,.304);
        // A painted backing plate and two flat bars clamp the
        // removable tail disc to the end railings.
        V hub=at(-.434,1.908,-.029);
        m.tube(CabSlate,hub,hub+V{.018,0,0},.293,24);
        for(int k:{-1,1}){
            V bar=hub+V{.019,0,.127*k};
            m.box(Iron,bar,{.022,.746,.048});
            for(int t:{-1,1}){
                V nut=bar+V{.012,t*.349,0};
                m.tube(Bronze,nut,nut+V{.024,0,0},.017,6);
            }
        }
        numberPlate(m,hub+V{.022,0,0},{1,0,0},{0,1,0},"310-1",.079,Stripe,Body);
        m.tube(Iron,at(0,4.173,-.058),at(0,4.173,.172),.121,14);
        m.tube(CabMist,at(0,4.173,.174),at(0,4.173,.192),.098,16);
        for(int k:{-1,1}){
            V c=at(k*1.231,1.582,.061);
            m.tube(Iron,c-n*.072,c+n*.037,.092,14);
            m.tube(RedLight,c+n*.037,c+n*.059,.077,14);
            m.lamps.push_back({c+n*.059,.077,n});
        }
    }else{
        m.box(Body,at(0,1.657,-.053),{.122,2.686,.889});
        for(int j=-1;j<=1;j++){
            double y=.822*j;
            m.box(Body,at(y,3.744,-.069),{.141,.843,.312});
            for(int k:{-1,1})m.box(Body,at(y+.381*k,2.821,-.056),{.107,.081,1.746});
            heritage::inset(m,at(y,2.794),r,n,.684,1.544,.041,Body,Seal,Glazing,.066);
        }
        m.box(CamphorWood,at(0,1.598,-.146),{.065,2.614,.741});
        numberPlate(m,at(0,3.726,-.143),n*-1.,r*-1.,car==1?"OHATE 321-1":"OHATEFU 310-1",.097,Body,Plaster);
    }
    knuckle(m,-d+.25*dir,dir,deck);
}

void chassis(Model& m,Model& trucks,const Spec& s,int car){
    Car role=roleOf(s,car);
    auto ax=axles(s,role,car);
    for(int i:{0,2}){
        double d=.5*(ax[i]+ax[i+1]);
        truckFrame(trucks,s,role,d,.9,car);
        for(double k:{-1.,1.}){
            V c{d,k*1.057,.796};
            trucks.tube(Seal,c-up*.15,c+up*.131,.229,13);
            trucks.tube(Iron,c+up*.107,c+up*.151,.244,14);
            for(double x:{-.9,.9}){
                V b{d+x,k*1.087,.43};
                trucks.box(CabSlate,b,{.29,.151,.229});
                trucks.tube(Iron,b,b+V{0,k*.134,0},.131,11);
                trucks.tube(Seal,b+up*.112,b+up*.287,.101,9);
                for(int j=0;j<4;j++)
                    trucks.tube(Iron,b+up*(.111+.041*j),b+up*(.129+.041*j),.103,9);
            }
        }
    }
    m.box(Iron,{-body*.5,0,1.126},{body,2.702,.163});
    for(int i=0;i<18;i++){
        m.box(PersimmonWood,{-body*.5,(i-8.5)*.149,floor-.033},{body,.147,.066});
        m.box(Seal,{-.415-i*.979,0,1.027},{.103,2.616,.051});
    }
    for(int k:{-1,1}){
        double y=k*1.224;
        m.box(Iron,{-body*.5,y,.941},{body,.136,.304});
        m.box(Iron,{-body*.5,y,.782},{body,.197,.033});
        m.tube(CabSlate,{-.347,k*.535,.931},{-17.159,k*.535,.931},.051,9);
        V c{k>0?-7.779:-10.914,k*.982,.579};
        m.box(Iron,c,{1.743,.562,.747});
        for(int j=0;j<2;j++){
            V face=c+V{j*.844-.422,k*.294,.011};
            m.box(CabSlate,face,{.805,.028,.568});
            m.box(Iron,face+V{0,k*.024,0},{.733,.037,.5});
            m.box(Alloy,face+V{0,k*.047,.16},{.186,.023,.041});
        }
        V tank{k>0?-10.73:-6.323,k*.709,.612};
        m.tube(Iron,tank-V{.697,0,0},tank+V{.697,0,0},.281,13);
        for(int j:{-1,1}){
            V band=tank+V{.405*j,0,0};
            m.tube(Seal,band,band+V{.083,0,0},.299,13);
        }
    }
}
}

Frame swing(const Spec& s,int car,int i,double t){
    // Hinges stay on the car body. The .75 m gates open into the
    // side aisle, leaving the passenger platform clear.
    V pin{entryCenter(s,roleOf(s,car),i,car)+hingeOffset,hingeY,0};
    double a=pi*.5*t*t*(3.-2.*t);
    Frame f{{},{std::cos(a),std::sin(a),0},{-std::sin(a),std::cos(a),0}};
    f.origin=pin-f.point(pin);
    return f;
}

Model coach(const Spec& s,int car,Seating* seats,Model* trucks,Doors* doors,bool separate){
    Model m;
    canopy(m);
    chassis(m,trucks?*trucks:m,s,car);
    sides(m,s,car,doors);
    for(int k:{-1,1})end(m,car,k);
    interior(m,car,seats);
    if(!separate && car==2)for(int k:{-1,1})m.mount(tipSeat(k),{});
    return m;
}
}
