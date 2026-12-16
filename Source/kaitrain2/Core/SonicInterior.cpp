#include "Sonic.h"
#include "NumberPlate.h"

namespace rail::sonic {
namespace {
constexpr double base=floor+.444;
constexpr V up{0,0,1};

// A hanging leather pad. Give the filled rectangles a rounded crown,
// puckers where the leather is gathered round the back, and shallow
// horizontal valleys running into the seams across the lumbar support.
void cushion(Model& m,Surface leather,V center,V half,int folds){
    auto face=[&](double a,double b){
        const double u=std::sin(a*pi*.5),v=std::sin(b*pi*.5);
        const double falloff=std::max(0.,(1.-u*u)*(1.-v*v));
        const double edge=std::pow(std::abs(u),3.);
        const double ripple=std::sin(18.*v+3.5*u)+std::sin(10.*u+2.*v)+.72*std::cos(9.*v-4.*u);
        double sink=0.;
        for(int i=1;i<=folds;i++){
            double gap=v-std::lerp(-1.,1.,double(i)/(folds+1))+.065*(1.-u*u);
            sink+=.019*std::exp(-gap*gap*117.);
        }
        return center+V{half.x*(.412+.65*std::pow(falloff,.285))+.0037*ripple*(.3+edge)-sink,
                        half.y*u*(1.-.084*std::pow(v,6)),half.z*v*(1.-.087*edge)};
    };
    auto n=[&](double u,double v){
        V a=face(std::min(1.,u+.018),v)-face(std::max(-1.,u-.018),v);
        V b=face(u,std::min(1.,v+.018))-face(u,std::max(-1.,v-.018));
        return a.cross(b).unit();
    };
    constexpr int across=12;
    const int rows=folds?18:10;
    for(int i=0;i<across;i++)for(int j=0;j<rows;j++){
        const double a=i*2./across-1.,b=(i+1)*2./across-1.,c=j*2./rows-1.,d=(j+1)*2./rows-1.;
        m.smooth(leather,face(a,c),face(b,c),face(b,d),face(a,d),n(a,c),n(b,c),n(b,d),n(a,d));
    }
    // The edge piping overlaps the leather return behind it.
    upholster(m,leather,center-V{half.x*.161,0,0},{half.x*.62,half.y+.001,half.z+.002},
              {half.x*.45,.034,.037},false);
    auto seam=[&](double u,double v,double x,double y){
        auto back=[&](V p){p.x=center.x+.006;return p;};
        m.quad(leather,face(u,v),face(x,y),back(face(x,y)),back(face(u,v)));
    };
    for(int i=0;i<across;i++){
        double a=i*2./across-1.,b=(i+1)*2./across-1.;
        for(double k:{-1.,1.})seam(a,k,b,k);
    }
    for(int j=0;j<rows;j++){
        double a=j*2./rows-1.,b=(j+1)*2./rows-1.;
        for(double k:{-1.,1.})seam(k,a,k,b);
    }
}

void divider(Model& m,Plan p,double x,bool front,bool glass=false){
    const Surface side=p.car==2?CabSlate:Plaster;
    const double a=front?-1.:1.;
    if(glass){
        // The view through the driver's partition runs between these
        // two stanchions. The web viewer can frost the middle pane.
        m.box(Stripe,{x,0,3.111},{.064,3.097,.318});
        m.box(CabSlate,{x,0,1.274},{.062,3.132,.277});
        for(int k:{-1,1}){
            m.box(Seal,{x,k*1.356,2.156},{.085,.424,1.779});
            m.box(Silver,{x,k*1.152,2.149},{.086,.024,1.678});
        }
        for(double y:{-.529,.411})m.box(Seal,{x,y,2.149},{.07,.047,1.731});
        m.tube(Silver,{x+a*.061,.361,1.716},{x+a*.061,.361,2.286},.015);
        return;
    }
    for(int k:{-1,1}){
        m.box(side,{x,k*.987,2.172},{.054,1.104,2.058});
        m.box(Seal,{x,k*.424,2.102},{.075,.021,1.926});
        m.box(CamphorWood,{x+a*.034,k*1.32,2.13},{.024,.417,1.954});
    }
    m.box(Plaster,{x,0,1.593},{.051,.841,.888});
    m.box(Seal,{x,0,2.842},{.093,.841,.241});
    m.box(Rubber,{x,0,2.963},{.129,1.733,.257});
    m.box(CabBlue,{x+a*.066,0,2.963},{.024,1.643,.202});
    for(double y:{-.378,.378})m.box(Seal,{x,y,2.389},{.056,.075,.721});
    numberPlate(m,{x+a*.084,-.641*a,2.962},{a,0,0},{0,a,0},std::to_string(p.car+1),.118,Light,CabBlue,false);
    numberPlate(m,{x+a*.084,.157*a,2.962},{a,0,0},{0,a,0},"885",.102,Yellow,CabBlue,false);
}

void boards(Model& m,Plan p,Room room){
    // Checkerboard in the small Green compartment, staggered lengths
    // of cherry and darker wood between the ordinary seat pedestals.
    const double a=room.front,b=room.back();
    const int n=room.green?24:room.rows*7;
    const double w=(b-a)/n;
    for(int i=0;i<n;i++){
        double x=-a-(.5+i)*w;
        if(room.green){
            m.box(CamphorWood,{x,0,floor+.002},{w-.001,3.078,.005});
            if(i%2==0)for(int j=-3;j<=3;j++)
                m.box(PersimmonWood,{x,.437*j,floor+.006},{.125,.139,.007});
        }else{
            m.box(i%2==0?PersimmonWood:CherryWood,{x,0,floor+.002},{w-.001,3.083,.005});
            const double length=.605+.016*((i*5)%3);
            m.box(i%2==0?CamphorWood:PersimmonWood,{x,0,floor+.006},{w-.001,length,.006});
        }
    }
    const Surface color=p.car==2?CabBlue:Plaster;
    for(int k:{-1,1}){
        for(int i=0;i<room.rows;i++){
            const double x=-room.row(i),width=room.pitch();
            V c{x,k*1.114,2.994};
            auto curl=[&](int j,double d){
                const double t=std::lerp(-1.433,1.147,j/12.);
                return c+V{d,-k*.293*std::cos(t),.252*std::sin(t)};
            };
            // Closed, rounded overhead bins with a flush recessed latch.
            for(int j=0;j<12;j++){
                double d=width*.5-.003;
                m.quad(color,curl(j,d),curl(j,-d),curl(j+1,-d),curl(j+1,d));
            }
            m.box(color,c+V{0,k*.208,-.215},{width-.004,.349,.061});
            m.box(CabBlue,{x,k*.847,2.851},{.107,.044,.058});
            m.box(Silver,{x,k*.824,2.842},{.08,.013,.012});
            m.box(DeckLamp,{x,k*1.345,2.728},{width-.043,.092,.014});
            if(!room.green || k>0)m.box(Iron,{x,k*1.282,1.752},{width-.015,.159,.025});
            if(!room.green || k>0)m.box(CamphorWood,{x,k*1.305,1.784},{width-.005,.237,.048});
            else m.box(CamphorWood,{x,k*1.449,1.784},{width-.005,.112,.048});
        }
        m.box(StripLamp,{-(a+b)*.5,k*.696,3.103},{b-a,.109,.039});
        m.box(Seal,{-(a+b)*.5,k*.789,3.129},{b-a,.027,.048});
        for(int j=0;j<5;j++)m.box(Alloy,{-(a+b)*.5,k*(.594-.019*j),3.128},{b-a,.009,.015});
    }
}

void waitingRoom(Model& m,Plan p,double a,double b){
    // Shared wall bench and reading sconces in the end lobby.
    const double x=-(a+b)*.5,h=(b-a)*.5;
    m.box(CherryWood,{x,1.438,2.172},{h*2,.146,2.046});
    for(int i=-6;i<=6;i++)m.box(PersimmonWood,{x+i*h/6.5,1.36,2.193},{.01,.021,1.997});
    m.box(PersimmonWood,{x,1.18,1.427},{h*2,.556,.554});
    upholster(m,PlumWeave,{x,1.111,1.606},{h-.01,.297,.067},{.069,.072,.05},false);
    m.box(PersimmonWood,{x,1.111,1.532},{h*2,.573,.07});
    for(int i=0;i<(p.car==2?3:2);i++){
        V c{x+(i-(p.car==2?1.:.5))*.792,1.34,2.547};
        m.box(Copper,c,{.148,.107,.328});
        m.tube(DeckLamp,c+V{0,-.124,-.068},c+V{0,-.124,.099},.113,17);
        m.tube(Bronze,c+V{0,-.124,-.088},c+V{0,-.124,-.067},.089,14);
    }
    m.box(Plaster,{x,-1.448,2.122},{h*2,.094,2.001});
    for(int i:{-1,1}){
        V c{x+h*.465*i,-1.376,2.232};
        m.box(Silver,c,{.719,.093,.875});
        m.box(Linen,c+V{0,.054,0},{.681,.018,.839});
        m.box(Paint,c+V{0,.069,0},{.53,.018,.347});
        m.box(Timber,c+V{0,.081,.131},{.53,.018,.103});
    }
}
}

Model chair(bool green){
    Model seat,back;
    const Surface leather=green?PlumWeave:CocoaWeave;
    const double half=green?.287:.243;
    upholster(seat,CharcoalWeave,{.043,0,-.077},{.257,half,.077},{.069,.049,.05},false);
    upholster(seat,leather,{.065,0,-.021},{.242,half,.061},{.072,.045,.047},false);
    cushion(back,leather,{.006,0,.252},{.106,half,.221},green?3:2);
    cushion(back,leather,{.026,0,.628},{.147,half-.012,.147},0);
    seat.box(Seal,{-.099,0,-.131},{.261,.333,.097});
    for(int k:{-1,1}){
        const double q=k*(half+(green?.042:.021));
        seat.beam(Seal,{-.211,q,-.055},{-.145,q,.223},.029,.038);
        seat.beam(Seal,{-.211,q,-.055},{.211,q,.147},.025,.038);
        upholster(seat,leather,{.017,q,.208},{.214,.031,.031},{.044,.024,.023},false);
        seat.tube(Alloy,{-.098,q,.125},{-.098,q+k*.021,.125},.037,9);
    }
    // Handle, ticket slit and mesh magazine pocket face the next row.
    back.tube(Seal,{-.136,.174,.603},{-.136,.119,.709},.031,9);
    back.box(Copper,{-.098,0,.657},{.023,.091,.047});
    back.box(Seal,{-.104,0,.647},{.029,.082,.009});
    back.box(Seal,{-.094,0,.189},{.037,.401,.213});
    back.box(Body,{-.116,.013,.224},{.012,.213,.237});
    back.box(Carmine,{-.128,.013,.321},{.012,.207,.031});
    back.box(CabMist,{-.128,.013,.217},{.012,.174,.115});
    for(int j=-5;j<=5;j++)back.box(Iron,{-.143,j*.036,.184},{.008,.007,.205});
    for(int j=-2;j<=2;j++)back.box(Iron,{-.148,0,.184+j*.037},{.007,.409,.007});
    const double angle=green?.205:.17;
    seat.mount(back,{{-.154,0,0},{std::cos(angle),0,std::sin(angle)},{0,1,0},{-std::sin(angle),0,std::cos(angle)}});
    return seat;
}

void interior(Model& m,Plan p,Seating* seats,bool separate){
    const double len=p.cab()?21.4:20.,from=p.cab()?partition:0.;
    const double center=-(len+from)*.5;
    m.box(Plaster,{center,0,3.185},{len-from,3.074,.109});
    m.box(PersimmonWood,{center,0,floor-.042},{len-from,3.082,.084});
    if(p.cab())divider(m,p,-partition,true,true);
    if(!p.car)divider(m,p,-premium.back()-.054,false);
    if(!p.rear())divider(m,p,-p.ordinary().front+.051,true);
    divider(m,p,-p.ordinary().back()-.042,false);
    if(p.car==2 || p.car==4)waitingRoom(m,p,.133,2.801);
    if(p.car==1 || p.car==3 || p.rear()){
        const double a=p.car==1?5.878:p.rear()?19.967:1.257;
        m.box(Plaster,{-a,.997,2.109},{p.car==1?3.216:2.193,1.009,1.916});
        m.box(CherryWood,{-a,.475,2.129},{.876,.047,1.93});
        m.box(Silver,{-a+.241,.443,2.153},{.192,.016,.046});
    }
    const double sign=p.rear()?-1.:1.;
    auto furnish=[&](Room room){
        boards(m,p,room);
        const Model fixed=separate?Model{}:chair(room.green);
        for(int i=0;i<room.rows;i++)for(int j=0;j<room.across();j++){
            if(p.missing(i,j))continue;
            V q{-room.row(i),p.y(room,j),base};
            if(seats)seats->push_back({q,p.rear()?-pi:0.});
            if(!separate)m.mount(fixed,{q,{sign,0,0},{0,sign,0}});
            m.tube(Seal,q-up*.436,q-up*.126,.091,11);
            m.box(Iron,q-up*.411,{.303,.307,.046});
            if(room.green && j<2){
                const double y=j==0?-1.397:.769;
                m.tube(Alloy,{q.x+.32,y,1.167},{q.x+.32,y,1.855},.038,14);
                m.box(CamphorWood,{q.x+.32,y,1.851},{.437,.127,.029});
            }
        }
    };
    if(!p.car)furnish(premium);
    furnish(p.ordinary());
}
}
