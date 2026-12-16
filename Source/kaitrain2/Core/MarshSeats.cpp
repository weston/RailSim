#include "Kushiro.h"
#include "CoachWindow.h"
#include "NumberPlate.h"

namespace rail::kushiro {
namespace {
constexpr V up={0,0,1};
void four(Model& m,Plan plan,double d,int k,Seating* seats){
    const bool cafe=plan.cafe(),high=plan.crane();
    const double y=k*(cafe?.773:.81),rise=high?.15:0.;
    const double seat=floor+.427+rise,dx=plan.pitch()*.5-.333;
    const double half=cafe?.431:.456;
    const Surface wood=high?CherryWood:cafe?PersimmonWood:CamphorWood;
    auto p=[&](double x,double across,double h){return V{x-d,y+k*across,h+rise};};
    for(int end:{-1,1}){
        // Backs against the vertical window posts, pairs of passengers
        // at a time. The end of each cushion has a separate wood trim.
        auto a=[&](double x,double offset,double h){return p((dx+x)*end,offset,h);};
        m.box(BoilerBlack,a(.073,0,1.348),{.341,.797,.322});
        m.box(wood,a(.018,0,1.512),{.472,half*2,.085});
        upholster(m,plan.fabric(),a(-.029,0,1.595),{.231,half,.069},{.064,.048,.034},false);
        const double top=high?2.503:cafe?2.423:2.34;
        double height=(top-1.553)*.5;
        const double contact=(1.553+top)*.5;
        m.box(wood,a(.268,0,contact),{.064,half*2+.064,height*2+.063});
        upholster(m,plan.fabric(),a(.178,0,contact),{.069,half,height},{.041,.067,.066},false);
        m.box(wood,a(.228,0,top+.012),{.141,half*2+.051,.032});
        m.box(wood,a(.229,-half-.021,contact),{.119,.045,height*2+.043});
        if(cafe){
            m.tube(Stripe,a(-.161,-half,1.631),a(-.161,-half,1.829),.019,8);
            m.tube(Stripe,a(-.161,-half,1.828),a(.269,-half,1.828),.019,8);
        }
        for(double side:{-.216,.216})if(seats)
            seats->push_back({{-d+end*dx,y+side,seat},end<0?0.:pi});
    }
    double depth=high?.266:cafe?.126:.156;
    double spread=high?.846:cafe?.507:.693;
    double cy=cafe?.191:high?.046:.128;
    m.box(wood,p(0,cy,1.899),{depth*2,spread,.049});
    m.box(cafe?CamphorWood:wood,p(0,cy,1.929),{depth*2-.019,spread-.012,.013});
    for(double h:{1.834,1.888})
        m.tube(cafe?Stripe:Iron,p(0,half-.25,h),p(0,half+.033,h),.026,7);
    if(high){
        V x=p(0,-.378,1.929);
        m.tube(BoilerBlack,x-up*.586,x+up*.059,.026,10);
        m.tube(CamphorWood,x,x+up*.167,.034,12);
        m.tube(CamphorWood,p(0,.386,1.929),p(0,.386,2.081),.032,10);
    }else{
        m.beam(wood,p(0,.421,1.703),p(0,cy-.11,1.874),.052,.035);
        if(!cafe)for(double x:{-.13,.13})
            m.box(wood,p(x,cy-spread*.5+.069,2.008),{.042,.099,.178});
    }
}

void counter(Model& m,double d,Seating* seats){
    // A thin cantilevered shelf keeps the view down to the river
    // open at foot level. Chairs turn through 90 degrees to face it.
    auto p=[&](double x,double y,double z){return V{x-d,y,z};};
    upholster(m,CherryWood,p(0,1.187,1.947),{.703,.153,.026},{.076,.078,.016},false);
    for(double x:{-.35,.35}){
        m.beam(Iron,p(x,1.297,1.721),p(x,1.103,1.925),.04,.032);
        m.box(BoilerBlack,p(x,.683,1.383),{.483,.384,.396});
        m.box(CherryWood,p(x,.708,1.559),{.596,.454,.056});
        upholster(m,PlumWeave,p(x,.719,1.639),{.282,.218,.067},{.046,.056,.056});
        m.box(CherryWood,p(x,.462,1.821),{.581,.077,.597});
        upholster(m,PlumWeave,p(x,.517,1.837),{.277,.064,.274},{.046,.048,.058});
        for(int side:{-1,1}){
            double a=x+side*.289;
            m.box(CherryWood,p(a,.686,1.705),{.042,.487,.302});
            m.box(Stripe,p(a,.669,1.873),{.048,.421,.014});
            m.tube(Stripe,p(a,.353,2.059),p(a-side*.168,.353,2.059),.015,8);
            for(double i:{a,a-side*.168})m.tube(Stripe,p(i,.356,2.055),p(i,.457,2.061),.015,8);
        }
        if(seats)seats->push_back({p(x,.736,1.655),pi*.5});
    }
}

void lights(Model& m,Plan plan,double d){
    auto p=[&](double x,double y,double h){return V{x-d,y,h};};
    if(plan.cafe()){
        for(double y:{-.549,.549}){
            m.tube(Stripe,p(0,y,3.462),p(0,y,3.397),.132,16);
            m.tube(Safflower,p(0,y,3.4),p(0,y,3.324),.122,20);
            m.tube(Safflower,p(0,y,3.329),p(0,y,3.277),.087,16);
            m.tube(Iron,p(0,y,3.336),p(0,y,3.314),.109,18);
            m.tube(Stripe,p(0,y,3.293),p(0,y,3.261),.026,9);
        }
        return;
    }
    double dx=plan.pitch();
    for(double y:{-.614,.614}){
        m.box(Alloy,p(0,y,3.438),{dx-.03,.201,.063});
        m.box(StripLamp,p(0,y,3.398),{dx-.081,.089,.031});
        m.box(Zinc,p(0,y,3.403),{.023,.16,.078});
    }
    m.box(CabMist,p(0,0,3.482),{dx-.078,.576,.031});
    for(int i=-7;i<=7;i++)m.box(Iron,p(0,.028*i,3.464),{dx-.266,.014,.013});
    for(int j:{-1,1})m.box(Alloy,p(dx*.341*j,0,3.443),{.021,.446,.027});
}
void luggage(Model& m,Plan plan,int j,double k){
    double d=plan.window(j),l=plan.pitch();
    auto p=[&](double x,double y,double h){return V{x-d,k*y,h};};
    auto metal=plan.cafe()?Stripe:Alloy;
    V c=p(l*.5,1.232,3.217);
    m.beam(metal,c,p(l*.5,.765,2.972),.029,.041);
    m.beam(metal,p(l*.5,.791,2.958),p(l*.5,1.224,2.958),.027,.035);
    for(int i=0;i<6;i++){
        const double v=.754+i*.083;
        m.tube(i?Iron:metal,p(-l*.5,v,2.972),p(l*.5,v,2.972),i?.009:.022,7);
    }
    for(int n=0;n<8;n++){
        double x=(n-4)*l*.125;
        m.box(metal,p(x,.973,2.974),{.011,.423,.012});
    }
    if(plan.cafe()){
        m.box(CherryWood,p(0,.763,2.95),{l,.088,.128});
        for(int side:{-1,1})for(int n=-2;n<=2;n++){
            auto a=[&](double z){
                double amount=std::abs(z-2.347)*.036;
                return p((.591-amount)*side+n*(.021+.79*amount),1.168+.011*(n%2),z);
            };
            m.beam(n%2?SandWeave:Linen,a(1.939),a(2.347),.046,.062);
            m.beam(n%2?SandWeave:Linen,a(2.347),a(3.042),.048,.068);
            if(!n)m.box(CamphorWood,a(2.347),{.131,.091,.052});
        }
    }
}

void threshold(Model& m,Plan plan,double d){
    auto p=[&](double y,double z){return V{-d,y,z};};
    for(int k:{-1,1}){
        m.box(CherryWood,p(k*.818,2.274),{.071,.983,2.186});
        m.box(CamphorWood,p(.376*k,2.186),{.108,.087,2.049});
        m.box(BoilerBlack,p(.403*k,1.211),{.126,.113,.059});
    }
    m.box(CherryWood,p(0,3.248),{.069,1.44,.297});
    m.box(PersimmonWood,p(0,1.612),{.066,.736,.853});
    m.box(PersimmonWood,p(0,3.003),{.069,.747,.281});
    for(int k:{-1,1}){
        m.box(PersimmonWood,p(.293*k,2.448),{.066,.154,.866});
        heritage::inset(m,p(0,2.457)+V{.033*k,0,0},{0,double(k),0},{double(k),0,0},
                        .443,.851,.069,PersimmonWood,Alloy,Glazing,.024);
        numberPlate(m,p(0,3.18)+V{k*.066,0,0},{double(k),0,0},{0,double(k),0},
                    "CAR "+std::to_string(plan.car),.083,Linen,BoilerBlack);
        m.box(Stripe,p(k*.313,2.091)+V{.052*k,0,0},{.029,.018,.174});
        for(double x:{-.054,.054}){
            m.box(CamphorWood,p(k*.879,2.468)+V{x,0,0},{.017,.452,.327});
            m.box(SandWeave,p(k*.879,2.468)+V{x*1.211,0,0},{.014,.42,.294});
            bird(m,p(k*.879,2.448)+V{x*1.422,0,0},{0,1,0},up,.353,BoilerBlack);
        }
    }
}
void gallery(Model& m,Plan plan){
    auto p=[&](double d,double y,double z){return V{plan.car==1?-d:d-plan.length(),y,z};};
    // Generator closet with a long window passage between it and the
    // river. The waist-high cushion is a leaning rail, not a seat.
    m.box(CherryWood,p(2.639,-.592,2.322),{4.735,1.294,2.317});
    m.box(PersimmonWood,p(.354,0,2.277),{.076,2.526,2.162});
    m.box(CherryWood,p(5.033,-.591,2.272),{.06,1.294,2.197});
    for(int i=0;i<5;i++){
        double d=.89+i*.93;
        m.box(CamphorWood,p(d,.084,2.294),{.921,.026,2.225});
        m.box(CherryWood,p(d,.101,1.757),{.919,.037,.255});
        m.box(CabMist,p(d,.113,2.631),{.026,.029,.186});
    }
    upholster(m,PlumWeave,p(2.641,.167,1.757),{1.874,.073,.106},{.055,.035,.044});
    upholster(m,PlumWeave,p(.432,.626,1.757),{.067,.558,.108},{.046,.055,.044});
    m.box(CherryWood,p(.412,.687,1.409),{.11,.487,.151});
    m.box(Seal,p(.473,.687,1.409),{.019,.45,.132});
    for(int i=-2;i<=2;i++)m.box(Iron,p(.49,.687,1.409+i*.021),{.022,.449,.009});
    for(int side:{-1,1})m.box(CamphorWood,p(2.67,.689+side*.551,3.194),{4.583,.038,.046});
    m.box(Linen,p(2.679,.688,3.249),{4.526,1.221,.101});
    for(double d:{1.102,2.564,4.026})m.box(StripLamp,p(d,.63,3.191),{.832,.064,.037});
    double y=plan.car==1?1.991:18.813;
    auto q=[&](double d,double z){return V{-d,.119,z};};
    m.box(Iron,q(y,2.344),{.643,.126,.162});
    for(int j:{-1,0,1}){
        m.box(Seal,q(y+j*.187,2.342)+V{0,.067,0},{.099,.011,.04});
        m.box(Midori,q(y+j*.187,2.342)+V{0,.074,0},{.053,.014,.008});
    }
}

void sales(Model& m){
    auto p=[&](double d,double y,double h){return V{-d,y,h};};
    m.box(CherryWood,p(14.716,-.348,1.653),{4.83,.469,.93});
    m.box(CamphorWood,p(14.702,-.313,2.136),{4.886,.662,.074});
    m.box(PersimmonWood,p(14.697,-.353,3.142),{4.914,.417,.331});
    m.box(Carmine,p(14.697,-.134,3.142),{4.784,.035,.293});
    numberPlate(m,p(14.694,-.081,3.146),{0,1,0},{-1,0,0},"KUSHIRO",.166,Linen,Carmine,false);
    for(int side:{-1,1}){
        double d=14.697+side*2.311;
        m.box(PersimmonWood,p(d,-.631,2.281),{.128,1.234,2.166});
        bird(m,p(14.697+side*1.208,-.089,3.151),{-1,0,0},up,.516,Linen);
    }
    for(double z:{1.57,1.911,2.243,2.547,2.861}){
        m.box(CherryWood,p(14.696,-1.023,z),{4.334,.384,.039});
        m.box(Stripe,p(14.696,-.826,z+.01),{4.302,.022,.023});
        if(z<2.2 || z>2.75)continue;
        for(int i=0;i<15;i++){
            double d=12.919+i*.252;
            if(i<8){
                m.tube(i%2?Moss:Midori,p(d,-.978,z+.021),p(d,-.978,z+.212),.052,10);
                m.tube(Linen,p(d,-.978,z+.087),p(d,-.978,z+.174),.054,10);
                m.tube(i%2?Stripe:Carmine,p(d,-.978,z+.215),p(d,-.978,z+.243),.026,9);
            }else{
                m.box(i%3?Carmine:CabBlue,p(d,-.978,z+.125),{.221,.206,.212});
                bird(m,p(d,-.868,z+.135),{-1,0,0},up,.178,Linen);
            }
        }
    }
    m.box(Seal,p(16.464,-.204,2.236),{.429,.332,.133});
    m.box(Iron,p(16.455,-.252,2.397),{.41,.062,.284});
    m.box(Display,p(16.451,-.214,2.397),{.355,.018,.245});
    m.box(CherryWood,p(13.218,-.083,2.366),{.633,.2,.371});
    m.box(Linen,p(13.218,.031,2.366),{.569,.031,.315});
    numberPlate(m,p(13.218,.059,2.392),{0,1,0},{-1,0,0},"CAFE",.093,CherryWood,Linen,false);
    for(double z:{2.294,2.348})m.box(CamphorWood,p(13.222,.071,z),{.394,.012,.009});
    for(double d:{13.043,13.702,14.559,15.378,16.257}){
        m.tube(Carmine,p(d,-.542,2.838),p(d,-.542,3.083),.012,8);
        m.tube(Beacon,p(d,-.542,2.795),p(d,-.542,2.878),.069,10);
    }
}
}

void furnish(Model& m,Plan plan,Seating* seats){
    double length=plan.length();
    m.box(plan.cafe()?CherryWood:CamphorWood,{-length*.5,0,floor-.033},{length-.076,2.63,.066});
    double end=plan.start()+plan.pitch()*plan.bays();
    if(plan.crane()){
        double x=-(plan.start()+end)*.5;
        m.box(CherryWood,{x,-.842,floor+.073},{end-plan.start()+.072,1.088,.154});
        m.box(Yellow,{x,-.328,floor+.151},{end-plan.start()+.072,.053,.006});
        gallery(m,plan);
        threshold(m,plan,plan.car==1?end+.034:plan.start()-.034);
    }else{
        threshold(m,plan,plan.start()-.046);
        threshold(m,plan,end+.037);
        stove(m,plan);
        if(plan.cafe())sales(m);
    }
    for(int i=0;i<plan.bays();i++){
        double d=plan.window(i);
        lights(m,plan,d);
        if(!plan.cafe() || i<6){
            four(m,plan,d,-1,seats);
            luggage(m,plan,i,-1);
        }
        if(plan.crane())counter(m,d,seats);
        else if(plan.cafe()?i>=2 && i<6:i<7){
            four(m,plan,d,1,seats);
            luggage(m,plan,i,1);
        }
    }
}
}
