#include "Ginga.h"
#include "NumberPlate.h"

namespace rail::ginga {
namespace {
constexpr double chair=.512,outer=.782,rail=2.992;
// Some turned-back ends keep a half bay. Each fitted bench has its own
// pair of seats, transverse piping, wooden back and a shared aisle armrest.
void bench(Model& m,Seating* seats,double d,int k,int dir){
    auto p=[&](double dx,double y,double z){return V{-d+dir*(chair+dx),k*(outer+y),z};};
    m.box(PersimmonWood,p(.049,0,1.389),{.279,.69,.283});
    m.box(CherryWood,p(.031,0,1.521),{.482,.901,.088});
    m.box(PersimmonWood,p(.238,0,1.958),{.059,.922,.817});
    upholster(m,PlumWeave,p(-.039,0,1.609),{.228,.442,.075},{.054,.039,.038},false);
    upholster(m,PlumWeave,p(.146,0,1.815),{.082,.44,.177},{.053,.051,.061},false);
    m.box(GoldWeave,p(.143,0,2.046),{.148,.883,.151});
    upholster(m,PlumWeave,p(.153,0,2.218),{.075,.443,.133},{.053,.036,.061},false);
    m.box(CamphorWood,p(.197,0,2.354),{.149,.913,.037});
    m.box(CherryWood,p(.179,-.437,1.984),{.182,.051,.749});
    m.box(CherryWood,p(.068,-.443,1.783),{.394,.061,.087});
    upholster(m,CamphorWood,p(-.041,-.451,1.853),{.262,.042,.04},{.037,.023,.027},false);
    m.tube(Stripe,p(-.129,-.451,1.529),p(-.129,-.451,1.824),.016,8);
    m.box(Stripe,p(-.009,-.495,1.858),{.033,.009,.063});
    for(double y:{-.224,0.,.224}){
        m.box(PersimmonWood,p(.066,y,1.851),{.003,.004,.238});
        m.box(CherryWood,p(.078,y,2.218),{.004,.005,.161});
        m.box(CherryWood,p(.005,y,1.684),{.301,.004,.002});
    }
    for(double y:{-.216,.216}){
        auto c=p(0,y,1.685);
        if(seats)seats->push_back({c,dir<0?0.:pi});
        m.tube(PlumWeave,c,c+up*.007,.013,8);
        m.tube(PlumWeave,p(.069,y,2.193),p(.072,y,2.193),.013,7);
    }
}

void stainedGlass(Model& m,double d,int k){
    auto p=[&](double u,double z,double y=1.129){return V{u-d,y*k,rail+z};};
    constexpr int count=24;
    // Half-round rose window with lead channels above the parcel rack.
    auto arc=[&](int i,double t){
        double a=pi*i/count;
        return p(.524*t*std::cos(a),.283*t*std::sin(a));
    };
    constexpr Surface colors[]={Midori,VioletFabric,PlantGlass,StripLamp,Carmine,Copper};
    for(int j=0;j<count;j++){
        double a=j%2?.582:.333,b=j%2?.333:.582;
        m.triangle(j%4<2?Stripe:StripLamp,p(0,0),arc(j,a),arc(j+1,b));
        m.quad(colors[(j/2)%6],arc(j,a),arc(j+1,b),arc(j+1,.94),arc(j,.94));
        m.quad(PersimmonWood,arc(j,.94),arc(j+1,.94),arc(j+1,1),arc(j,1));
        m.beam(BoilerBlack,arc(j,a),arc(j+1,b),.012,.018);
        if(j%2==0)m.beam(BoilerBlack,arc(j,a),arc(j,.96),.014,.022);
    }
    m.box(PersimmonWood,p(0,.007),{1.134,.096,.042});
    m.box(Stripe,p(0,-.015,1.074),{1.127,.015,.013});
}

void fittings(Model& m,double d,int k,bool painted){
    auto p=[&](double u,double y,double z){return V{u-d,k*y,z};};
    // Slatted luggage rack, arch light, valance, two gathered curtains.
    for(int i=0;i<6;i++)m.tube(Iron,p(-.812,.839+.072*i,2.973),p(.812,.839+.072*i,2.973),.012,7);
    m.box(CamphorWood,p(0,.813,2.973),{1.586,.044,.057});
    m.box(PersimmonWood,p(0,1.218,2.949),{1.25,.109,.081});
    m.box(CherryWood,p(0,1.168,2.972),{1.313,.022,.021});
    for(double j:{-1.,1.}){
        double a=.543*j;
        m.tube(CherryWood,p(.701*j,.863,2.986),p(.701*j,1.166,3.195),.021,7);
        m.beam(Seal,p(.618*j,1.15,2.966),p(.664*j,1.243,2.875),.026,.045);
        for(int i=0;i<4;i++){
            double u=(i-1.5)*.043*j;
            auto c=p(a+.294*u,1.146,2.377);
            m.beam(Linen,p(a+u,1.178,2.913),c,.051,.058);
            m.beam(Linen,c,p(a+u*.741,1.159,2.148),.045,.053);
        }
        m.box(Stripe,p(a,1.136,2.379),{.119,.089,.061});
    }
    m.box(PersimmonWood,p(0,1.169,1.371),{.836,.184,.173});
    for(int i=0;i<14;i++)m.box(BoilerBlack,p(-.363+i*.055,1.071,1.382),{.036,.017,.084});
    m.box(CherryWood,p(0,1.137,2.035),{.437,.28,.052});
    m.box(CamphorWood,p(0,1.133,2.067),{.426,.275,.016});
    if(painted)stainedGlass(m,d,k);
}
void divider(Model& m,double d,int k,bool lamp){
    auto p=[&](double y,double z,double x=0.){return V{x-d,y*k,z};};
    m.tube(PersimmonWood,p(.392,2.332),p(.392,3.31),.021,9);
    m.tube(CherryWood,p(1.244,2.311),p(1.244,3.119),.018,9);
    for(double z:{2.578,2.994})
        m.tube(CherryWood,p(.392,z),p(1.246,z),.016,8);
    m.tube(CherryWood,p(.947,2.578),p(.947,3.285),.013,8);
    m.tube(CamphorWood,p(.016,3.292),p(.883,3.292),.022,9);
    auto arch=[&](int j){double a=j*pi/18.;return p(.713-.324*std::cos(a),2.958+.296*std::sin(a));};
    for(int i=0;i<14;i++)m.tube(CherryWood,arch(i),arch(i+1),.017,7);
    if(!lamp)return;
    V across{1,0,0},center=p(.536,2.825);
    m.tube(CherryWood,center-across*.031,center+across*.031,.156,22);
    m.tube(Stripe,center-across*.034,center+across*.034,.132,22);
    m.tube(Linen,center-across*.038,center+across*.038,.122,22);
    for(int j:{-1,1})for(int t=0;t<8;t++){
        const double a=t*pi/4.;
        V r{0,std::cos(a),std::sin(a)},q{0,-std::sin(a),std::cos(a)};
        V c=center+across*(j*.039);
        m.quad(Stripe,c+r*.012,c+r*.055+q*.019,c+r*.099,c+r*.055-q*.019);
    }
    m.box(CherryWood,p(1.213,2.773),{.147,.078,.194});
    m.box(StripLamp,p(1.164,2.783),{.126,.034,.116});
    m.box(Stripe,p(1.132,2.738),{.151,.036,.016});
}
}

void galleries(Model&,Plan);

void inhabit(Model& m,Plan plan,Seating* seats){
    const double len=plan.length();
    m.box(Carpet,{-len*.5,0,floor+.003},{len,.647,.009});
    for(double k:{-1.,1.}){
        m.box(CamphorWood,{-len*.5,k*.34,floor+.003},{len,.029,.013});
        m.box(CherryWood,{-len*.5,k*1.252,3.003},{len,.038,.114});
        m.box(CherryWood,{-len*.5,k*.871,3.304},{len,.057,.045});
    }
    for(int j=0;j<12;j++){
        const double d=1.028+1.582*j;
        if((plan.stars() && d<6.033) || (plan.shop() && d>17.611))continue;
        m.box(Iron,{-d,0,3.352},{.337,.376,.023});
        for(int a=-3;a<=3;a++)m.box(Seal,{-d+.037*a,0,3.335},{.018,.324,.017});
        for(double k:{-1.,1.}){
            m.box(CherryWood,{-d,k*.616,3.354},{1.584,.163,.069});
            m.box(StripLamp,{-d,k*.616,3.319},{1.493,.133,.026});
        }
    }
    for(int k:{-1,1}){
        for(int i=plan.first();i<plan.end();i++){
            double d=plan.window(i);
            for(int j:{-1,1}){
                if(plan.library() && i==0 && k<0 && j>0)continue;
                if(plan.shop() && i==2 && (k<0 || j<0))continue;
                bench(m,seats,d,k,j);
            }
            fittings(m,d,k,!plan.shop() || k>0);
            if(i==plan.first())divider(m,d-.791,k,false);
            divider(m,d+.791,k,i!=plan.end()-1);
        }
    }
    galleries(m,plan);
}
}
