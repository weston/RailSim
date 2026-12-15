#include "Osaka400.h"
#include "CoachPanes.h"

namespace rail::osaka400 {
namespace {
void symbol(Model& m,int k,double d,int side,Surface tint){
    // Each pictogram is attached to the moving door leaf.
    auto p=[&](double x,double z){return V{x*k-d,1.596*k,z+1.653};};
    auto draw=[&](double a,double b,double c,double e){m.beam(Linen,p(a,b),p(c,e),.023,.014);};
    auto circle=[&](double x,double z,double r){m.tube(Linen,p(x,z),p(x,z)+V{0,k*.008,0},r,12);};
    if(tint==CabBlue && side==k){
        circle(-.042,.137,.037);
        draw(-.039,.102,-.028,-.046);
        draw(-.034,.028,.073,.028);
        draw(-.042,-.041,.074,-.041);
        draw(.062,-.041,.129,-.148);
        draw(.12,-.143,.155,-.137);
        for(int i=0;i<15;i++){
            double a=.51*pi+i*.104*pi,b=a+.104*pi;
            draw(-.04+.103*std::cos(a),-.066+.103*std::sin(a),
                 -.04+.103*std::cos(b),-.066+.103*std::sin(b));
        }
    }else if(tint==CabBlue){
        circle(-.119,.144,.039);
        draw(-.12,.102,-.12,-.036);
        draw(-.113,.091,.046,.013);
        draw(.046,.013,.033,-.073);
        draw(.033,-.073,.141,-.073);
        draw(.147,-.073,.17,.006);
        draw(.096,.018,.169,.018);
        circle(.046,-.124,.031);
        circle(.147,-.124,.031);
        for(double x:{-.182,-.048})draw(-.12,-.033,x,-.144);
    }else {
        circle(-.007,.132,.036);
        draw(-.044,-.057,.066,-.057);
        draw(.066,-.057,.066,-.153);
        draw(-.032,-.057,-.018,.078);
        draw(-.017,.038,.057,.009);
        draw(-.103,-.097,.026,-.097);
        draw(-.103,-.097,-.103,.063);
        draw(-.054,-.105,-.054,-.173);
    }
}

void leaf(Model& m,int k,double gate,int side,Surface paint){
    const double d=gate-.325*side;
    auto p=[&](double y,double z){return V{-d,k*y,z};};
    panes::Field pane;
    pane.light(d-.013*side,2.486,.43,1.083,.152);
    pane.build(m,k,paint,Shell,[](double){return 1.589;},d-.324,d+.324,
               floor+.012,3.217,{},.064,0.,.023);
    m.box(Seal,{-gate+.008*side,k*1.554,2.235},{.017,.079,1.961});
    m.box(Alloy,p(1.517,1.271),{.647,.018,.042});
    m.box(Iron,p(1.59,1.272),{.647,.033,.026});
    if(paint!=Paint)symbol(m,k,d,side,paint);
    V c=p(1.593,1.652)-V{.232*side,0,0};
    m.box(Alloy,c,{.062,.018,.153});
    m.box(Seal,c+V{0,k*.011,0},{.052,.009,.135});
    m.box(paint,c+V{0,k*.014,0},{.028,.006,.108});
    for(double z:{1.71,2.821}){
        m.box(Body,{-gate+side*.047,k*1.522,z},{.042,.012,.096});
        m.box(Carmine,{-gate+side*.047,k*1.516,z+.019},{.032,.006,.038});
    }
}

void opening(Model& m,const Spec& s,int car,int k,int door,double d,Doors* leaves){
    Car role=roleOf(s,car);
    Surface paint=band(role,car,door);
    int platform=role==Car::Tail?-1:1;
    for(int n:{-1,1})leaf(leaves && k==platform?(*leaves)[n==platform?1:0]:m,k,d,n,paint);
    auto p=[&](double y,double z){return V{-d,y*k,z};};
    m.box(paint,p(1.575,1.087),{1.301,.151,.308});
    m.box(paint,p(1.575,3.335),{1.301,.151,.23});
    m.box(Seal,p(1.573,3.207),{1.304,.133,.021});
    m.box(Alloy,p(1.559,1.245),{1.307,.172,.016});
    for(double y:{1.536,1.569})m.box(Iron,p(y,1.253),{1.281,.011,.006});
    for(int j:{-1,1}){
        m.box(paint,p(1.65,2.195)+V{j*.688,0,0},{.076,.005,2.512});
        m.box(Seal,p(1.62,2.234)+V{j*.657,0,0},{.017,.059,1.979});
        m.box(Alloy,p(1.476,2.226)+V{j*.655,0,0},{.019,.065,1.962});
        m.box(Iron,p(1.478,2.188)+V{j*.748,0,0},{.071,.009,.109});
        m.box(Yellow,p(1.47,2.21)+V{j*.748,0,0},{.063,.007,.05});
        V rail=p(1.438,2.278)+V{j*.729,0,0};
        m.tube(Silver,rail,rail+V{0.,0.,.738},.021,10);
        for(double z:{2.278,3.016})m.box(Alloy,{-d+j*.729,k*1.467,z},{.048,.081,.051});
    }
    // Mark both edges of the sill. Keep the yellow nosing visible at
    // the platform and the green rectangle clear of the pocket doors.
    m.box(Paint,p(1.086,floor+.004),{1.307,.762,.007});
    m.box(Yellow,p(1.414,floor+.009),{1.31,.098,.006});
    m.box(Console,p(1.337,3.36),{1.621,.311,.316});
    m.box(Alloy,p(1.378,3.206),{1.623,.251,.029});
    for(int j:{-1,1}){
        V bezel=p(1.173,3.352)+V{j*.253,0,0};
        m.box(Seal,bezel,{.499,.033,.284});
        m.box(CabSlate,bezel-V{0,k*.018,0},{.464,.011,.256});
        // Above the display a translucent strip houses the door lamp.
        m.box(Display,bezel+V{.417*j,0,.006},{.109,.019,.042});
        for(int h=0;h<5;h++)m.box(Iron,bezel+V{.417*j,0,.101-h*.009},{.147,.023,.005});
    }
}

void pocket(Model& m,const Spec& s,int car,int k,int gap,double a,double b,Seating* seats){
    const Car role=roleOf(s,car);
    const bool end=role!=Car::Coach;
    const double d=.5*(a+b),w=b-a;
    auto p=[&](double y,double z){return V{-d,y*k,z};};
    panes::Field panes;
    if(!gap && end){
        // The first entrance is just behind the driver's partition.
    }else if(gap==4 && end){
        if(k<0)panes.light(d+.011,2.609,.781,.688,.081);
    }else{
        const bool corner=gap==0 || gap==4;
        double delta=corner?(gap?1.:-1.)*.201:0.;
        panes.light(d+delta,2.641,corner?.762:1.494,.81,.088);
        m.box(Alloy,p(1.489,2.213)-V{delta,0,0},{corner?.788:1.519,.074,.018});
    }
    panes.build(m,k,Body,Shell,[](double){return 1.65;},a,b,floor,3.45,{},.152,0,.023);
    m.box(Body,p(1.574,1.089),{w,.152,.308});
    m.box(Console,p(1.399,3.319),{w,.207,.28});
    m.box(Alloy,p(1.463,1.31),{w,.079,.099});
    if(gap || !end)seating(m,s,car,gap,k,a,b,seats);
    if(!gap || gap==4)return;
    V grille=p(1.658,3.218);
    for(int u=-5;u<=5;u++)m.box(Iron,grille+V{u*.029,0,0},{.014,.016,.111});
}

double arch(double y){return 3.45+.36*std::sqrt(std::max(0.,1-std::pow(y/1.65,6)));}
void roof(Model& m,const Spec& s,int car){
    const Car role=roleOf(s,car);
    const double a=role==Car::Coach?0.:s.nose(),b=s.length(car),mid=-(a+b)*.5;
    auto normal=[](V v){return V{0,1.08*std::pow(v.y/1.65,5)/1.65,(v.z-3.45)/.36}.unit();};
    for(int k:{-1,1}){
        auto archAt=[&](int i,double x){
            const double y=k*1.65*std::sin(i*pi/40);
            return V{-x,y,arch(y)};
        };
        auto strip=[&](double front,double back,Surface paint){
            for(int i=0;i<20;i++){
                Surface mat=i>=12?paint:i>9?Body:Alloy;
                V u=archAt(i,front),v=archAt(i+1,front),w=archAt(i+1,back),q=archAt(i,back);
                m.smooth(mat,u,v,w,q,normal(u),normal(v),normal(w),normal(q));
            }
        };
        double from=a;
        for(int j=0;j<4;j++){
            double d=localEntry(s,role,j);
            const double left=std::max(from,d-.726);
            if(left>from)strip(from,left,Body);
            strip(left,d+.726,band(role,car,j));
            from=d+.726;
        }
        strip(from,b,Body);
        m.box(Console,{mid,k*.571,3.575},{b-a-.058,1.152,.198});
        m.box(Console,{mid,k*1.275,3.534},{b-a-.099,.311,.196});
        m.box(StripLamp,{mid,k*.962,3.465},{b-a-.297,.084,.028});
        m.box(Alloy,{mid,k*1.114,3.466},{b-a-.306,.021,.036});
        for(int j=0;j<11;j++){
            const double d=-a-.178-j*(b-a-.356)/10;
            m.box(Seal,{d,k*.962,3.456},{.027,.111,.053});
            m.box(CabSlate,{d,k*.46,3.477},{.012,.875,.018});
        }
    }
    for(int j=0;j<2;j++){
        const double x=mid+(j?4.381:-4.381);
        m.box(Iron,{x,0.,3.798},{5.565,2.268,.099});
        m.box(Body,{x,0.,3.884},{5.467,2.245,.122});
        for(int n:{-1,1}){
            V center={x+n*1.303,0.,3.948};
            m.box(Alloy,center,{2.394,2.13,.022});
            for(int k:{-1,1}){
                m.box(Iron,center+V{0,k*.512,.012},{2.228,.927,.014});
                for(int i=-12;i<=12;i++)
                    m.box(Body,center+V{.088*i,k*.512,.024},{.031,.941,.017});
                for(double d:{-.767,.766})m.box(Body,center+V{d,k*1.121,-.079},{.092,.041,.103});
            }
        }
    }
    // Black central return and short access panels.
    m.box(Seal,{mid,0.,3.453},{b-a-.153,.382,.042});
    for(int k=-3;k<=3;k++){
        V v{mid+(b-a-.215)*k/7.,0.,3.428};
        m.box(Iron,v,{.687,.32,.026});
        for(int j=-5;j<=5;j++)
            m.box(Console,v+V{.054*j,0.,-.014},{.025,.317,.016});
    }
}

void equipment(Model& m,const Spec& s,int car){
    const double L=s.length(car),x=-L*.5;
    m.box(Iron,{x,0.,1.059},{L-.26,3.09,.197});
    for(int k:{-1,1}){
        m.box(Seal,{x,1.445*k,.946},{L-.108,.246,.061});
        m.box(Alloy,{x,1.624*k,.941},{L-.096,.062,.033});
        for(int j=-2;j<=2;j++){
            bool drive=car>0 && car<5 && car!=3;
            V c{x+j*1.497,k*1.087,.674};
            m.box(Iron,c,{1.413,.814,.536});
            m.box(Alloy,c+V{0,k*.431,.014},{1.334,.047,.437});
            if((drive && j<1)||(!drive && j==2)){
                for(int i=-6;i<=6;i++)m.box(Iron,c+V{0,k*.457,i*.026},{1.158,.015,.014});
                for(int u:{-1,0,1})m.box(Zinc,c+V{u*.297,k*.466,.03},{.021,.023,.41});
            }else{
                m.box(Body,c+V{.461,k*.454,-.081},{.081,.032,.126});
                m.box(Carmine,c+V{-.335,k*.456,.064},{.287,.042,.084});
                for(int n:{-1,1})m.box(Silver,c+V{n*.603,k*.461,0},{.041,.027,.153});
            }
        }
        for(double y:{.476,.586})
            m.tube(Iron,{x-5.38,k*y,.632},{x+5.38,k*y,.632},.051,10);
        for(int end:{-1,1}){
            V c{x+end*5.1,.966*k,.637};
            m.tube(Iron,c-V{.57,0,0},c+V{.57,0,0},.197,14);
            for(double j:{-.331,.331})m.tube(Alloy,c+V{j-.03,0,0},c+V{j+.03,0,0},.209,12);
        }
    }
}
}

void saloon(Model& m,const Spec& s,int car,Seating* seats,Doors* doors){
    Car role=roleOf(s,car);
    double L=s.length(car),front=role==Car::Coach?0.:s.nose();
    double edge=role==Car::Coach?0.:.275;
    m.box(PlumWeave,{-(L+edge)*.5,0.,floor-.057},{L-edge-.021,3.086,.114});
    equipment(m,s,car);
    roof(m,s,car);
    for(int k:{-1,1}){
        double a=front;
        for(int j=0;j<4;j++){
            double door=localEntry(s,role,j);
            pocket(m,s,car,k,j,a,door-half,seats);
            opening(m,s,car,k,j,door,doors);
            a=door+half;
        }
        pocket(m,s,car,k,4,a,L,seats);
    }
    partition(m,s,car);
}
}
