#include "Kushiro.h"
#include "CoachWindow.h"
#include "Bogie.h"
#include "Janney.h"
#include "NumberPlate.h"

namespace rail::kushiro {
namespace {
constexpr V up={0,0,1};
constexpr double rise=.336;
V curve(Plan plan,double d,int j,bool lining=false){
    const double a=pi*j/32.;
    return {-d,(plan.width()-(lining?.152:0.))*std::cos(a),
            (lining?3.254:3.531)+(lining?.243:rise)*std::sin(a)};
}
void end(Model& m,Plan plan,int k){
    const double d=k==1?0.:plan.length(),w=plan.width();
    const bool tail=k==-1 && plan.car==5;
    const bool observation=tail || (k==1 && plan.car==1);
    auto p=[&](double y,double z,double h=0.){return V{-d+h*k,y,z};};
    const V n={double(k),0,0},right={0,double(k),0};
    const Surface skin=plan.cafe()?BoilerBlack:Body;
    for(int j=0;j<32;j++){
        m.triangle(skin,p(0,3.487),curve(plan,d,j),curve(plan,d,j+1));
    }
    m.box(skin,p(0,3.378,-.027),{.07,w*2-.079,.322});
    m.box(Iron,p(0,1.026,-.069),{.174,w*2-.184,.161});
    m.box(BoilerBlack,p(0,.887,-.128),{.263,w*2-.317,.183});
    for(int j:{-1,1}){
        double y=j*(w+.442)*.5;
        double wide=w-.503;
        if(observation){
            const bool glass=j>0;
            if(glass){
                m.box(Body,p(y,1.531,-.011),{.073,wide,.926});
                heritage::inset(m,p(y,2.578,.027),right,n,.72,1.169,.153,Body,Alloy,Glazing,.049);
                for(double edge:{-.394,.394})m.box(Body,p(y+edge,2.573,-.013),{.075,.143,1.193});
                m.box(Body,p(y,3.194,-.013),{.073,wide,.083});
                m.tube(Iron,p(y-.413,3.246,.014),p(y+.413,3.246,.014),.022,9);
            }else m.box(Body,p(y,2.134,-.019),{.082,wide,2.229});
            m.box(Body,p(j*(w-.048),2.284,-.053),{.106,.097,2.442});
            // Pair of projecting marker casings and leads. Only the
            // open end of car 5 carries illuminated tail lamps.
            V c=p(j*1.194,1.573,.024);
            m.tube(Body,c-n*.044,c+n*.104,.129,20);
            m.tube(Iron,c+n*.102,c+n*.112,.107,20);
            m.tube(tail?RedLight:Carmine,c+n*.113,c+n*.121,.081,17);
            if(tail)m.lamps.push_back({c+n*.121,.081,n});
            m.tube(Seal,c-n*.009,c+up*.139,.023,9);
            m.tube(BoilerBlack,p(j*.811,1.535),p(j*.811,1.535,.135),.102,13);
            m.tube(Iron,p(j*.811,1.535,.132),p(j*.811,1.535,.157),.094,13);
            V last=p(j*.817,1.501,.134);
            for(int i=1;i<=12;i++){
                double a=pi*i/12.;
                V b=p(j*(.823+.206*std::sin(a)),1.488-.795*std::sin(a*.573),.136+.092*std::sin(a*1.46));
                m.tube(Rubber,last,b,.032,8);
                last=b;
            }
            for(double z:{1.912,3.313})
                m.box(Iron,p(j*.533,z,.046),{.157,.084,.079});
            m.tube(Body,p(j*.532,1.823,.108),p(j*.532,3.421,.108),.04,8);
        }else{
            m.box(skin,p(y,2.189,-.022),{.083,w-.403,2.262});
            for(int i=0;i<6;i++){
                double x=.017+.038*i;
                m.box(i%2?Rubber:Seal,p(j*.51,2.241,x),{.038,i%2?.112:.08,2.186});
                m.box(i%2?Rubber:Seal,p(j*.257,3.301,x),{.038,.527,i%2?.13:.095});
            }
        }
        m.box(Body,p(j*.445,2.248),{.101,.128,2.146});
        m.box(Body,p(j*.329,2.53,.056),{.102,.147,1.004});
        m.box(Iron,p(j*.385,2.233,.105),{.058,.042,2.077});
        m.box(Seal,p(j*.407,1.254,.079),{.107,.069,.216});
    }
    // Door glass, inner lining and fan-shaped ice shield.
    m.box(Body,p(0,1.609,.046),{.105,.791,.892});
    m.box(skin,p(0,3.159,.053),{.103,.83,.279});
    heritage::inset(m,p(0,2.535,.106),right,n,.528,.983,.106,Body,Seal,observation?Glazing:CabSlate,.039);
    m.box(Alloy,p(0,1.127,.113),{.163,1.025,.054});
    if(observation){
        // The enamel end panel uses the crane motif from the locomotive.
        m.box(Carmine,p(0,1.701,.121),{.04,.584,.506});
        for(double z:{1.461,1.941})m.box(Stripe,p(0,z,.147),{.013,.571,.012});
        for(double y:{-.277,.277})m.box(Stripe,p(y,1.704,.147),{.013,.013,.477});
        numberPlate(m,p(0,1.878,.145),n,right,"C11 171",.067,Linen,Carmine,false);
        numberPlate(m,p(0,1.529,.145),n,right,"KUSHIRO",.056,Linen,Carmine,false);
        bird(m,p(0,1.708,.154),right,up,.411,Linen);
        for(int j=0;j<24;j++){
            auto u=[&](int i){return p(.32*std::cos(pi*i/24.),1.152+.242*std::sin(pi*i/24.),.132);};
            m.triangle(BoilerBlack,p(0,1.119,.123),u(j),u(j+1));
            m.tube(Iron,u(j),u(j+1),.015,7);
        }
        m.box(Seal,p(0,3.383,.11),{.224,1.12,.094});
        trainPipe(m,-d,k,-.647);
    }
    knuckle(m,-d+.25*k,k,observation);
}

void roof(Model& m,Plan plan){
    const double l=plan.length(),c=-l*.5;
    for(int j=0;j<32;j++){
        for(bool lining:{false,true}){
            const auto skin=lining?Linen:plan.cafe()?Iron:Roof;
            m.quad(skin,curve(plan,0,j,lining),curve(plan,l,j,lining),
                   curve(plan,l,j+1,lining),curve(plan,0,j+1,lining));
        }
    }
    for(int k:{-1,1}){
        m.box(Linen,{c,k*(plan.width()-.139),3.388},{l-.159,.061,.306});
        m.box(CherryWood,{c,k*(plan.width()-.148),3.218},{l-.146,.056,.101});
        m.box(Stripe,{c,k*(plan.width()-.179),3.179},{l-.155,.019,.014});
        m.box(Seal,{c,k*(plan.width()-.016),3.57},{l-.013,.059,.058});
    }
    // Standing seams stop short of the gutter at each side.
    for(double d=.814;d<l;d+=1.388){
        for(int j=0;j<16;j++)m.beam(plan.cafe()?CabSlate:Iron,curve(plan,d,2*j),curve(plan,d,2*j+2),.023,.023);
    }
    if(plan.cafe()){
        for(int i=0;i<8;i++){
            V o={-2.132-2.211*i,0,3.88};
            m.tube(BoilerBlack,o-up*.116,o+up*.051,.113,18);
            m.tube(Iron,o+up*.046,o+up*.124,.145,18);
            m.box(CabSlate,o+up*.138,{.242,.399,.083});
            m.box(Iron,o+up*.189,{.364,.432,.033});
            for(int j=0;j<3;j++)m.box(Seal,o+up*(.11+.026*j),{.243,.407,.012});
        }
        return;
    }
    // AU13 coolers on independent saddles over a cylindrical roof.
    for(int i=0;i<6;i++){
        V o={-1.793-i*3.379,0,3.896};
        if(plan.car==3 || plan.car==4)o.x+=.626;
        m.box(Iron,o-up*.086,{1.773,1.323,.121});
        m.box(CabSlate,o,{1.697,1.264,.211});
        m.box(Iron,o+up*.069,{1.573,1.204,.273});
        m.box(CabSlate,o+up*.221,{1.558,1.126,.055});
        for(int k:{-1,1}){
            m.beam(CabSlate,o+V{0,k*.554,.232},o+V{0,k*.619,.141},1.564,.037);
            m.box(Seal,o+V{0,k*.605,.071},{1.31,.014,.179});
            for(int j=0;j<4;j++)
                m.box(Iron,o+V{0,k*.622,.014+.041*j},{1.32,.022,.013});
            for(double d:{-.581,0.,.581})m.box(CabSlate,o+V{d,k*.618,.056},{.043,.034,.192});
        }
        for(double x:{-.368,.368}){
            V p=o+V{x,0,.246};
            m.tube(Seal,p,p+up*.018,.288,24);
            for(int j=-5;j<=5;j++){
                double y=.048*j;
                m.box(Iron,p+V{0,y,.024},{2*std::sqrt(.283*.283-y*y),.016,.014});
            }
            m.box(Alloy,p+up*.033,{.037,.536,.014});
        }
    }
}

void gear(Model& m,Model& trucks,const Spec& s,Plan plan){
    double length=plan.length();
    Car role=roleOf(s,plan.car);
    const auto a=axles(s,role,plan.car);
    for(int j:{0,2})truckFrame(trucks,s,role,(a[j]+a[j+1])*.5,(a[j]-a[j+1])*.5,plan.car);
    m.box(Iron,{-length*.5,0,1.055},{length-.196,plan.width()*1.803,.139});
    for(double k:{-1.,1.}){
        m.box(BoilerBlack,{-length*.5,k*.898,.97},{length-.28,.132,.166});
        m.tube(Iron,{-.141,k*.714,.882},{-length+.113,k*.714,.882},.035,8);
        double x=-4.999;
        for(int i=0;i<4;i++){
            double size=(plan.cafe()?1.804:2.221)+(i%2?.514:-.221);
            double h=i==2?.582:.497;
            V o={x-size*.5,k*.837,.957-h*.5};
            m.box(i==1?CabSlate:Iron,o,{size,.729,h});
            m.box(BoilerBlack,o+V{0,k*.371,0},{size-.128,.017,h-.114});
            for(int j=0;j<6;j++){
                m.box(i==1?Iron:CabSlate,o+V{0,k*.389,-h*.353+h*.141*j},{size-.138,.023,.024});
            }
            for(int side:{-1,1}){
                m.box(Iron,o+V{side*.361*size,k*.395,0},{.029,.035,h});
                m.box(Seal,o+V{side*.371*size,k*.405,.051},{.069,.021,.121});
            }
            x-=size+.192;
        }
    }
    if(plan.crane()){
        for(int j=0;j<2;j++){
            double d=plan.car==1?5.31+j*3.622:length-5.31-j*3.622;
            V u={-d,0,.631};
            m.tube(Iron,u+V{-1.237,0,0},u+V{1.237,0,0},.288,17);
            for(double a:{-.746,.746}){
                m.tube(Seal,u+V{a,0,0},u+V{a+.101,0,0},.313,18);
                m.box(BoilerBlack,u+V{a,0,.267},{.163,.67,.152});
            }
        }
    }
}
}
void detail(Model& m,const Spec& s,Plan plan,Model* trucks){
    for(int k:{-1,1})end(m,plan,k);
    roof(m,plan);
    gear(m,trucks?*trucks:m,s,plan);
}
}
