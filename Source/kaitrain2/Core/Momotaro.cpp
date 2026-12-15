#include "Koki.h"
#include "CoachPanes.h"
#include "NumberPlate.h"
#include "Engines.h"

namespace rail::koki {
namespace {
constexpr double shoulder=.264,glassLow=2.806,glassHigh=3.546,eave=3.612,cabEnd=3.659;
constexpr double gate=3.103,halfDoor=.346;
}
V point(double y,double z,double lift){
    const double r=std::clamp(std::abs(y)-1.65+shoulder,0.,shoulder);
    const double side=shoulder-std::sqrt(std::max(0.,shoulder*shoulder-r*r));
    const double slope=.384*std::max(0.,z-1.946)+.123*std::max(0.,1.946-z);
    return {-.417-side-.027*std::abs(y)-slope+lift,y,z};
}
namespace {
V normal(double y,double z) {
    return (point(y+.0001,z)-point(y-.0001,z)).cross(point(y,z+.0001)-point(y,z-.0001)).unit();
}

void screen(Model& m,int k){
    constexpr double levels[]={1.271,1.518,1.946,2.318,2.714,glassLow,glassHigh,eave};
    auto width=[&](int n){
        if(n==0)return 0.;
        if(n<=20)return k*(.103+1.254*(n-1)/19.);
        return k*(1.65-shoulder+shoulder*std::sin((n-21)*pi/18.));
    };
    // The white stripe folds around the cheeks. The black mask above
    // it wraps in a continuous strip all the way to the side windows.
    for(int i=0;i<30;i++){
        double a=width(i),b=width(i+1);
        if(a>b)std::swap(a,b);
        for(int j=0;j<7;j++){
            double z=levels[j],u=levels[j+1];
            Surface mat=j==0?Body:j==1?CabBlue:j==2?Stripe:
                        j==5 && i>0 && i<20?Glazing:Seal;
            m.smooth(mat,point(a,z),point(b,z),point(b,u),point(a,u),
                     normal(a,z),normal(b,z),normal(b,u),normal(a,u));
        }
        if(i<28){
            m.beam(Seal,point(a,3.591,.022),point(b,3.591,.022),.094,.044);
            m.beam(Paint,point(a,3.627,.03),point(b,3.627,.03),.137,.047);
        }
        // A separate raised cab crown, with a shallow centre trough.
        auto top=[](double y,double t){
            const double q=std::abs(y)/1.65;
            const double h=.368*(1.-std::pow(q,4.74))-.009*std::pow(1.-q,4.);
            double x=point(y,eave).x;
            const double bulge=std::min(1.,3.59*t);
            return V{std::lerp(x,-cabEnd,t),y,eave+h*std::sin(pi*.5*std::pow(bulge,.729))};
        };
        auto n=[&](double y,double t){
            const V dy=top(y+.0001,t)-top(y-.0001,t);
            const V dt=top(y,t+.0001)-top(y,std::max(0.,t-.0001));
            return dy.cross(dt).unit();
        };
        for(int j=0;j<16;j++){
            const double u=j*j/256.,v=(j+1)*(j+1)/256.;
            m.smooth(Paint,top(a,u),top(b,u),top(b,v),top(a,v),n(a,u),n(b,u),n(b,v),n(a,v));
        }
    }
    double y=k*1.65;
    constexpr double d=gate-halfDoor;
    for(int j=0;j<7;j++){
        const double z=levels[j],h=levels[j+1];
        const V a=point(y,z),b=point(y,h);
        V c={-d,y,h},f={-d,y,z};
        if(j<1)m.quad(Body,a,b,c,f);
        else{
            const V v=a-V{.129,0,0},w=b-V{.129,0,0};
            m.quad(j<2?CabBlue:j==2?Stripe:Seal,a,b,w,v);
            if(j!=5)m.quad(j>=4?Seal:Paint,v,w,c,f);
            else{
                const V q={-2.631,y,h},p={-2.631,y,z};
                m.quad(Glazing,v,w,q,p);m.quad(Paint,p,q,c,f);
                m.beam(Seal,p,q,.071,.05);
            }
        }
    }
    m.box(Seal,{-2.104,y,3.177},{.056,.027,.784});
    m.box(Seal,{-2.082,y,2.756},{1.286,.042,.084});
    m.box(Seal,{-2.084,y,3.557},{1.269,.042,.081});
    m.box(Iron,{-2.091,y+k*.026,2.74},{1.196,.016,.027});
    V p=point(k*.087,2.779,.013),q=point(k*.087,3.55,.013);
    m.beam(Iron,p,q,.023,.021);
    m.beam(Iron,point(k*.056,2.68,.046),point(k*1.332,2.68,.046),.042,.037);
    // A small original peach badge on the shoulder.
    V at={-2.083,k*1.664,2.569};
    auto peach=[&](double t){
        double x=.076*std::sin(t)*(.84-.16*std::cos(t)),z=.081*std::cos(t)-.019*std::cos(t*2.);
        return at+V{x,.005*k,z};
    };
    for(int j=0;j<19;j++)m.triangle(Carmine,at,peach(j*2.*pi/19.),peach((j+1)*2.*pi/19.));
    m.triangle(Moss,at+V{0,0,.058},at+V{-.12,.003*k,.104},at+V{-.044,0,.057});
    for(int j:{-1,1}){
        for(int i=0;i<2;i++)
            m.box(Stripe,at+V{.178*j,.003*k,.016+i*.043},{.141,.014,.023});
    }
}

// Recess the buckets into the sloping lower cheeks. Build the trim,
// dark markers and active lamp faces on the same local plane.
void lamp(Model& m,int k,bool rear){
    V o=point(k*.953,2.126,.007);
    const V n=V{1,.027*k,.384}.unit(),right=V{-.027*k,1,0}.unit(),up=n.cross(right);
    auto lens=[&](Surface c,double w,double h,double x){
        auto p=[&](int j){
            const int side=j/6;
            const double t=pi*((side-2)*.5+(j%6)*.1);
            return o+n*x+right*((side==1||side==2?1:-1)*(w*.5-.049)+.049*std::cos(t))+
                         up*((side>=2?1:-1)*(h*.5-.049)+.049*std::sin(t));
        };
        for(int j=0;j<24;j++)m.triangle(c,o+n*x,p(j),p((j+1)%24));
    };
    lens(Zinc,.71,.316,0);
    lens(Iron,.677,.286,.006);
    lens(Seal,.642,.246,.012);
    for(bool red:{false,true}){
        V a=o+n*.013+right*((red?.14:-.136)*k);
        m.tube(Iron,a,a+n*.004,.112,17);
        m.tube(red?CabSlate:Silver,a+n*.003,a+n*.008,.098,17);
        m.tube(red?Copper:rear?Alloy:Light,a+n*.007,a+n*.014,.085,17);
        if(!red&&!rear)m.lamps.push_back({a+n*.014,.093});
        for(int i=-2;i<=2;i++){
            V c=a+n*.017+right*(.029*i);
            m.beam(red?Seal:Silver,c-up*.061,c+up*.061,.003,.005);
        }
    }
    V a=point(k*.811,1.949,.025),b=point(k*.811,1.574,.023);
    m.tube(CabSlate,a,b,.014,6);
    m.tube(Body,b,b+V{-.029,0,-.031},.027,6);
}

void apron(Model& m,int k){
    auto p=[&](double d,double y,double z){return V{-d,k*y,z};};
    // Tapered lower skirt, cut out around the automatic coupler.
    m.quad(Alloy,p(.539,.298,.535),p(.598,1.369,.535),p(.589,1.618,1.273),p(.513,.298,1.273));
    m.quad(Alloy,p(.598,1.369,.535),p(1.514,1.386,.535),p(2.136,1.618,1.273),p(.589,1.618,1.273));
    m.quad(Alloy,p(.513,.298,1.273),p(.513,.298,.966),p(.506,0,.966),p(.506,0,1.273));
    m.box(Iron,p(.676,.141,.823),{.063,.31,.372});
    m.box(CabSlate,p(.561,.689,1.247),{.257,1.273,.041});
    m.quad(Iron,p(.634,0,.469),p(.699,1.287,.469),p(1.096,1.183,.161),p(1.023,0,.161));
    m.quad(CabSlate,p(.699,1.287,.469),p(1.096,1.183,.161),p(1.391,1.173,.171),p(1.432,1.287,.501));
    m.box(CabSlate,p(1.202,.716,.644),{.114,.081,.876});
    m.beam(Zinc,p(1.019,0,.166),p(1.087,1.181,.166),.066,.048);
    m.tube(CabSlate,p(.617,.828,.944),p(.442,.828,.944),.086,13);
    m.tube(Alloy,p(.447,.828,.944),p(.376,.828,.944),.066,12);
    m.tube(Silver,p(.411,.84,.991),p(.398,.984,1.074),.022,7);
    auto pipe=[&](double t){
        return p(.382-.141*std::sin(t*pi),.828-.674*t,.947-.428*std::sin(t*pi*.578));
    };
    for(int j=0;j<16;j++)m.tube(j==1||j==14?Iron:Rubber,pipe(j/16.),pipe((j+1)/16.),j==1||j==14?.047:.033,8);
    for(double y:{.392,1.281})for(double z:{.651,1.146}){
        m.tube(CabSlate,p(.621,y,z),p(.518,y,z),.024,7);
        m.tube(Zinc,p(.518,y,z),p(.51,y,z),.017,6);
    }
}
}

void gangwayDoor(Model& m,int k,double d,Surface trim){
    panes::Field field;
    field.light(d,2.808,.449,.914,.071);
    field.build(m,k,Paint,CabSlate,[](double){return 1.65;},d-halfDoor,d+halfDoor,1.343,3.479,{},.091,0.,.031);
    for(double x:{d-halfDoor+.026,d+halfDoor-.022})
        m.box(trim,{-x,1.666*k,2.407},{.024,.019,2.122});
    for(double z:{1.41,2.266})m.box(trim,{-d,k*1.668,z},{.623,.026,.031});
    m.box(CabSlate,{-d+.211,1.671*k,2.174},{.133,.027,.115});
    m.box(Silver,{-d+.181,1.702*k,2.171},{.137,.033,.023});
}

void efCab(Model& m,const Spec&,bool rear){
    for(int k:{-1,1}){
        screen(m,k);
        lamp(m,k,rear);
        apron(m,k);
        if(rear||k<0)gangwayDoor(m,k,gate);
        m.box(Paint,{-3.555,k*1.584,2.455},{.208,.128,2.371});
        m.box(Paint,{-3.091,k*1.589,3.558},{.831,.122,.141});
        for(int side:{-1,1}){
            double x=-gate+side*halfDoor;
            m.box(Seal,{x,k*1.541,2.396},{.042,.118,2.168});
            m.box(Silver,{x,k*1.659,2.396},{.017,.026,2.153});
            m.tube(CabBlue,{x+side*.066,k*1.736,1.361},{x+side*.066,k*1.736,3.151},.016,7);
            for(double z:{1.372,3.137})m.tube(CabBlue,{x+side*.066,k*1.636,z},{x+side*.066,k*1.736,z},.017,7);
        }
        m.box(Body,{-gate,k*1.569,1.31},{.754,.214,.078});
        m.box(CabSlate,{-gate,k*1.677,1.326},{.687,.194,.04});
        for(double z:{.569,.836,1.102}){
            m.box(CabSlate,{-gate,k*1.425,z},{.531,.188,.048});
            m.box(Alloy,{-gate,k*1.518,z+.016},{.531,.029,.017});
        }
        for(int j:{-1,1})m.tube(Iron,{-gate+j*.249,k*1.417,.562},{-gate+j*.249,k*1.417,1.312},.023,7);
        m.box(CabBlue,{-1.819,k*1.617,3.603},{1.742,.098,.058});
    }
    m.box(Alloy,{-gate,1.724,1.297},{.824,.635,.046});
    m.box(Carpet,{-2.251,0,1.286},{2.914,3.047,.084});
    m.box(CabSlate,{-3.647,0,2.49},{.077,3.119,2.606});
    m.box(Console,{-2.583,0,3.607},{2.161,3.061,.109});
    m.box(Iron,{-1.57,0,3.579},{.431,3.125,.114});
    m.box(Seal,{-1.079,0,2.717},{.412,3.094,.127});
    m.box(CabSlate,{-.955,0,2.034},{.342,3.16,1.274});
    Model plate;
    numberPlate(plate,{},{1,0,0},{0,1,0},"EF210-2",.132,Stripe,Seal,false);
    const V n=V{1,.027,.384}.unit(),right=V{-.027,1,0}.unit();
    m.mount(plate,{point(.861,2.494,.008),n,right,n.cross(right)});
    m.tube(Iron,{-.496,-1.186,1.278},{-.496,1.186,1.278},.022,7);
    m.box(Iron,{-.343,0,.815},{.672,.227,.174});
    m.box(Iron,{-.186,0,.81},{.335,.379,.284});
    m.box(Seal,{-.016,-.018,.822},{.031,.199,.154});
    m.tube(Rust,{-.104,.143,.683},{-.104,.143,1.013},.063,12);
    m.tube(Iron,{-.171,-.167,.672},{-.171,-.167,.972},.072,13);
    m.tube(Zinc,{-.104,.146,.967},{-.104,.146,1.087},.016,8);
    m.tube(CabSlate,{-.106,.143,1.051},{-.291,.709,1.102},.013,6);
    m.tube(CabSlate,{-.291,.709,1.102},{-.54,.754,1.161},.013,6);
}

namespace {
// Recessed rounded pockets in the equipment room. The pair of half
// height louvers is just behind the first intake on the driver's side.
void inlet(Model& m,double d,double z,int k,double length,double height,bool glass=false){
    auto end=[&](double inset){
        const double a=length*.5-inset,b=height*.5-inset,r=.102-inset*.51;
        return panes::rounded({{-a,-b},{a,-b},{a,b},{-a,b}},r,4);
    };
    const auto outer=end(0.),lip=end(.029),inner=end(.053);
    auto p=[&](panes::P a,double y){return V{-d+a.d,k*y,z+a.z};};
    for(size_t j=0;j<outer.size();j++){
        int l=(j+1)%outer.size();
        m.quad(Iron,p(outer[j],1.646),p(outer[l],1.646),p(lip[l],1.671),p(lip[j],1.671));
        m.quad(CabSlate,p(lip[j],1.671),p(lip[l],1.671),p(inner[l],1.672),p(inner[j],1.672));
        m.triangle(Seal,{-d,k*1.657,z},p(inner[j],1.672),p(inner[l],1.672));
        if(glass)m.triangle(Glazing,{-d,k*1.681,z},p(inner[j],1.678),p(inner[l],1.678));
    }
    if(glass)return;
    for(double x:{-.3,0.,.3})m.box(Iron,{-d+x*length,k*1.681,z},{.019,.027,height-.117});
    int lines=int((height-.102)/.068);
    for(int i=0;i<lines;i++){
        double h=z+(i-.5*(lines-1))*.068;
        m.box(CabSlate,{-d,1.697*k,h},{length-.121,.028,.038});
        m.box(Alloy,{-d,1.711*k,h+.017},{length-.122,.009,.006});
    }
}
void sideWall(Model& m,int k){
    auto p=[&](double d,double y,double z){return V{k==1?-d:d-18.2,k*y,z};};
    const double w=18.2-2*cabEnd;
    m.box(Body,p(9.1,1.572,2.435),{w,.154,2.35});
    m.box(Paint,p(9.1,1.652,3.362),{w,.017,.494});
    m.box(Body,p(9.1,1.577,1.284),{w,.161,.129});
    m.box(Silver,p(9.1,1.663,3.581),{w,.024,.052});
    m.box(Iron,p(9.1,1.552,1.264),{w,.087,.167});
    // Blue frame behind the front cab, steel service door ahead of the rear.
    for(int sign:{-1,1}){
        const double x=sign>0?cabEnd+.15:14.316;
        m.quad(Paint,p(x-.154,1.661,3.117),p(x+.283,1.661,3.117),p(x-.036,1.661,1.411),p(x-.161,1.661,1.411));
        for(double z:{1.354,3.453})m.box(Iron,p(x,1.691,z),{.098,.073,.086});
        for(int j:{-1,1})m.tube(Iron,p(x+j*.068,1.721,1.33),p(x+j*.068,1.721,3.517),.014,6);
        for(int i=0;i<8;i++){
            double z=1.41+i*.294;
            m.tube(CabBlue,p(x-.078,1.729,z),p(x+.078,1.729,z),.014,6);
        }
    }
    for(double a:{13.461,14.135})m.box(CabSlate,p(a,1.671,2.422),{.019,.028,2.069});
    for(double z:{1.387,3.467})m.box(CabSlate,p(13.798,1.671,z),{.691,.023,.021});
    m.box(Body,p(13.798,1.666,3.329),{.659,.018,.255});
    m.box(Seal,p(13.57,1.683,2.238),{.108,.024,.151});
    m.box(Zinc,p(13.599,1.697,2.273),{.115,.032,.028});
    if(k==1){
        inlet(m,4.953,2.862,k,1.305,.922);
        inlet(m,6.508,3.041,k,1.169,.537);
        inlet(m,6.508,2.371,k,1.169,.537);
        inlet(m,11.948,2.186,k,1.512,.819);
    }else{
        inlet(m,18.2-5.034,2.181,k,1.473,.818);
        inlet(m,18.2-11.552,3.062,k,1.128,.537);
        inlet(m,18.2-11.552,2.393,k,1.128,.537);
        inlet(m,18.2-12.799,2.864,k,1.039,.921);
    }
    if(k==1){
        for(double d:{7.691,9.589,11.481,12.735})inlet(m,d,3.153,k,.552,.438,true);
    }else{
        for(double d:{5.074,6.838,8.624,10.273})inlet(m,18.2-d,3.153,k,.552,.438,true);
    }
    // Fictional depot monogram, with a long white spear below.
    V normal={0,double(k),0},right={-double(k),0,0};
    numberPlate(m,p(9.538,1.666,2.348),normal,right,"KAI",.615,Stripe,Body,false);
    m.quad(Stripe,p(7.126,1.674,1.691),p(10.094,1.674,1.748),p(10.094,1.674,1.633),p(7.126,1.674,1.672));
    m.triangle(Stripe,p(10.094,1.674,1.748),p(10.094,1.674,1.633),p(11.571,1.674,1.706));
    numberPlate(m,p(13.817,1.67,1.899),normal,right,"EF210-2",.084,Stripe,Body,false);
    for(double x:{6.611,11.624}){
        m.box(CabSlate,p(x,.78,.836),{1.256,.704,.743});
        m.box(Iron,p(x,1.157,.834),{1.196,.064,.644});
        for(int j=0;j<9;j++)
            m.box(CabSlate,p(x,1.199,.609+.056*j),{1.116,.046,.029});
        m.tube(Iron,p(x-.503,.838,1.106),p(x+.53,.838,1.106),.128,9);
        m.box(Alloy,p(x-.271,1.192,.521),{.241,.021,.071});
    }
}
}

void efBody(Model& m,const Spec&){
    m.box(CabSlate,{-9.1,0,1.277},{14.972,3.061,.145});
    m.box(Iron,{-9.1,0,2.499},{10.817,2.925,2.268});
    for(int k:{-1,1}){
        sideWall(m,k);
        for(double d:{cabEnd,18.2-cabEnd}){
            m.box(Body,{-d,.413*k,3.645},{.091,2.148,.511});
            m.box(Paint,{-d,1.415*k,3.611},{.036,.393,.126});
        }
        for(double d:{4.284,9.214,13.918})
            m.box(Zinc,{-d,k*1.464,3.626},{.613,.244,.112});
        m.box(Zinc,{-9.1,k*1.532,3.64},{10.706,.147,.049});
        m.box(Body,{-9.1,k*1.187,3.701},{10.631,.561,.226});
        m.box(Iron,{-9.1,k*1.466,3.732},{9.984,.057,.132});
        for(int j=0;j<92;j++){
            double x=-4.202-.107*j;
            m.box(CabSlate,{x,1.501*k,3.729},{.044,.026,.12});
        }
        for(double x:{-4.461,-6.942,-9.157,-11.623,-13.497})
            m.box(Alloy,{x,1.47*k,3.71},{.057,.104,.191});
    }
    m.box(CabSlate,{-9.1,0,3.717},{10.811,2.137,.157});
    for(double d:{4.636,7.486,10.714,13.564})
        m.box(Alloy,{-d,0,3.797},{1.836,2.121,.055});
    for(int j=-2;j<=2;j++)m.box(Body,{-9.1,.217*j,3.828},{3.256,.151,.064});
    // Pair of PS22D lower-frame crossover collectors.
    for(double d:{4.867,13.333})freightCollector(m,d,false);
    for(double d:{6.542,11.658}){
        m.box(Iron,{-d,-.773,3.879},{.499,.424,.184});
        for(int i=0;i<7;i++){
            double z=3.995+i*.056;
            m.tube(CabSlate,{-d,-.773,z},{-d,-.773,z+.058},.065,9);
            m.tube(Silver,{-d,-.773,z},{-d,-.773,z+.027},.131,10);
        }
    }
    m.tube(Iron,{-6.545,-.773,4.362},{-11.655,-.773,4.362},.026,8);
}
}
