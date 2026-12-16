#include "Azusa.h"
#include "Coupler.h"
#include "Express.h"
#include "NumberPlate.h"

namespace rail::azusa {
// The front gangway splits down the centreline. The glass starts above
// both leaves and turns back much faster than the shallow bow below it.
V point(double y,double z,double off){
    const double rake=.064*(z-.973)+.767*std::max(0.,z-3.148)+.078*express::ease((z-3.883)/.157);
    const double arc=.044*y*y+.791*express::arc(y,1.068);
    return {-.173-rake-arc+off,y,z};
}
namespace {
using express::Hull;
double cap(double y){
    return spring+.865*std::sqrt(std::max(0.,1.-std::pow(y/1.65,4)));
}

void lookout(Model& m,const Hull& h){
    constexpr double cuts[]={0.,.248,.422,.65,.841,.934,1.018,1.062,1.121,1.193,1.291,
        1.389,1.456,1.514,1.545,1.586,1.609,1.629,1.641,1.647,1.65};
    for(int k:{-1,1})for(size_t i=1;i<std::size(cuts);i++){
        double a=k*cuts[i-1],b=k*cuts[i];
        if(k<0)std::swap(a,b);
        const double mid=std::abs((a+b)*.5);
        constexpr double band[]={0,.038,.068,.293,.528,.755,.838,.911,.959,1.};
        for(int j=0;j<9;j++){
            auto edge=[&](double y,int n){
                return h.point(y,std::lerp(spring,cap(y),band[n]));
            };
            V c=edge(a,j),d=edge(b,j),e=edge(b,j+1),f=edge(a,j+1);
            auto normal=[&](V p){return h.normal(p.y,p.z);};
            Surface s=j>1 && j<6 && mid<1.018?Glazing:
                      mid<1.062 && j>0 && j<=6?Rubber:Stripe;
            // The final strip terminates on a single corner point.
            if(b==1.65)m.triangle(s,c,d,f);
            else if(a==-1.65)m.triangle(s,c,d,e);
            else m.smooth(s,c,d,e,f,normal(c),normal(d),normal(e),normal(f));
        }
        auto roof=[](double y,double t){
            const V q=point(y,cap(y),0.);
            const double base=spring+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
            return V{std::lerp(q.x,-visor,t),y,std::lerp(q.z,base,express::ease((t-.126)/.823))};
        };
        auto normal=[&](double y,double t){
            return (roof(y+.0001,t)-roof(y-.0001,t)).cross(roof(y,t+.001)-roof(y,t-.001)).unit();
        };
        // Long raked quarterlights taper down to the low saloon roof.
        constexpr double angles[]={0.,.036,.061,.117,.169,.226,.274,.295,.369,.429,.477,.567,.653,.79,.87,.944,1.};
        for(size_t j=1;j<std::size(angles);j++){
            const double t=angles[j-1],u=angles[j];
            Surface s=mid<1.121?Zinc:mid>1.609?Paint:j<=10?Stripe:Body;
            if(mid>1.193 && mid<1.586 && j>=2 && j<=9){
                const bool border=j==2 || j==9 || mid<1.291 || mid>1.545 || (mid<1.389 && j>6);
                s=border?Rubber:Glazing;
            }
            m.smooth(s,roof(a,t),roof(b,t),roof(b,u),roof(a,u),
                     normal(a,t),normal(b,t),normal(b,u),normal(a,u));
        }
    }
    for(int k:{-1,1}){
        m.box(CabSlate,{-1.965,k*1.422,2.043},{1.678,.23,1.94});
        m.box(Console,{-2.588,k*1.314,3.196},{1.931,.153,.117});
        m.box(Seal,{-2.812,k*1.306,3.306},{.219,.147,.327});
    }
    m.box(Seal,{-1.874,0,3.949},{.873,1.451,.051});
    m.box(CabSlate,{-1.874,0,1.801},{2.196,2.836,.157});
    for(int j=0;j<3;j++)m.box(Iron,{-3.14-.265*j,0,1.683-.213*j},{.317,.872,.11});
}

void shield(Model& m,const Hull& h){
    // Follow the rising violet edge by varying the section breaks,
    // keeping the painted stripe on the actual body through the corners.
    auto bounds=[](double z,int i){
        const double t=(z-1.073)/(spring-1.073);
        const double a=1.013+.637*std::pow(t,.821);
        const double b=std::min(1.65,1.142+.592*t);
        switch(i){
            case 0:return 0.;
            case 1:return .406;
            case 2:return .854;
            case 3:return .878;
            case 4:return .968;
            case 5:return a;
            case 6:return std::lerp(a,b,.5);
            case 7:return b;
            default:return 1.65-(1.65-b)*std::pow((16.-i)/9.,2);
        }
    };
    constexpr double rows[]={1.073,1.207,1.268,1.38,1.603,1.899,2.214,2.495,2.684,
        2.796,2.881,2.931,2.975,3.033,3.092,3.146,spring};
    for(int k:{-1,1})for(size_t i=1;i<std::size(rows);i++){
        const double lo=rows[i-1],hi=rows[i];
        for(int j=0;j<16;j++){
            if(i==1 && j==0)continue;
            if(j>=7 && bounds(lo,7)>=1.65)break;
            const Surface finish=j<2?CabBlue:j==2?Seal:j<5?Stripe:j<7?Paint:Body;
            auto at=[&](int u,double z){return h.point(k*bounds(z,u),z);};
            V a=at(j,lo),b=at(j+1,lo),c=at(j+1,hi),d=at(j,hi);
            if(k<0){std::swap(a,b);std::swap(c,d);}
            auto n=[&](V v){return h.normal(v.y,v.z);};
            if((c-d).norm()<.0001)m.triangle(finish,a,b,c);
            else m.smooth(finish,a,b,c,d,n(a),n(b),n(c),n(d));
        }
        auto edge=[&](double z){return h.point(k*1.65,z);};
        // The rising line continues around the corner without a decal.
        V a=edge(lo),b=edge(hi),c{-seam,1.65*k,hi},d{-seam,1.65*k,lo};
        constexpr double meeting=2.881;
        if(hi<=meeting)m.quad(Body,a,b,c,d);
        else{
            auto f=[&](double z){
                const double t=express::ease((z-meeting)/.165);
                return std::lerp(edge(z).x,-seam,t);
            };
            V p{f(lo),a.y,lo},q{f(hi),b.y,hi};
            if(lo==meeting)m.triangle(Paint,a,b,q);
            else m.quad(Paint,a,b,q,p);
            if(lo<meeting+.165){
                if(hi>=meeting+.165)m.triangle(Body,p,c,d);
                else m.quad(Body,p,q,c,d);
            }
        }
    }
    h.line(m,Seal,0,1.21,0,spring,.006,.008,10);
    h.line(m,Rubber,-.863,3.117,.863,3.117,.008,.012);
    numberPlate(m,h.point(0,2.569,.049),{1,0,.064},{0,1,0},"E353",.192,Silver,CabBlue,false);
    h.sheet(m,Alloy,.618,.736,1.475,1.491,.012);
    numberPlate(m,h.point(-.707,3.076,.052),{1,0,.064},{0,1,0},"S103",.069,Silver,Stripe,false);
}

void optics(Model& m,const Hull& h,bool rear){
    for(int k:{-1,1}){
        // Two vertical lamp stacks sit outside the flat connecting door.
        const double y=k*1.039;
        auto column=[&](Surface s,double r,double lo,double hi,double off){
            for(int j=0;j<8;j++){
                double a=std::lerp(lo,hi,j*.125),b=std::lerp(lo,hi,(j+1)*.125);
                h.sheet(m,s,y-r,y+r,a,b,off);
            }
        };
        column(Seal,.114,1.366,2.861,.018);
        column(Rubber,.093,1.427,2.809,.03);
        column(rear?Iron:Alloy,.072,1.495,2.753,.039);
        for(int i=0;i<10;i++){
            const double z=1.539+.128*i;
            h.oval(m,rear?Zinc:Light,y,z,.098,.098,.754,.054);
            if(i==4)h.line(m,Seal,y-.093,z+.062,y+.093,z+.062,.007,.057,3);
        }
        for(int j=0;j<12;j++)
            h.sheet(m,Seal,(.947+.0391*j)*k,(.947+.0391*(j+1))*k,2.831,2.958,.031);
        for(int i=0;i<5;i++)h.oval(m,rear?RedLight:Iron,(.988+.088*i)*k,2.895,.08,.054,.314,.049);
        h.line(m,Iron,.945*k,2.96,1.414*k,2.96,.009,.038,19);
    }
}

void skirt(Model& m,const Hull& h){
    m.box(Seal,{-1.055,0,.712},{.131,2.01,.882});
    for(int k:{-1,1}){
        auto lower=[&](double y,int j){
            auto p=h.point(k*y,1.073,-.014);
            const double side=express::ease((y-1.02)/.63);
            constexpr double z[]={1.059,.951,.797,.584,.414,.286,.191},s[]={0.,.015,.035,.143,.33,.63,.96};
            p.z=z[j]+side*s[j]*.286;
            p.x-=s[j]*(.054+1.766*side);
            return p;
        };
        constexpr double edge[]={0.,.302,.601,.836,.946,1.013,1.142,1.249,1.318,1.41,1.489,1.567,1.615,1.647,1.65};
        for(size_t i=1;i<std::size(edge);i++)for(int j=0;j<6;j++){
            if(i<=4 && j<4)continue;
            const double a=edge[i-1],b=edge[i];
            auto normal=[&](double y,int n){
                V along=lower(y,std::max(0,n-1))-lower(y,std::min(6,n+1));
                V across=lower(std::min(1.65,y+.001),n)-lower(y-.001,n);
                return (across.cross(along)*k).unit();
            };
            m.smooth(i<=5?Stripe:i==6?Paint:Body,lower(a,j),lower(b,j),lower(b,j+1),lower(a,j+1),
                     normal(a,j),normal(b,j),normal(b,j+1),normal(a,j+1));
        }
        for(int j=0;j<6;j++){
            V a=lower(1.65,j),b=lower(1.65,j+1);
            m.quad(Body,a,b,{-3.013,a.y,b.z},{-3.013,b.y,a.z});
        }
        m.beam(Iron,{-.603,k*.714,.57},{-.916,k*.221,.779},.101,.11);
        m.box(Seal,{-1.643,k*1.566,1.079},{1.139,.134,.041});
        for(int i=0;i<9;i++){
            auto p=[&](int j){return V{-.376-j*.067,k*(.22+.031*j),.708-.193*std::sin(pi*j/9.)};};
            m.tube(Rubber,p(i),p(i+1),.028,8);
        }
    }
    constexpr double z=.965;
    m.tube(Zinc,{-1.21,0,z},{-.233,0,z},.143,14);
    for(int i=0;i<4;i++)m.tube(Seal,{-.842+i*.085,0,z},{-.797+i*.085,0,z},.173,14);
    tightCoupler(m,z);
    m.box(Iron,{-.243,0,.613},{.412,.585,.207});
    m.box(Zinc,{-.033,0,.613},{.014,.538,.18});
    for(int i=0;i<7;i++)m.box(Alloy,{-.02,(i-3)*.066,.616},{.015,.04,.103});
}
}

void cab(Model& m,const Spec& s,bool rear){
    express::Hull h(s);
    shield(m,h);
    lookout(m,h);
    optics(m,h,rear);
    skirt(m,h);
}
}
