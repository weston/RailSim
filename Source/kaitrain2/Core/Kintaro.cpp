#include "Kintaro.h"
#include "Koki.h"
#include "NumberPlate.h"
#include "CoachPanes.h"

namespace rail::kintaro {
namespace {
constexpr double sill=2.579,header=3.359,brow=3.413,top=3.711;
constexpr double gate=2.652,corner=1.441,wall=1.65,end=3.123;
constexpr double mid(double a,double b){return (a+b)*.5;}
const char* serial(bool red){return red?"EH500-21":"EH500-3";}
}
V point(double y,double z,double lift){
    const double r=wall-corner;
    const double u=std::clamp((std::abs(y)-corner)/r,0.,1.);
    double x=-.411-r*(1.-std::sqrt(1.-u*u))-.089*std::max(0.,z-2.53);
    if(z>brow)x-=.031*(z-brow)+.132*std::pow((z-brow)/(top-brow),2.4);
    return {x+lift,y,z};
}
namespace {
V normal(double y,double z){
    return (point(y+.0001,z)-point(y-.0001,z)).cross(point(y,z+.0001)-point(y,z-.0001)).unit();
}
void lamp(Model& m,V o,int k,bool upper,bool rear){
    const V n=upper?V{1,0,.35}.unit():V{1,0,0},right={0,1,0},up=n.cross(right);
    auto p=[&](double x,double y,double z){return o+n*x+right*y+up*z;};
    auto light=[&](double y,bool marker){
        m.tube(Seal,p(.017,y,0),p(.054,y,0),.114,20);
        m.tube(marker?CabSlate:Alloy,p(.048,y,0),p(.064,y,0),.103,20);
        m.tube(marker?Rust:Silver,p(.063,y,0),p(.071,y,0),.088,20);
        m.tube(marker?Copper:rear?Zinc:Light,p(.068,y,0),p(.076,y,0),.079,20);
        if(!rear && !marker)m.lamps.push_back({p(.076,y,0),.078,n});
        for(int i=-2;i<=2;i++){
            double d=i*.028;
            m.beam(marker?CabSlate:Silver,p(.078,y+d,-.054),p(.078,y+d,.054),.003,.006);
        }
    };
    auto plate=[&](Surface mat,double w,double h,double lift){
        auto border=panes::rounded({{-w,-h},{w,-h},{w,h},{-w,h}},upper?.027:.061,5);
        for(size_t i=0;i<border.size();i++){
            auto a=border[i],b=border[(i+1)%border.size()];
            m.triangle(mat,p(lift,0,0),p(lift,a.d,a.z),p(lift,b.d,b.z));
            m.quad(mat,p(lift,a.d,a.z),p(lift,b.d,b.z),p(lift-.023,b.d,b.z),p(lift-.023,a.d,a.z));
        }
    };
    if(upper){
        plate(Seal,.351,.151,.037);
        plate(Zinc,.327,.137,.052);
        plate(Rubber,.299,.123,.056);
        for(double y:{-.134,.134})light(y,false);
    }else{
        plate(Stripe,.388,.164,.008);
        plate(Silver,.356,.145,.016);
        plate(Seal,.317,.119,.021);
        light(.143*k,true);
        light(-.142*k,false);
    }
}

void front(Model& m,int k,bool red){
    const double z0=red?1.806:1.744,z1=red?2.155:2.191;
    const double levels[]={1.247,1.432,z0,z1,2.412,2.514,sill,header,brow};
    auto width=[&](int i){
        if(!i)return 0.;
        if(i==1)return k*.076;
        if(i==2)return k*.151;
        if(i==3)return k*1.347;
        return k*(corner+(wall-corner)*std::sin(pi*(i-4)/24.));
    };
    auto livery=[&](int j,int i){
        if(j==0)return Body;
        if(j==2 && (!red || i<4))return Stripe;
        if(j==6)return i>0 && i<14?Glazing:Seal;
        if(j>=5 || (!red && j>2))return Seal;
        return Paint;
    };
    for(int i=0;i<16;i++){
        double a=width(i),b=width(i+1);
        if(a>b)std::swap(a,b);
        for(int j=0;j<8;j++){
            double z=levels[j],h=levels[j+1];
            m.smooth(livery(j,i),point(a,z),point(b,z),point(b,h),point(a,h),
                     normal(a,z),normal(b,z),normal(b,h),normal(a,h));
        }
        m.beam(Seal,point(a,brow,.024),point(b,brow,.024),.071,.041);
        // The overhanging rain gutter breaks at the central lamp
        // housings. Taper the outer edges into the curved cantrail.
        auto crown=[](double y,double u){
            double r=std::clamp((std::abs(y)-1.377)/.273,0.,1.);
            double h=(top-brow)*std::sqrt(1.-r*r);
            return V{point(y,brow+h*u).x-.157*u*r,y-.006*y*u,brow+h*u};
        };
        auto n=[&](double y,double t){
            return (crown(y+.0001,t)-crown(y-.0001,t)).cross(crown(y,t+.0001)-crown(y,t-.0001)).unit();
        };
        for(int j=0;j<7;j++){
            double u=j/7.,v=(j+1)/7.;
            if(i==15)continue;
            m.smooth(Paint,crown(a,u),crown(b,u),crown(b,v),crown(a,v),n(a,u),n(b,u),n(b,v),n(a,v));
        }
        V s=crown(a,1.),t=crown(b,1.);
        m.quad(Paint,s,t,{-end,t.y,t.z},{-end,s.y,s.z});
        if(i==15){
            auto p=crown(width(i),1.),q=crown(width(i+1),1.);
            m.triangle(Paint,p,q,point(width(i),brow));
        }
    }
    m.beam(CabSlate,point(k*.066,sill,.012),point(k*.066,header,.012),.024,.025);
    m.beam(Rubber,point(k*.027,brow,.037),point(k*.027,sill,.034),.036,.014);
    m.tube(CabSlate,point(0,2.365,.05),point(1.313*k,2.365,.05),.018,8);
    m.tube(Iron,point(1.313*k,2.365,.051),point(1.35*k,2.365),.019,8);
    for(double u:{.117,1.257})m.box(Iron,point(u*k,2.365,.032),{.067,.024,.051});
    for(double z:{1.466,1.773})
        m.tube(Paint,point(k*1.393,z,.061),point(k*1.393,z,.002),.023,7);
    m.tube(Paint,point(k*1.393,1.466,.061),point(k*1.393,1.773,.061),.018,7);
    m.box(Body,point(.428*k,1.519,.014),{.036,.061,.145});
    constexpr double frontGate=gate-.346;
    auto a=[&](double d,double z){return V{-d,k*wall,z};};
    for(int j=0;j<8;j++){
        double h=levels[j],u=levels[j+1];
        V l=point(k*wall,h),r=point(k*wall,u);
        auto f=red?(j==0?Body:j==6?Glazing:j>=5?Seal:Paint):
                   (j==2?Stripe:j==3?Paint:livery(j,2));
        if(j==2 || j==3){
            V b=a(.992,h),c=a(.992,u);
            m.quad(f,l,b,c,r);
            m.quad(Paint,b,a(frontGate,h),a(frontGate,u),c);
        }else m.quad(f,l,a(frontGate,h),a(frontGate,u),r);
    }
    for(double d:{.989,1.858,2.246})
        m.box(Seal,a(d,2.955),{.063,.042,.808});
    m.box(Paint,a(2.259,2.89),{.082,.062,.999});
    m.box(Seal,a(1.457,3.392),{1.655,.038,.077});
    m.box(Iron,a(1.477,2.519),{1.597,.027,.042});
    numberPlate(m,{-1.532,k*1.665,2.241},{0,double(k),0},{-double(k),0,0},serial(red),.117,Stripe,Paint,false);
    m.box(Body,{-1.739,k*1.656,1.336},{.549,.019,.123});
    m.box(Silver,{-1.744,k*1.674,1.341},{.401,.011,.049});
}

void plough(Model& m,int k){
    auto p=[&](double d,double y,double z){return V{-d,k*y,z};};
    m.quad(CabSlate,p(.576,0,.156),p(.911,1.437,.156),p(.614,1.337,.599),p(.43,0,.598));
    m.quad(Iron,p(.616,1.336,.598),p(1.478,1.378,.556),p(1.332,1.466,.211),p(.911,1.437,.156));
    m.beam(Alloy,p(.567,0,.157),p(.908,1.434,.157),.047,.053);
    m.beam(CabSlate,p(1.15,.916,.24),p(1.15,.916,.86),.087,.206);
    m.box(CabSlate,p(.479,.523,.901),{.137,.483,.69});
    m.box(CabSlate,p(.474,1.058,.901),{.141,.564,.69});
    m.box(CabSlate,p(.471,.14,1.137),{.142,.286,.218});
    m.quad(CabSlate,p(.403,1.34,.556),p(.446,1.421,.556),p(.449,1.62,1.253),p(.403,1.336,1.253));
    m.quad(CabSlate,p(.446,1.421,.556),p(1.142,1.427,.556),p(1.753,1.621,1.253),p(.449,1.62,1.253));
    m.box(Iron,p(.485,.778,.979),{.065,.117,.53});
    m.box(Iron,p(.412,.749,1.232),{.109,1.372,.066});
    for(double y:{.364,.683,1.316})for(double z:{.617,1.149}){
        m.tube(CabSlate,p(.402,y,z),p(.377,y,z),.028,7);
        m.tube(Alloy,p(.377,y,z),p(.367,y,z),.019,6);
    }
    m.tube(CabSlate,p(.496,1.071,.947),p(.312,1.071,.947),.087,11);
    m.tube(Alloy,p(.33,1.071,.947),p(.251,1.071,.947),.068,11);
    m.beam(Silver,p(.267,1.07,1.003),p(.259,1.189,1.117),.029,.043);
    auto hose=[&](double t){
        return p(.262-.158*std::sin(pi*t),1.066-.938*t,.947-.429*std::sin(t*pi*.823)-.083*t);
    };
    for(int j=0;j<19;j++)m.tube(j==1||j==17?Iron:Rubber,hose(j/19.),hose((j+1)/19.),j==1||j==17?.047:.032,7);
    m.tube(Iron,p(.433,1.311,1.221),p(.306,1.311,1.333),.017,7);
    m.tube(Rubber,p(.306,1.311,1.333),p(.298,0,1.333),.015,7);
    m.tube(Iron,p(.29,.492,1.329),p(.289,.492,1.062),.012,7);
    m.tube(CabSlate,p(.289,.492,1.062),p(.105,.21,.958),.011,7);
}
}

void cab(Model& m,bool red,bool rear){
    for(int k:{-1,1}){
        front(m,k,red);
        lamp(m,point((red?.991:1.039)*k,red?1.981:1.967,.002),k,false,rear);
        plough(m,k);
        if(rear||k<0)koki::gangwayDoor(m,k,gate,CabSlate);
        for(int j:{-1,1}){
            double x=-gate+j*.346;
            m.box(Seal,{x,1.57*k,2.409},{.054,.126,2.174});
            m.box(Paint,{x,1.661*k,2.417},{.031,.024,2.166});
            m.tube(Paint,{x+.062*j,k*1.712,1.366},{x+.062*j,k*1.712,3.268},.018,8);
            for(double h:{1.366,2.164,3.267})m.tube(Paint,{x+.062*j,k*1.639,h},{x+.062*j,k*1.713,h},.018,7);
            m.box(CabSlate,{-gate+.248*j,1.428*k,.947},{.049,.124,.747});
        }
        m.box(Body,{-gate,1.589*k,1.295},{.708,.126,.098});
        m.box(CabSlate,{-gate,1.69*k,1.305},{.776,.199,.045});
        for(int n=0;n<3;n++){
            double z=.608+.242*n;
            m.box(Iron,{-gate,1.429*k,z},{.541,.243,.041});
            m.box(Zinc,{-gate,1.549*k,z+.013},{.532,.02,.018});
        }
        m.box(Paint,{-gate,1.59*k,3.454},{.735,.122,.129});
        m.box(Paint,{-end+.065,1.586*k,2.41},{.136,.137,2.324});
        m.box(CabSlate,{-1.873,k*1.631,3.409},{2.356,.093,.046});
        m.box(Paint,{-2.913,k*1.632,3.476},{.426,.063,.113});
        m.box(Paint,{-1.805,k*1.588,3.445},{2.624,.121,.091});
    }
    lamp(m,point(0,3.552,.047),0,true,rear);
    numberPlate(m,point(.827,red?2.263:2.29,.008),{1,0,0},{0,1,0},serial(red),.137,Stripe,Paint,false);
    m.box(Iron,{-.379,.031,.813},{.381,.237,.201});
    m.box(Iron,{-.16,0,.819},{.319,.376,.262});
    m.box(Seal,{-.014,.026,.811},{.034,.206,.166});
    m.tube(Rust,{-.079,.119,.684},{-.079,.119,.968},.076,12);
    m.tube(CabSlate,{-.176,-.126,.669},{-.176,-.126,.998},.073,11);
    m.tube(Silver,{-.092,.13,.945},{-.092,.13,1.043},.019,7);
    // Separate rear wall and roof lining keep daylight out of the
    // equipment room behind the driver's seat.
    m.box(CabSlate,{-3.125,0,2.412},{.071,3.207,2.323});
    m.box(CabMist,{-3.078,0,2.337},{.039,.724,2.002});
    m.box(Carpet,{-1.813,0,1.292},{2.744,3.156,.097});
    m.box(CabSlate,{-gate,1.785,1.278},{.764,.399,.052});
    m.box(Console,{-1.922,0,3.454},{2.493,3.147,.112});
    m.box(CabSlate,{-.536,0,1.954},{.24,3.007,1.229});
    m.box(Seal,{-.743,0,2.532},{.507,3.101,.077});
    m.box(CabSlate,{-.803,0,3.399},{.412,3.205,.083});
    for(double y:{-.833,.833}){
        m.box(Seal,{-.815,y,3.37},{.168,1.249,.097});
        m.box(Iron,{-.894,y,3.341},{.019,1.247,.031});
    }
}

namespace {
void side(Model& m,int k,bool rear){
    auto p=[&](double d,double z,double y=1.65){return V{-d,k*y,z};};
    double c=mid(unit,end),w=unit-end;
    m.box(Body,p(c,2.334,1.566),{w,.168,2.171});
    m.box(Paint,p(c,3.237,1.651),{w,.011,.366});
    const double bend=6.271;
    m.quad(Paint,p(end,1.431,1.659),p(bend-1.859,1.431,1.659),p(bend,3.056,1.659),p(end,3.056,1.659));
    m.quad(Paint,p(end,3.052,1.66),p(bend,3.052,1.66),p(bend,3.397,1.66),p(end,3.397,1.66));
    m.box(Body,p(c,1.341,1.577),{w,.18,.19});
    m.box(Iron,p(c,1.249,1.603),{w,.109,.037});
    m.box(Paint,p(c,3.457,1.568),{w,.168,.169});
    m.box(CabSlate,p(c,3.414,1.661),{w,.04,.04});
    for(double x:{3.818,4.888}){
        m.box(Seal,p(x,3.129,1.671),{.806,.046,.317});
        for(int j:{-1,1}){
            m.box(CabSlate,p(x+j*.188,3.129,1.703),{.356,.027,.269});
            m.box(Glazing,p(x+j*.188,3.129,1.732),{.325,.025,.228});
        }
    }
    auto vent=[&](double d,double length){
        m.box(CabSlate,p(d,2.722,1.662),{length,.043,1.24});
        m.box(Seal,p(d,2.722,1.681),{length-.031,.029,1.188});
        for(int i=0;i<18;i++){
            double h=2.173+.0646*i;
            m.box(Iron,p(d,h,1.689),{length-.052,.046,.036});
            m.box(h<3.047?CabSlate:Paint,p(d,h+.016,1.716),{length-.049,.013,.016});
        }
        m.box(CabSlate,p(d,2.722,1.717),{.024,.022,1.189});
    };
    for(double d:{6.866,7.519})vent(d,.621);
    if(rear)vent(11.275,.963);
    const V n={0,double(k),0},right={-double(k),0,0};
    // An original lightning flash on the lead half, and a cream
    // depot monogram on the other. Both read in the running direction.
    if(rear){
        numberPlate(m,p(9.073,2.413,1.673),n,right,"KAI",.757,Stripe,Body,false);
        m.quad(Stripe,p(7.189,1.691,1.663),p(9.134,1.758,1.663),p(10.946,1.691,1.663),p(9.134,1.624,1.663));
    }else{
        auto a=[&](double x,double h){return p(10.325+k*x,h,1.679);};
        for(int j=0;j<27;j++){
            double u=j*2*pi/27.,v=(j+1)*2*pi/27.;
            m.triangle(Paint,p(10.325,2.3,1.676),a(.391*std::cos(u),2.3+.391*std::sin(u)),a(.391*std::cos(v),2.3+.391*std::sin(v)));
        }
        m.triangle(Yellow,p(10.325-.274*k,2.139,1.692),p(10.325+.094*k,2.153,1.692),p(10.325+.173*k,2.864,1.692));
        m.triangle(Yellow,p(10.325-.052*k,2.355,1.692),p(10.325+.302*k,2.355,1.692),p(10.325-.097*k,1.812,1.692));
        numberPlate(m,p(10.325,1.745,1.678),n,right,"KINTARO",.143,Stripe,Body,false);
    }
    numberPlate(m,p(3.569,1.688,1.669),n,right,rear?"2":"1",.092,Stripe,Paint,false);
    for(double d:{3.269,11.846}){
        m.box(Body,p(d,1.659,1.675),{.29,.02,.212});
        m.box(Stripe,p(d,1.681,1.688),{.142,.013,.061});
    }
    m.box(Body,p(6.164,.82,1.16),{2.345,.508,.746});
    for(double d:{5.521,6.129,6.787}){
        m.box(Alloy,p(d,.814,1.433),{.581,.045,.706});
        m.box(CabSlate,p(d-.183,.844,1.466),{.046,.027,.124});
        for(double h:{.541,1.122})m.box(Iron,p(d+.255,h,1.471),{.057,.053,.037});
    }
    for(int i=0;i<9;i++)m.box(CabSlate,p(5.538,.571+.045*i,1.465),{.368,.021,.021});
    m.tube(Iron,p(5.612,.611,.861),p(7.002,.611,.861),.191,12);
    for(double d:{4.653,7.761,11.277}){
        m.tube(CabSlate,p(d,1.22,1.357),p(d,.979,1.359),.039,8);
        m.box(Iron,p(d,.944,1.363),{.254,.178,.099});
    }
}
}

void body(Model& m,bool rear){
    for(int k:{-1,1}){
        side(m,k,rear);
        auto p=[&](double d,double angle){
            return V{-d,k*(1.377+.263*std::cos(angle)),brow+.298*std::sin(angle)};
        };
        for(int j=0;j<10;j++){
            double a=j*pi/20.,b=(j+1)*pi/20.;
            auto n=[&](double t){return V{0,k*std::cos(t),std::sin(t)};};
            m.smooth(Paint,p(end,a),p(end,b),p(unit,b),p(unit,a),n(a),n(b),n(b),n(a));
        }
        m.box(CabSlate,{-7.589,1.233*k,3.711},{8.961,.087,.053});
        for(double d:{4.915,7.673,10.436}){
            m.box(Body,{-d,1.408*k,3.68},{.31,.286,.039});
            for(double x:{d-.094,d+.094})m.box(Iron,{-x,1.419*k,3.706},{.047,.056,.031});
        }
        // Flexible connection over the centre coupling. Leave each
        // shroud on its own half so the elbows open on curves.
        m.box(Seal,{-12.283,.699*k,2.321},{.438,.265,2.043});
        for(int j=0;j<6;j++){
            double x=-12.117-.064*j;
            m.box(CabSlate,{x,.829*k,2.336},{.026,.137,2.042});
            m.box(Rubber,{x,.423*k,3.358},{.031,.881,.073});
        }
        for(double h:{1.693,2.053,2.313}){
            m.tube(Iron,{-12.064,1.118*k,h}, {-12.247,1.118*k,h},.061,9);
            m.tube(Rubber,{-12.218,1.118*k,h}, {-12.504,1.119*k,h-.123},.041,9);
        }
    }
    m.box(CabSlate,{-6.8,0,1.26},{10.647,3.124,.169});
    m.box(CabSlate,{-6.138,0,.909},{2.564,1.763,.656});
    m.box(Body,{-7.613,0,2.437},{8.974,3.005,2.343});
    m.box(Body,{-7.61,0,3.648},{8.98,2.776,.126});
    m.box(Rubber,{-12.263,0,2.25},{.467,1.332,2.163});
    m.box(Iron,{-12.206,0,.881},{.653,.429,.226});
    for(double d:{6.306,8.522,10.728}){
        m.box(CabSlate,{-d,0,3.723},{2.142,2.317,.029});
        m.box(Alloy,{-d,0,3.772},{2.059,2.18,.074});
        for(double x:{d-.863,d+.863})m.box(Zinc,{-x,0,3.823},{.061,2.172,.027});
    }
    m.box(Iron,{-1.316,0,3.771},{.964,1.491,.116});
    m.box(Alloy,{-1.309,0,3.851},{.967,1.493,.081});
    for(int i=0;i<7;i++)m.box(CabSlate,{-.819,0,3.756+i*.017},{.027,1.351,.008});
    for(int k:{-1,1}){
        V p={-1.324,1.082*k,3.713};
        m.tube(Iron,p,p+V{0,0,.089},.059,8);
        m.tube(CabSlate,p+V{-.232,0,.111},p+V{.133,0,.111},.059,9);
        m.tube(Seal,p+V{.127,0,.111},p+V{.166,0,.111},.079,9);
    }
    // Glazed porcelain standoffs and copper bus on the high voltage side.
    for(int i=0;i<5;i++){
        double x=-5.48-i*1.379;
        m.box(CabSlate,{x,.637,3.845},{.364,.41,.073});
        for(int j=0;j<7;j++){
            double z=3.875+j*.043;
            m.tube(CabTurquoise,{x,.637,z},{x,.637,z+.045},.07,10);
            m.tube(CabTurquoise,{x,.637,z},{x,.637,z+.021},.116,11);
        }
        m.tube(Iron,{x,.637,4.147},{x,.637,4.227},.093,10);
    }
    m.tube(CabSlate,{-4.617,.637,4.218},{-11.299,.637,4.218},.023,8);
    m.box(Iron,{-7.717,-.493,3.863},{1.933,.793,.112});
    for(int j=0;j<4;j++){
        m.tube(CabSlate,{-7.138,-.731+.188*j,3.871},{-7.138,-.731+.188*j,4.129},.076,9);
        m.tube(Zinc,{-7.138,-.731+.188*j,4.119},{-8.106,-.731+.188*j,3.977},.019,7);
    }
}
}
