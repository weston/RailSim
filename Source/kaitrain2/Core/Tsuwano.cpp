#include "Yamaguchi.h"
#include "NumberPlate.h"

namespace rail::yama {
namespace {
constexpr V up={0,0,1};
void badge(Model& m,V c,bool tail){
    const double k=tail?-1.:1.;
    V face={k,0,0},right={0,k,0};
    m.tube(Iron,c-face*.044,c,.377,56);
    m.tube(Stripe,c,c+face*.02,.372,56);
    m.tube(tail?Moss:CabBlue,c+face*.019,c+face*.028,.353,56);
    m.tube(Yellow,c+face*.027,c+face*.033,.332,52);
    auto p=[&](double x,double z,double t=.041){return c+right*x+up*z+face*t;};
    // Own design for the yellow excursion plate. Three herons in
    // flight above the pass, picked out in dark blue enamel.
    auto bird=[&](double x,double z,double r,Surface s){
        auto q=[&](double a,double b){return p(x+a*r,z+b*r);};
        for(int j:{-1,1}){
            m.quad(s,q(j*.03,-.018),q(j*.64,.421),q(j, .344),q(j*.562,.252));
            m.triangle(s,q(j*.55,.268),q(j*.11,-.105),q(-j*.088,.083));
        }
        m.triangle(s,q(.014,-.323),q(-.129,.178),q(.104,.166));
        m.triangle(s,q(-.049,.099),q(.032,.257),q(.192,.184));
    };
    bird(-.095,.164,.151,CabBlue);
    bird(.112,.092,.113,CabBlue);
    bird(.157,.221,.091,CabBlue);
    Surface blue=tail?Moss:CabBlue;
    m.quad(blue,p(-.299,-.107),p(-.198,-.007),p(-.087,-.062),p(.302,-.107));
    m.triangle(blue,p(-.145,-.11),p(.159,-.008),p(.307,-.11));
    numberPlate(m,p(0,-.167),face,right,"YAMAGUCHI",.057,blue,Yellow,false);
    numberPlate(m,p(0,-.245),face,right,"SL",.052,blue,Yellow,false);
    for(int j=0;j<12;j++){
        V b=right*std::sin(j*pi/6.)+up*std::cos(j*pi/6.);
        m.tube(Zinc,c+b*.363+face*.017,c+b*.363+face*.026,.008,6);
    }
}

void shield(Model& m,int k){
    auto p=[k](double d,double z,double y=1.274){return V{-d,k*y,z};};
    // A tall folded edge curves into the upper tie. The tapered lower
    // half of the plate finishes above the air compressor.
    V a=p(.49,1.499),b=p(.49,3.443),c=p(3.791,3.612),d=p(3.755,2.374),e=p(1.661,1.495);
    m.quad(Paint,a,b,d,e);
    m.triangle(Paint,b,c,d);
    m.tube(Paint,e,a,.018,7);
    m.tube(Iron,d,e,.024,9);
    m.tube(Iron,d,c,.017,8);
    V upper=p(.698,3.654);
    m.triangle(Paint,b,c,upper);
    for(int j=0;j<14;j++){
        auto r=[&](int i){return p(.698-.208*std::cos(i*pi/28),3.443+.211*std::sin(i*pi/28));};
        if(j)m.triangle(Paint,b,r(j),r(j+1));
        m.tube(Iron,r(j),r(j+1),.021,8);
    }
    m.tube(Iron,a,b,.022,8);
    m.tube(Stripe,p(.495,3.449),p(.699,3.665),.013,7);
    m.beam(Paint,upper,p(3.791,3.612),.064,.047);
    m.beam(Paint,p(.492,2.51,1.286),p(3.775,2.692,1.286),.029,.031);
    for(double l:{1.957,2.496,3.138,3.459}){
        m.box(BoilerBlack,p(.483,l,1.258),{.057,.072,.052});
    }
    m.tube(Stripe,p(.444,1.731),p(.444,2.449),.015,8);
    m.tube(Paint,p(.458,2.445),p(.592,2.445),.02,8);
    m.tube(Paint,p(.491,3.603),p(1.494,3.391,.519),.022,8);
    m.tube(Iron,p(.574,3.652),p(.992,3.697,.151),.021,9);
    m.tube(Iron,p(.984,3.694,.178),p(1.062,3.637,.134),.035,8);
    for(int i=0;i<14;i++){
        V t=p(.756+.212*i,3.603-.004*i,1.268);
        m.tube(Iron,t,t+V{0,.033*k,0},.011,6);
    }
    for(double l:{1.254,1.662,3.414}){
        double z=l>2.?2.66:1.931;
        m.beam(Iron,p(l,z),p(l,z+.006,.652),.037,.041);
    }
}

void tender(Model& m,const Spec& s,int k){
    auto p=[&](double d,double z,double y=1.379){return V{d-s.length(),k*y,z};};
    for(int i=0;i<29;i++){
        for(double h:{1.182,2.418}){
            V a=p(.342+i*.202,h,1.369);
            m.tube(Iron,a,a+V{0,k*.03,0},.012,7);
        }
    }
    for(double x:{1.535,4.967}){
        V a=p(x,1.709);
        m.box(BoilerBlack,a,{.131,.022,.131});
        m.tube(Body,a,a+V{0,k*.026,0},.036,10);
    }
    for(double h:{1.244,2.519})
        m.box(Iron,p(3.129,h),{5.792,.014,.014});
    m.box(BoilerBlack,p(5.709,1.911),{.226,.041,.423});
    numberPlate(m,p(5.709,2.037,1.403),{0,double(k),0},{-double(k),0,0},"KT",.064,Linen,Body,false);
    for(double h:{1.896,1.853,1.811,1.769})
        m.box(CabMist,p(5.704,h,1.407),{.147,.008,.01});
    V lamp=p(.219,2.336,.934);
    m.tube(Paint,lamp+V{.179,0,0},lamp,.115,13);
    m.tube(Carmine,lamp,lamp-V{.027,0,0},.087,14);
}
}

void nameboard(Model& m,bool tail){
    badge(m,tail?V{-span-.021,0,1.996}:V{-.353,0,1.979},tail);
}

void decorate(Model& m,const Spec& s,double h,bool helper){
    if(!helper){
        nameboard(m,false);
        m.box(Iron,{-.57,0,1.918},{.408,.252,.191});
        m.tube(Paint,{-.443,0,1.414},{-.443,0,1.968},.063,10);
    }
    if(s.tandem()){
        d51(m,s);
        return;
    }
    for(int k:{-1,1}){
        shield(m,k);
        tender(m,s,k);
        auto p=[&](double x,double y,double z){return V{-x,k*y,z};};
        m.tube(Stripe,p(.659,.624,1.729),p(.659,.677,1.729),.218,22);
        m.box(Silver,p(1.087,1.315,1.479),{1.235,.024,.053});
        m.beam(Silver,p(1.695,1.315,1.48),p(2.211,1.315,1.768),.025,.049);
        m.box(Silver,p(6.723,1.315,1.771),{9.038,.024,.045});
        for(double z:{2.082,2.261,2.434,2.567}){
            m.tube(BoilerBlack,p(4.041,.984,z),p(8.573,.971,z),.027,9);
            m.tube(Iron,p(8.588,.972,z),p(8.933,.877,z+.112),.027,9);
        }
        for(double d:{4.571,5.969,7.284,8.532}){
            m.box(Iron,p(d,.984,2.336),{.043,.117,.667});
            for(double z:{2.017,2.628})
                m.tube(Silver,p(d,1.029,z),p(d,1.053,z),.022,7);
        }
        double x=s.nose()-.077;
        // Brass framed cab spectacles.
        for(int j=0;j<28;j++){
            auto q=[&](int i){
                const double a=2*pi*i/28.;
                return p(x,1.058+.249*std::cos(a),3.247+.348*std::sin(a));
            };
            m.tube(Stripe,q(j),q(j+1),.018,7);
        }
        m.box(BoilerBlack,p(1.026,.114,h+.891),{.086,.061,.216});
    }
    numberPlate(m,{-.832,0,h+.664},{1,0,0},{0,1,0},"1937",.051,Stripe,Paint);
}
}
