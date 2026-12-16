#include "Swallow.h"
#include "CoachWindow.h"
#include "Janney.h"
#include "NumberPlate.h"

namespace rail::swallow {
namespace {
// Four pairs of high-backed single seats, then six facing places.
void seat(Model& m,double d,int k,Seating* seats){
    auto p=[&](double dx,double u,double z){return V{-d+dx,k*(.787+u),z};};
    m.box(PersimmonWood,p(0,0,1.383),{.337,.454,.364});
    m.tube(Bronze,p(0,0,1.207),p(0,0,1.246),.246,16);
    upholster(m,PlumWeave,p(.038,0,1.586),{.272,.31,.098},{.08,.059,.056});
    m.beam(PersimmonWood,p(-.212,0,1.576),p(-.379,0,2.442),.592,.096);
    for(int j=0;j<3;j++){
        V a=p(-.144-.051*j,0,1.757+j*.262);
        upholster(m,PlumWeave,a,{.114,.282,.152},{.067,.063,.052},false);
        for(double y:{-.146,.146})m.tube(GoldWeave,a+V{.11,y,0},a+V{.119,y,0},.013,8);
    }
    upholster(m,Linen,p(-.255,0,2.378),{.121,.22,.133},{.066,.057,.049},false);
    m.box(Stripe,p(-.136,0,2.396),{.008,.076,.026});
    for(double u:{-.325,.325}){
        m.box(CherryWood,p(0,u,1.661),{.379,.073,.309});
        m.box(Stripe,p(.183,u,1.686),{.043,.049,.287});
        m.box(PersimmonWood,p(-.003,u,1.796),{.532,.112,.189});
        upholster(m,PlumWeave,p(.017,u,1.901),{.283,.068,.061},{.046,.032,.041},false);
    }
    if(seats)seats->push_back({p(.042,0,1.684),0.});
}
void boxSeat(Model& m,int k,int dir,Seating* seats){
    double width=k<0?.868:.539;
    double x=-10.335-dir*.658;
    V c{x,k*(1.204-width*.5),1.614};
    m.box(PersimmonWood,c-up*.208,{.492,width,.381});
    m.box(PersimmonWood,c+V{-.268*dir,0,.233},{.078,width,.817});
    upholster(m,PlumWeave,c,{.237,width*.5-.021,.084},{.051,.049,.062});
    upholster(m,PlumWeave,c+V{-.171*dir,0,.401},{.123,width*.5-.017,.31},{.083,.051,.058},false);
    V a=c+V{0,-k*width*.481,.173};
    m.box(CherryWood,a,{.493,.063,.188});
    m.box(Bronze,a+up*.098,{.488,.059,.021});
    int count=k<0?2:1;
    if(seats)for(int j=0;j<count;j++)seats->push_back({c+V{.018*dir,(j-.5*(count-1))*.412,.084},dir>0?0.:pi});
}
void club(Model& m,double d,int k){
    auto f=[&](double x,double y,double z){return V{-d+x,k*(.862+y),z};};
    for(double x:{-.242,.242})for(double y:{-.181,.181})
        m.beam(PersimmonWood,f(x,y,1.612),f(x*1.043,y*1.114,1.213),.053,.053);
    m.box(PersimmonWood,f(0,0,1.516),{.583,.527,.072});
    auto cloth=k==1?GoldWeave:PlumWeave;
    upholster(m,cloth,f(0,-.021,1.621),{.318,.262,.093},{.069,.077,.041});
    upholster(m,cloth,f(0,.229,1.971),{.315,.099,.375},{.083,.052,.094});
    m.box(PersimmonWood,f(0,.294,1.974),{.487,.089,.674});
    for(int i:{-1,1}){
        double x=i*.316;
        m.beam(PersimmonWood,f(x,.194,2.136),f(x,-.196,1.558),.071,.058);
        m.tube(Bronze,f(x,-.249,1.475),f(x,-.249,1.871),.022,10);
        upholster(m,CherryWood,f(x,.021,1.89),{.059,.343,.041},{.031,.049,.027},false);
    }
}
void lamp(Model& m,V c,bool wall){
    if(wall){
        m.tube(Stripe,c,c+up*.239,.023,10);
        m.tube(Bronze,c-up*.019,c+up*.033,.081,12);
    }else m.tube(Stripe,c+up*.192,c+up*.361,.026,12);
    for(int i=0;i<6;i++){
        double angle=pi*i/3.;
        auto p=[&](double a,double z,double radius){
            return c+V{radius*std::cos(a),radius*std::sin(a),z};
        };
        double next=angle+pi/3;
        double radius=wall?.126:.216;
        m.quad(Linen,p(angle,.249,radius),p(next,.249,radius),p(next,.048,radius*1.392),p(angle,.048,radius*1.392));
        m.tube(Bronze,p(angle,.249,radius),p(angle,.048,radius*1.392),.007,6);
    }
    m.tube(StripLamp,c+up*.038,c+up*.064,wall?.121:.196,14);
}
}

void salon(Model& m,Seating* seats){
    m.box(Carpet,{-9.998,0,floor+.008},{15.68,2.512,.016});
    for(int k:{-1,1}){
        m.box(PersimmonWood,{-2.023,k*.857,2.234},{.087,.851,2.067});
        m.box(PersimmonWood,{-3.241,k*.889,1.666},{1.983,.718,.905});
        m.box(CherryWood,{-3.202,k*.879,2.128},{2.071,.775,.081});
        m.box(Bronze,{-3.202,k*.491,2.098},{2.083,.024,.033});
        for(int i=0;i<5;i++)m.tube(Linen,{-2.519-.247*i,k*.811,2.175},{-2.519-.247*i,k*.811,2.304},.053,10);
        for(int i=0;i<4;i++)seat(m,4.769+i*1.075,k,seats);
        for(int dir:{-1,1})boxSeat(m,k,dir,seats);
        V top{-10.335,k*(k<0?.838:.973),1.929};
        m.tube(Bronze,top-up*.726,top,.043,10);
        m.box(CherryWood,top,{.558,k<0?.747:.477,.06});
        for(double d:{8.433,12.193}){
            V o{-d,k*.921,2.139};
            m.box(PersimmonWood,o,{.081,.861,1.833});
            m.box(CherryWood,o,{.108,.684,1.569});
            m.box(Bronze,o+up*.711,{.126,.655,.018});
            m.box(PersimmonWood,o+up*.943,{.226,.874,.123});
            m.tube(Stripe,{-d,k*.481,1.229},{-d,k*.481,3.569},.054,12);
        }
        m.box(GoldWeave,{-6.673,k*.768,3.287},{8.741,.041,.163});
        m.box(PersimmonWood,{-6.673,k*.943,3.164},{8.812,.448,.088});
        m.box(Bronze,{-6.673,k*.708,3.17},{8.839,.024,.033});
        for(int j=0;j<5;j++)club(m,12.898+j*.998,k);
        for(double d:{13.399,15.394,16.407}){
            V c{-d,k*.89,1.838};
            m.tube(Bronze,c-up*.622,c,.037,11);
            m.tube(CherryWood,c,c+up*.059,.267,21);
            m.tube(Bronze,c,c+up*.023,.271,21);
            if(d<16.)lamp(m,c+up*.064,true);
        }
        m.box(PersimmonWood,{-9.815,k*1.211,3.118},{15.844,.155,.258});
        m.box(Stripe,{-9.816,k*1.132,3.034},{15.845,.017,.017});
    }
    for(int i=0;i<5;i++)lamp(m,{-3.116-i*3.27,0,3.27},false);
    m.box(PersimmonWood,{-12.193,0,3.322},{.116,1.728,.419});
    for(int k:{-1,1})numberPlate(m,{-12.193+k*.062,0,3.275},{double(k),0,0},{0,double(k),0},
                                   "TSUBAME",.104,Stripe,Body);
}

Model deckDoor(){
    Model m;
    auto f=[](double y,double z){return V{-rear+.146,y,z};};
    for(double k:{-1.,1.}){
        m.box(PersimmonWood,f(k*.361,2.195),{.086,.072,1.99});
        m.box(Bronze,f(k*.339,2.425),{.092,.018,1.079});
    }
    m.box(PersimmonWood,f(0,1.523),{.074,.681,.641});
    m.box(CherryWood,f(0,1.527),{.096,.548,.431});
    m.box(PersimmonWood,f(0,3.047),{.084,.712,.234});
    heritage::inset(m,f(0,2.391)+V{.045,0,0},{0,1,0},{1,0,0},.649,1.116,.037,PersimmonWood,Bronze,Glazing,.042);
    m.box(Stripe,f(.362,2.067),{.131,.033,.269});
    return m;
}

void observation(Model& m,bool separate){
    if(!separate)m.mount(deckDoor(),{});
    auto at=[](double u,double z,double offset=0.){return V{-rear-offset,u,z};};
    V n{-1,0,0};
    m.box(Body,at(0,3.215),{.139,2.745,.233});
    m.box(PersimmonWood,at(0,3.282,-.141),{.094,2.653,.304});
    m.box(Body,{-19.422,0,3.326},{.108,2.756,.204});
    m.box(Body,{-19.413,0,1.148},{.156,2.738,.131});
    for(int j=0;j<18;j++)
        m.box(j%2?CherryWood:PersimmonWood,{-rear-.086-.081*j,0,1.218},{.078,2.614,.022});
    for(int k:{-1,1}){
        double y=k*.861;
        m.box(Body,at(y,1.551),{.113,.927,.737});
        m.box(Body,at(y,3.047),{.121,.926,.201});
        heritage::inset(m,at(y,2.425,.047),{0,-1,0},n,.774,1.083,.079,Body,Bronze,Glazing,.037);
        m.box(PersimmonWood,at(y,1.544,-.098),{.147,.908,.702});
        for(double dy:{-.43,.43}){
            m.box(Body,at(y+dy,2.204),{.146,.104,2.067});
            m.box(PersimmonWood,at(y+dy,2.172,-.108),{.087,.083,2.021});
        }
        for(double z:{1.987,2.407,2.781})
            m.box(Iron,at(.403*k,z,.069),{.044,.136,.057});
        for(double x:{-18.064,-18.901,-19.305}){
            V a{x,k*1.262,1.197};
            m.tube(Body,a,a+up*1.094,.043,9);
            m.tube(Bronze,a+up*.976,a+up*1.089,.049,9);
        }
        m.tube(Body,{-19.285,k*1.264,1.195},{-19.285,k*1.264,3.346},.057,12);
        for(double z:{1.475,1.616,1.759,1.919,2.064,2.204,2.287}){
            Surface rail=z>2.26?Bronze:Body;
            m.tube(rail,{-19.278,k*1.266,z},{-rear,k*1.266,z},z>2.26?.031:.02,9);
            m.tube(rail,{-19.278,k*1.266,z},{-19.278,0,z},z>2.26?.031:.02,9);
        }
        for(int j=0;j<4;j++)
            m.box(Iron,{-19.44,k*.871,.943+.051*j},{.21,.783+.034*j,.037});
        V c{-19.309,k*.773,1.759};
        m.tube(Body,c,c+n*.083,.157,22);
        m.tube(Iron,c+n*.077,c+n*.091,.122,18);
        m.tube(RedLight,c+n*.091,c+n*.108,.089,18);
        m.lamps.push_back({c+n*.108,.089,n});
    }
    headboard(m,{-19.415,0,1.775},true);
    knuckle(m,-span-.25,-1,true);
    trainPipe(m,-span,-1,-.533);
}
}
