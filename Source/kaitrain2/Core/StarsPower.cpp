#include "SevenStars.h"
#include "NumberPlate.h"

namespace rail::stars {
// A cut seven-point rosette. The light and dark faces meet along the
// raised spine of each leaf and stay visible when the sun is behind it.
void compass(Model& m,V c,V normal,double r){
    const V across=V{0.,0.,1.}.cross(normal);
    auto point=[&](double t,double radius,double lift){
        return c+(across*std::sin(t)+V{0.,0.,std::cos(t)})*(r*radius)+normal*(r*lift);
    };
    for(int j=0;j<42;j++){
        double a=pi*j/21.,b=pi*(j+1)/21.;
        m.quad(Stripe,point(a,.943,.023),point(b,.943,.023),point(b,1.,.023),point(a,1.,.023));
        m.quad(Bronze,point(a,1.,.023),point(b,1.,.023),point(b,1.,-.021),point(a,1.,-.021));
    }
    for(int j=0;j<7;j++){
        const double t=2.*pi*j/7.;
        V a=point(t,.958,.046),b=point(t+.418,.384,.038);
        V c0=point(t+.635,.151,.036),d=point(t-.234,.357,.029),e=point(t+.117,.441,.127);
        m.triangle(Stripe,a,b,e);m.triangle(Stripe,a,e,d);
        m.triangle(Stripe,d,e,c0);m.triangle(Bronze,c0,e,b);
        m.triangle(Stripe,point(t+.45,.627,.026),point(t+.35,.698,.026),point(t+.55,.698,.026));
    }
}

namespace {
void vent(Model& m,int k,double d,double span,double bottom,double top,bool center){
    double h=top-bottom,z=(top+bottom)*.5;
    const V c{-d,k*1.646,z};
    m.box(Body,c,{span+.082,.041,h+.095});
    m.box(Seal,c+V{0,k*.016,0},{span,.037,h});
    const int n=int(h/(center?.073:.094));
    for(int j=0;j<n;j++){
        auto at=[&](double x,double out,double up){
            return V{x-d,k*(1.669+out),top-h*(.57+j)/n+up};
        };
        m.quad(center?Iron:Alloy,at(-.5*span,0,.016),at(.5*span,0,.016),
            at(.5*span,.043,-.007),at(-.5*span,.043,-.007));
        m.box(center?Iron:Silver,at(0,.041,-.013),{span,.009,.012});
    }
    for(int j=-2;j<=2;j++){
        V x=c+V{j*span*.247,k*.065,0};
        m.box(j?Body:Iron,x,{.029,.033,h+.022});
        for(int side:{-1,1})m.box(Alloy,x+V{0,k*.019,side*(h*.5-.029)},{.013,.008,.015});
    }
}

void crownFan(Model& m,double x){
    V c{x,0.,3.847};
    auto ring=[&](Surface mat,double z,double height,double r){
        m.tube(mat,c+V{0.,0.,z},c+V{0.,0.,z+height},r,28);
    };
    ring(Body,-.064,.157,.896);
    ring(Iron,.091,.029,.841);
    ring(Shadow,.119,.015,.789);
    for(int i=0;i<13;i++){
        double t=i*pi*2./13.;
        V axis{std::cos(t),std::sin(t),0.};
        m.beam(Iron,c+axis*.187+V{0,0,.153},c+axis*.753+V{0,0,.153},.154,.021);
    }
    ring(Alloy,.133,.06,.176);
    for(int i=-11;i<=11;i++){
        double a=i*.066,b=std::sqrt(.633-a*a);
        m.box(Iron,c+V{a,0.,.202},{.017,b*2,.019});
        if(i%5==0)m.box(Paint,c+V{0.,a,.219},{2*b,.029,.017});
    }
}
void fuel(Model& m,double center){
    m.box(Iron,{-center,0,.713},{2.488,2.473,.559});
    for(int side:{-1,1}){
        V n{0.,double(side),0.};
        m.box(Seal,{-center,1.24*side,.701},{2.301,.062,.459});
        for(int j=0;j<3;j++){
            V c{.754*(j-1)-center,side*1.276,.747};
            m.box(Iron,c,{.702,.055,.516});
            if(j!=1){
                for(int g=-4;g<=4;g++)m.box(Alloy,c+n*.043+V{0.,0.,g*.044},{.588,.032,.022});
                continue;
            }
            m.tube(Alloy,c,c+n*.047,.1,16);
            m.tube(Iron,c+n*.046,c+n*.073,.08,16);
            m.box(Silver,c+n*.079,{.097,.019,.021});
        }
        V a{-center+.997,side*1.135,.391};
        m.tube(Iron,a,a-V{1.994,0,0},.137,16);
        for(double t:{.156,1.833})m.tube(Alloy,a-V{t,0,0},a-V{t+.036,0,0},.154,16);
    }
}
}
void machinery(Model& m,const Spec& s,double start,double end){
    double pivot=s.length()*.5;
    m.box(Paint,{-(start+end)*.5,0.,2.382},{end-start,3.289,2.364});
    m.box(Body,{-(start+end)*.5,0.,3.603},{end-start,3.173,.114});
    m.box(Paint,{-(start+end)*.5,0.,3.743},{end-start,2.584,.217});
    for(int k:{-1,1}){
        auto at=[&](double d,double z,double y){return V{-d,y*k,z};};
        m.quad(Paint,at(start,3.536,1.649),at(end,3.536,1.649),at(end,3.852,1.268),at(start,3.852,1.268));
        m.box(Body,at((start+end)*.5,3.551,1.642),{end-start,.073,.076});
        m.box(Stripe,at((start+end)*.5,1.314,1.651),{end-start,.015,.026});
        for(int hand:{-1,1}){
            double grille=pivot+hand*2.381;
            vent(m,k,grille,1.834,1.539,3.007,false);
            vent(m,k,grille,1.892,3.103,3.417,true);
            vent(m,k,pivot+hand*.725,1.366,1.478,3.421,true);
            double d=pivot+hand*3.972;
            compass(m,at(d,2.618,1.662),{0.,double(k),0.},.409);
            numberPlate(m,at(d,1.988,1.656),{0.,double(k),0.},{-double(k),0.,0.},"DF200-7000",.101,Stripe,Paint);
            m.tube(Body,at(d-.48,3.964,.601),at(d+.48,3.964,.601),.035,8);
            for(int dir:{-1,1})m.tube(Iron,at(d+dir*.438,3.807,.601),at(d+dir*.438,3.966,.601),.027,8);
        }
        // Equipment door immediately behind the trailing cab.
        const double hatch=end-1.426;
        m.box(Seal,at(hatch,2.334,1.659),{.925,.031,2.052});
        m.box(Paint,at(hatch,2.334,1.684),{.879,.027,2.001});
        for(int j:{-1,1}){
            V a=at(hatch+j*.564,1.372,1.718);
            m.tube(Stripe,a,a+V{0,0,1.693},.022,8);
            for(double z:{.011,1.672})m.tube(Iron,a+V{0,0,z},a+V{0,-.101*k,z},.025,8);
        }
        m.box(Alloy,at(hatch+.263,2.096,1.715),{.137,.042,.035});
        for(int i=0;i<4;i++)m.box(Iron,at(hatch,.459+.211*i,1.55),{.771,.262,.053});
        for(double d:{pivot-1.439,pivot,pivot+1.439})
            m.tube(Paint,at(d,1.186,1.655),at(d,3.554,1.655),.027,7);
    }
    for(int k:{-1,1}){
        crownFan(m,-pivot+k*.979);
        const V c{-pivot+3.056*k,0.,3.86};
        m.box(Body,c,{1.414,1.309,.107});
        m.box(Iron,c+V{0.,0.,.112},{.637,.721,.123});
        for(int j:{-1,1}){
            V p=c+V{0.,j*.163,.16};
            m.tube(Alloy,p,p+V{0,0,.052},.137,16);
            m.tube(Seal,p+V{0,0,.048},p+V{0,0,.056},.11,16);
        }
        fuel(m,pivot+k*3.1);
    }
}
}
