#include "Ginga.h"
#include "Bogie.h"
#include "CoachWindow.h"
#include "Janney.h"
#include "NumberPlate.h"

namespace rail::ginga {
namespace {
V vault(double d,int i,bool inside=false){
    const double a=i*pi/36.;
    return {-d,(inside?1.275:width)*std::cos(a),(inside?3.161:hip)+(inside?.246:.231)*std::sin(a)};
}
struct End {
    Model& m;
    Plan plan;
    int k;
    V n()const{return {double(k),0,0};}
    V right()const{return {0,double(k),0};}
    double d()const{return k>0?0.:plan.length();}
    V p(double y,double z,double h=0.)const{return {-d()+k*h,y,z};}
    void cab(int j)const{
        const auto paint=plan.lacquer();
        const double y=j*.878;
        const auto q=[&](double a,double z,double h=0.){return p(y+a*j,z,h);};
        // Separate silver bezels with an upper destination roll and a
        // single wiper parked across the lower edge of each windscreen.
        m.box(paint,q(0,1.564,-.026),{.082,.966,1.101});
        heritage::inset(m,q(0,2.74,.012),right(),n(),.793,1.257,.101,paint,Alloy,Glazing,.044);
        for(double edge:{-.439,.439})m.box(paint,q(edge,2.751,-.026),{.071,.091,1.297});
        m.box(paint,q(0,3.387,-.034),{.091,.962,.055});
        V pivot=q(-.023,2.039,.045);
        m.tube(BoilerBlack,pivot-n()*.051,pivot+n()*.011,.041,12);
        m.tube(Iron,pivot,q(.26,2.492,.057),.013,7);
        m.tube(Seal,q(.196,2.146,.059),q(.323,2.844,.059),.019,8);
        if(j==k){
            m.box(Seal,q(0,3.159,-.099),{.107,.711,.189});
            numberPlate(m,q(0,3.161,-.041),n(),right(),"SL GINGA",.068,BoilerBlack,Linen);
        }
        m.box(CabSlate,q(0,1.722,.047),{.109,.498,.233});
        m.box(Seal,q(0,1.722,.099),{.019,.468,.192});
        m.box(Alloy,q(0,1.722,.113),{.031,.455,.181});
        for(double side:{-.111,.111}){
            V o=q(side,1.722,.143);
            m.box(BoilerBlack,o,{.043,.21,.155});
            bool rear=side>0 && plan.shop();
            m.box(rear?RedLight:side>0?Carmine:Silver,o+n()*.019,{.046,.168,.101});
            if(rear)m.lamps.push_back({o+n()*.042,.068,n()});
        }
        if(j==k || plan.stars()){
            m.box(BoilerBlack,q(0,1.343,.028),{.119,.397,.268});
            V p0=q(-.041,1.352,.116);
            m.tube(Iron,p0-n()*.067,p0+n()*.062,.088,10);
            V prev=p0+n()*.064;
            for(int i=1;i<=16;i++){
                double t=i*pi/16.;
                V next=q(-.279+.24*std::cos(t),1.349-.681*std::sin(t)-.323*t/pi,.181);
                m.tube(Rubber,prev,next,.029,7);
                prev=next;
            }
        }
        // Full-height glass looks through to an unoccupied driving desk.
        m.box(CabSlate,q(0,2.012,-.389),{.524,.806,.168});
        m.box(Seal,q(0,2.136,-.356),{.184,.519,.135});
        m.box(PersimmonWood,q(0,2.219,-1.244),{.054,.973,2.158});
        m.box(BoilerBlack,q(0,2.226,-1.071),{.103,.407,.447});
        m.box(CabSlate,q(0,2.289,-.999),{.063,.367,.317});
        m.box(CabSlate,q(-.069,.827,-.166),{.122,.696,.464});
        m.beam(Iron,q(-.059,.661,-.188),q(.41,.523,-.261),.108,.121);
        m.box(Alloy,q(-.184,.682,-.084),{.084,.229,.094});
    }
    void build()const{
        const bool control=k>0?plan.stars():plan.shop();
        const auto paint=plan.lacquer();
        for(int i=0;i<36;i++)m.triangle(paint,p(0,3.395),vault(d(),i),vault(d(),i+1));
        m.box(BoilerBlack,p(0,.962,-.081),{.179,2.579,.162});
        m.box(Iron,p(0,1.052,-.139),{.242,2.451,.085});
        for(int j:{-1,1}){
            if(control)cab(j);
            else{
                m.box(paint,p(.883*j,2.203,-.031),{.077,.997,2.377});
                for(int i=0;i<7;i++){
                    double back=.061+i*.027;
                    m.box(i%2?Seal:Rubber,p(j*.512,2.194,back),{.028,i%2?.117:.086,2.081});
                    m.box(i%2?Seal:Rubber,p(j*.258,3.252,back),{.028,.529,i%2?.13:.097});
                }
            }
            m.tube(paint,p(j*1.343,1.014,-.038),p(j*1.343,hip,-.038),.06,10);
            m.box(Seal,p(.422*j,2.239,.058),{.164,.081,2.158});
            m.box(paint,p(.37*j,2.288,.066),{.109,.089,2.196});
            m.box(BoilerBlack,p(.292*j,2.64,.082),{.099,.119,.94});
            m.box(Seal,p(j*.123,3.415,.054),{.104,.241,.178});
            m.box(Iron,p(j*.123,3.415,.112),{.065,.204,.146});
            if(control){
                m.box(Alloy,p(j*.123,3.415,.15),{.028,.17,.117});
                m.box(Silver,p(j*.123,3.415,.166),{.011,.139,.085});
            }
        }
        m.box(paint,p(0,3.295,.014),{.124,.878,.208});
        m.box(BoilerBlack,p(0,3.177,.076),{.103,.696,.156});
        m.box(BoilerBlack,p(0,1.681,.079),{.102,.703,1.041});
        heritage::inset(m,p(0,2.651,.13),right(),n(),.465,.907,.111,BoilerBlack,Iron,Glazing,.053);
        m.box(CabSlate,p(0,1.681,.138),{.035,.294,.313});
        m.box(Silver,p(-k*.258,2.066,.142),{.043,.122,.039});
        m.box(Iron,p(0,1.167,.078),{.187,.827,.074});
        if(control){
            for(int i=0;i<18;i++){
                auto at=[&](int j){return p(.262*std::cos(pi*j/18.),1.22+.204*std::sin(pi*j/18.),.171);};
                m.triangle(Seal,p(0,1.209,.17),at(i),at(i+1));
                m.tube(Iron,at(i),at(i+1),.012,6);
            }
            trainPipe(m,-d(),k,-.559);
        }
        knuckle(m,-d()+.25*k,k,control);
    }
};

void air(Model& m,V c){
    m.box(Iron,c,{1.28,1.113,.143});
    m.box(CabSlate,c+up*.126,{1.19,1.086,.142});
    for(double k:{-1.,1.}){
        m.beam(CabSlate,c+V{0,k*.553,.064},c+V{0,k*.446,.261},1.193,.036);
        m.box(Seal,c+V{0,k*.55,.006},{1.017,.044,.08});
        for(int i=0;i<7;i++)m.box(Alloy,c+V{-.427+.141*i,k*.579,.006},{.023,.022,.084});
    }
    m.box(Iron,c+up*.243,{1.188,.903,.036});
    for(double a:{-.267,.267}){
        m.box(BoilerBlack,c+V{a,0,.269},{.477,.755,.026});
        for(int i=0;i<11;i++)m.box(CabSlate,c+V{a,-.329+.065*i,.286},{.477,.021,.016});
    }
}

void engine(Model& m,double d,int n){
    auto q=[&](double x,double y,double z){return V{-d+n*x,y,z};};
    m.box(Iron,q(0,0,.719),{2.404,1.644,.497});
    m.box(CabSlate,q(0,0,.541),{1.84,1.026,.253});
    m.tube(Iron,q(1.049,0,.589),q(1.904,0,.589),.204,14);
    m.tube(Seal,q(1.904,0,.589),q(2.229,0,.552),.107,12);
    for(int k:{-1,1}){
        for(int i=0;i<6;i++){
            double x=-.874+.35*i;
            m.box(BoilerBlack,q(x,k*.879,.777),{.302,.161,.321});
            m.box(CabSlate,q(x,k*.955,.752),{.279,.068,.267});
            m.tube(Alloy,q(x,k*.989,.731),q(x+.087,k*1.042,.554),.021,6);
        }
        m.tube(Copper,q(-1.041,k*.998,.886),q(.968,k*.998,.886),.046,8);
        m.tube(Iron,q(-1.213,k*1.033,.614),q(1.178,k*1.033,.614),.069,10);
        m.box(Seal,q(-.408,k*1.133,.641),{1.207,.127,.393});
        for(int i=0;i<10;i++)m.box(Iron,q(-.409,k*1.205,.484+i*.036),{1.191,.036,.017});
    }
}
void plant(Model& m,double d,int k,bool tank){
    V c{-d,k*.737,.679};
    if(tank){
        m.tube(CabSlate,c-V{1.032,0,0},c+V{1.026,0,0},.266,14);
        for(double x:{-.728,.667}){
            m.tube(Iron,c+V{x,0,0},c+V{x+.084,0,0},.284,14);
            m.box(Seal,c+V{x,0,.267},{.114,.609,.208});
        }
    }else{
        m.box(CabSlate,c,{2.123,.8,.59});
        for(int j:{-1,1}){
            m.box(Iron,c+V{.501*j,k*.418,.011},{.981,.024,.509});
            m.box(BoilerBlack,c+V{.11*j,k*.449,0},{.052,.037,.124});
        }
        m.tube(Seal,c+V{.566,k*.428,-.197},c+V{.566,k*.464,-.197},.055,12);
    }
}
}
void coachEnd(Model& m,Plan plan,int end){End{m,plan,end}.build();}
void machinery(Model& m,const Spec& s,Plan plan,Model* trucks){
    const double len=plan.length();
    const auto role=roleOf(s,plan.car);
    const auto a=axles(s,role,plan.car);
    for(int i:{0,2}){
        Model& gear=trucks?*trucks:m;
        double x=(a[i]+a[i+1])*.5;
        truckFrame(gear,s,role,x,(a[i]-a[i+1])*.5,plan.car);
        for(int k:{-1,1}){
            if(plan.shop()){
                gear.tube(CabSlate,{x,k*1.084,.557},{x,k*1.084,.926},.196,14);
                for(double z:{.636,.801,.889})
                    gear.tube(Seal,{x,k*1.084,z},{x,k*1.084,z+.056},.209,14);
                gear.box(CabSlate,{x,k*1.149,.575},{1.271,.174,.084});
            }else{
                gear.beam(Iron,{x-.529,k*1.106,.561},{x+.572,k*1.106,.711},.098,.069);
                gear.tube(CabSlate,{x-.379,k*1.142,.722},{x-.305,k*1.142,.955},.038,10);
            }
        }
    }
    for(bool inside:{true,false})for(int j=0;j<36;j++){
        m.quad(inside?Linen:Iron,vault(0,j,inside),vault(len,j,inside),
               vault(len,j+1,inside),vault(0,j+1,inside));
    }
    m.box(Iron,{-len*.5,0,1.089},{len,2.637,.174});
    m.box(PersimmonWood,{-len*.5,0,floor-.034},{len,2.61,.063});
    for(int i=0;i<6;i++){
        const double d=2.42+i*2.939;
        air(m,{-d,0,3.679});
        m.box(CabSlate,{-d-1.104,0,3.694},{.519,.621,.128});
        m.box(Iron,{-d-1.104,0,3.755},{.573,.689,.046});
    }
    for(int k:{-1,1}){
        m.tube(Iron,{-.226,k*.928,3.595},{-len+.226,k*.928,3.595},.027);
        for(int j=1;j<=12;j++)m.box(Seal,{-j*1.521,k*.92,3.574},{.043,.151,.057});
        m.box(BoilerBlack,{-len*.5,k*.724,.974},{len-.284,.187,.15});
        m.tube(Iron,{-.24,k*.853,.943},{-len+.24,k*.853,.943},.033,8);
        plant(m,10.014,k,k<0);
        if(!plan.stars())plant(m,13.266,k,k>0);
        if(!plan.motor()){
            plant(m,6.144,k,k<0);
            m.box(Seal,{-8.139,k*.69,.784},{.885,.643,.396});
        }
    }
    if(plan.motor()){
        engine(m,6.679,1);
        if(plan.stars())engine(m,13.121,-1);
        double d=plan.stars()?1.219:len-1.219;
        m.box(Iron,{-d,0,3.761},{.607,.347,.222});
        m.tube(BoilerBlack,{-d,0,3.752},{-d,0,4.134},.02);
    }
}
}
