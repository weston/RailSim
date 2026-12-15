#include "Aichi.h"
#include "Kintaro.h"
#include "NumberPlate.h"

namespace rail::oil {
namespace {
// The Taki 1000 has no full-length chassis. Its centre drops below
// the bolsters, with a much tighter radius over the bogies.
constexpr double centre=-6.385,top=3.42,sill=1.907,wide=1.433,narrow=1.235;
constexpr double shoulder=5.141,endRise=.413;
double blend(double x){
    auto t=std::clamp((std::abs(x)-2.29)/1.963,0.,1.);
    return t*t*(3.-2.*t);
}
double radius(double x){return std::lerp(wide,narrow,blend(x));}
V shell(double x,double a,double lift=0.){
    double r=radius(x);
    return V{centre+x,0,top-r}+V{0,std::cos(a),std::sin(a)}*(r+lift);
}
V normal(double x,double a){
    return (shell(x,a+.0001)-shell(x,a-.0001)).cross(shell(x+.0001,a)-shell(x-.0001,a)).unit();
}
void vessel(Model& m){
    // The horizontal paint line crosses the taper in one plane.
    auto theta=[](int i,double x){
        double r=radius(x),t=std::asin((sill-top+r)/r);
        return i<=28?std::lerp(t,pi-t,i/28.):std::lerp(pi-t,2.*pi+t,(i-28)/24.);
    };
    constexpr double ring[]={0.,1.254,2.29,2.458,2.704,3.235,3.771,4.031,4.253,4.802,shoulder};
    for(int k:{-1,1})for(int i=0;i<52;i++){
        const Surface tint=i<28?CabTurquoise:Alloy;
        for(size_t j=1;j<std::size(ring);j++){
            double x=k*ring[j-1],y=k*ring[j];
            double a=theta(i,x),b=theta(i+1,x),c=theta(i+1,y),d=theta(i,y);
            m.smooth(tint,shell(x,a),shell(x,b),shell(y,c),shell(y,d),
                     normal(x,a),normal(x,b),normal(y,c),normal(y,d));
        }
        // Dished plates. Split the end at the same height as the
        // shell, down to the last visible crescent of the grey paint.
        V origin={centre+k*shoulder,0,top-narrow};
        auto rim=[&](double u,double angle){
            double x=endRise*std::sin(u),r=narrow*std::cos(u);
            return origin+V{k*x,r*std::cos(angle),r*std::sin(angle)};
        };
        auto n=[&](double u,double angle){
            double a=narrow*std::sin(u),b=endRise*std::cos(u);
            return V{k*a,b*std::cos(angle),b*std::sin(angle)}.unit();
        };
        auto edge=[&](double u,int j){
            double t=std::asin(std::max(-1.,(sill-origin.z)/(narrow*std::cos(u))));
            return j<=28?std::lerp(t,pi-t,j/28.):std::lerp(pi-t,2*pi+t,(j-28)/24.);
        };
        for(int j=0;j<14;j++){
            double u=j*pi/28.,v=(j+1)*pi/28.;
            double a=edge(u,i),b=edge(u,i+1),c=edge(v,i+1),d=edge(v,i);
            if(std::abs(a-b)<1.e-7)continue;
            if(j==13 || std::abs(c-d)<1.e-7)
                m.triangle(tint,rim(u,a),rim(u,b),rim(v,c));
            else m.smooth(tint,rim(u,a),rim(u,b),rim(v,c),rim(v,d),n(u,a),n(u,b),n(v,c),n(v,d));
        }
        for(double d:{1.277,3.968,shoulder}){
            double x=k*d,a=theta(i,d),b=theta(i+1,d);
            for(double sign:{-1.,1.}){
                m.smooth(tint,shell(x,a,.01),shell(x,b,.01),shell(x+sign*.024,b),shell(x+sign*.024,a),
                         normal(x,a),normal(x,b),normal(x,b),normal(x,a));
            }
        }
    }
}

void ladders(Model& m,int k){
    // Each ladder follows the tank wall, then kicks out to make
    // clearance for the lower step. Top guards double as handholds.
    auto p=[&](double a,double dx){return shell(k*1.863+dx,k>0?a:pi-a,.071);};
    auto side=[&](double x,double y,double z){return V{centre+k*x,k*y,z};};
    for(double d:{-.23,.23}){
        for(int i=0;i<18;i++){
            auto rail=[&](int n){return p(-.323+n*.0841,d);};
            m.tube(CabBlue,rail(i),rail(i+1),.023,8);
        }
        m.tube(CabBlue,p(-.323,d),side(1.863+k*d,1.301,.487),.021,7);
        V a=p(1.19,d),b=side(1.863+k*d,.519,3.852);
        m.tube(CabBlue,a,b,.021,7);
        m.tube(CabBlue,b,b+V{0,-k*.088,.062},.021,7);
    }
    for(double z:{.5,.807,1.116,1.425}){
        V a=side(1.863,1.29+.143*(z-.5),z);
        m.tube(CabBlue,a-V{.236,0,0},a+V{.236,0,0},.019,7);
    }
    for(int i=0;i<8;i++){
        double a=-.161+i*.187;
        m.tube(CabBlue,p(a,-.236),p(a,.236),.018,7);
    }
    m.box(CabBlue,side(0,.532,3.386),{4.227,.387,.041});
    for(int i=-3;i<=3;i++){
        double d=i*.575;
        m.box(CabBlue,side(d,.531,3.334),{.056,.396,.121});
        for(int j=-3;j<=3;j++)
            m.box(CabTurquoise,side(d+j*.073,.524,3.412),{.012,.373,.013});
    }
    m.tube(CabBlue,side(-2.099,.652,3.913),side(1.55,.652,3.913),.018,8);
    for(double d:{-2.092,-.812,.499,1.542}){
        m.tube(CabBlue,side(d,.65,3.4),side(d,.65,3.91),.018,7);
    }
    for(double x:{1.626,2.094}){
        V a=side(x,.438,3.91);
        m.tube(CabBlue,a,side(x,-.413,3.91),.019,7);
        m.tube(CabBlue,side(x,-.413,3.91),side(x,-.45,3.401),.02,7);
    }
}

void finish(Model& m,int k){
    const V n={0,double(k),0},r={-double(k),0,0};
    // Paint on the curved tank. Project the letter vertices after
    // building them so the long names sit flush at the tapered ends.
    Model paint;
    numberPlate(paint,{.823,0,2.513},{0,1,0},{-1,0,0},"KAI OIL",.203,Shell,CabBlue,false);
    numberPlate(paint,{.823,0,1.791},{0,1,0},{-1,0,0},"45T",.108,Shell,CabBlue,false);
    for(int j=0;j<2;j++){
        numberPlate(paint,{-4.218,0,2.36-j*.157},{0,1,0},{-1,0,0},j?"17.2T":"61.6",.082,Shell,CabBlue,false);
    }
    auto at=[&](double dx,double z,double lift=0.){
        double rad=radius(dx),h=z-top+rad;
        double y=std::sqrt(std::max(0.,rad*rad-h*h));
        return V{centre,0,z}+r*dx+n*(y+.008+lift);
    };
    for(auto& [mat,mesh]:paint.meshes)for(auto& v:mesh.vertices){
        auto q=at(-v.x,v.z,v.y);
        v.x=q.x;v.y=q.y;v.z=q.z;
        v.nx=0;v.ny=k;v.nz=0;
    }
    m.mount(paint,{});
    // A flying white droplet over a vermilion sun.
    for(int i=0;i<30;i++){
        auto rim=[&](int j,double size,double lift){
            return at(3.143+size*std::cos(j*pi/15.),2.443+size*std::sin(j*pi/15.),lift);
        };
        m.triangle(Paint,at(3.143,2.443,.032),rim(i,.351,.012),rim(i+1,.351,.012));
        m.triangle(Stripe,at(3.143,2.443,.071),rim(i,.216,.067),rim(i+1,.216,.067));
    }
    m.triangle(Yellow,at(2.707,2.517,.112),at(3.146,2.518,.112),at(3.116,2.348,.112));
    for(double d:{-3.247,-1.244,0.,1.184,2.941}){
        V b=at(d,1.448,.018),a=at(d,1.281,.021);
        m.beam(CabSlate,a-r*.367,a+r*.367,.038,.044);
        m.beam(Body,b-r*.367,b+r*.367,.038,.054);
        for(double j:{-.339,.339})m.beam(CabSlate,a+r*j,b+r*j,.041,.036);
    }
}

void frame(Model& m,int k,bool last){
    auto p=[&](double x,double y,double z){return V{centre+k*x,k*y,z};};
    m.box(Body,p(5.179,0,.861),{2.411,1.731,.131});
    m.box(Zinc,p(5.932,0,.957),{.897,2.414,.077});
    m.box(Alloy,p(6.312,0,.828),{.145,2.384,.243});
    m.box(Iron,p(6.473,0,.811),{.489,.216,.169});
    m.box(Iron,p(6.681,.014,.821),{.207,.361,.238});
    m.tube(CabSlate,p(6.693,.084,.769),p(6.693,.084,.967),.073,8);
    m.box(Seal,p(6.77,.013,.814),{.022,.177,.115});
    m.tube(Rubber,p(6.336,-.541,.85),p(6.481,-.541,.641),.028,7);
    m.tube(Rubber,p(6.481,-.541,.641),p(6.527,-.178,.597),.028,7);
    for(int j:{-1,1}){
        m.box(Zinc,p(5.164,1.197*j,.849),{2.424,.047,.197});
        for(double z:{.756,.951})m.box(Alloy,p(5.167,1.191*j,z),{2.425,.106,.029});
        m.box(Alloy,p(4.234,1.194*j,1.369),{.754,.054,.858});
        for(double d:{3.86,4.601}){
            m.beam(Body,p(d,1.222*j,.871),p(d,1.216*j,1.824),.054,.049);
            m.box(Zinc,p(d,1.161*j,1.17),{.067,.161,.457});
        }
        m.box(Zinc,p(4.237,1.189*j,1.793),{.812,.157,.049});
        m.box(Alloy,p(4.215,1.086*j,1.218),{.749,.283,.404});
        m.box(Body,p(4.212,1.225*j,1.249),{.265,.028,.127});
        m.box(Shell,p(3.898,1.26*j,.863),{.026,.041,.072});
        for(double x:{5.711,6.289}){
            m.tube(Alloy,p(x,1.179*j,.972),p(x,1.179*j,1.683),.018,7);
            m.tube(Stripe,p(x,1.179*j,1.677),p(x,1.179*j,1.799),.021,7);
            m.box(Alloy,p(x,1.166*j,.591),{.036,.111,.447});
        }
        m.tube(Stripe,p(5.71,1.179*j,1.79),p(6.291,1.179*j,1.79),.022,7);
        m.tube(Alloy,p(6.305,1.181*j,.721),p(6.305,.696*j,1.702),.018,7);
        m.tube(Stripe,p(6.308,.699*j,1.697),p(6.308,0.,1.697),.021,7);
        m.tube(Alloy,p(6.311,.669*j,.983),p(6.311,.669*j,1.711),.018,7);
        m.box(Alloy,p(6.012,1.176*j,.371),{.641,.153,.047});
        m.box(Stripe,p(6.009,1.26*j,.381),{.634,.026,.021});
        if(last){
            m.box(CabSlate,p(6.353,.958*j,.919),{.073,.113,.296});
            m.tube(Iron,p(6.377,.958*j,.998),p(6.446,.958*j,.998),.218,23);
            m.tube(Shell,p(6.445,.958*j,.998),p(6.46,.958*j,.998),.205,23);
            m.tube(Beacon,p(6.459,.958*j,.998),p(6.478,.958*j,.998),.191,23);
        }
    }
}

void inlet(Model& m){
    V p={centre-.954,0,3.563};
    m.tube(CabBlue,p-V{0,0,.212},p,.352,22);
    m.tube(CabTurquoise,p,p+V{0,0,.052},.396,24);
    for(int i=0;i<12;i++){
        double a=i*pi/6.;
        V b=p+V{.337*std::sin(a),.337*std::cos(a),.042};
        m.tube(Body,b,b+V{0,0,.034},.028,6);
    }
    m.box(CabBlue,p+V{.043,0,.081},{.621,.127,.059});
    m.tube(CabTurquoise,p+V{.034,-.171,.119},p+V{.034,.171,.119},.029,7);
    for(double d:{.041,.554}){
        V a={centre+d,0,3.394};
        m.tube(CabBlue,a,a+V{0,0,.149},.142,13);
        m.tube(CabTurquoise,a+V{0,0,.136},a+V{0,0,.211},.165,13);
    }
    for(double d:{-.822,.426}){
        V z={centre+d,0,.48};
        m.tube(Body,z,z+V{0,0,.111},.163,12);
        m.tube(Iron,z,z+V{0,0,.041},.179,12);
        m.tube(Body,z-V{0,1.192,.089},z+V{0,1.192,-.089},.084,11);
        for(int k:{-1,1}){
            V v=z+V{0,1.128*k,-.088};
            m.tube(Alloy,v,v+V{0,.161*k,0},.119,13);
            m.tube(CabSlate,v+V{0,.139*k,0},v+V{0,.184*k,0},.102,13);
            m.tube(Zinc,v+V{0,.193*k,-.051},v+V{0,.193*k,.297},.017,7);
        }
    }
    m.tube(Body,{centre-1.598,-.982,.652},{centre+1.612,-.982,.652},.034,8);
    m.box(CabSlate,{centre,0,.457},{1.409,.516,.139});
}
}

Model numbers(int car){
    Model m;
    auto serial="1000-"+std::to_string(421+7*car);
    for(double k:{-1.,1.}){
        V n={0,k,0},r={-k,0,0};
        numberPlate(m,{centre-.826*k,1.434*k,2.019},n,r,serial,.154,Stripe,Body,false);
        numberPlate(m,{centre-.826*k,1.422*k,2.208},n,r,"TAKI",.079,Stripe,Body,false);
        numberPlate(m,{centre+4.904*k,1.23*k,.858},n,r,serial,.076,CabSlate,Body,false);
    }
    return m;
}
Model wagon(const Spec& s,int car,bool split,Model* trucks){
    Model m;
    vessel(m);
    inlet(m);
    for(int k:{-1,1}){
        finish(m,k);
        frame(m,k,k<0 && car==s.cars-1);
        ladders(m,k);
        taki::truckFrame(trucks?*trucks:m,centre+k*4.685);
    }
    if(!split)m.mount(numbers(car),{});
    return m;
}
}
