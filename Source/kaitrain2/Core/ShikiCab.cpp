#include "ShikiProfile.h"
#include "CoachPanes.h"
#include "Coupler.h"
#include "Express.h"

namespace rail::shiki {
// The windows, lamp stacks and wiper linkage share a double-curvature
// windscreen. The large rolled corners meet the cab doors tangentially.
V point(double y,double z,double raise){
    const double rake=.037*(z-1.463)+.061*express::ease((z-2.746)/.916);
    const double x=.25+rake+.061*y*y+.435*express::arc(y,1.302);
    return {-x+raise,y,z};
}
namespace {
V frontNormal(V p){
    auto d=point(p.y+.0001,p.z,0)-point(p.y-.0001,p.z,0);
    auto u=point(p.y,p.z+.0001,0)-point(p.y,p.z-.0001,0);
    if(std::abs(p.y)>1.649)return {0.,p.y>0.?1.:-1.,0.};
    return d.cross(u).unit();
}
constexpr int out=30;
double breadth(int j){
    if(j<=16)return j*.075;
    if(j==17)return 1.235;
    if(j==18)return 1.264;
    return 1.264+.386*std::sin(pi*(j-18)/24.);
}
V edge(int j,int k,int row){
    double u=breadth(j);
    double corner=express::ease((u-1.214)/.436);
    double sill=1.472+.054*u*u+.132*corner;
    double brow=3.683-.048*u*u-.137*corner-.119*express::ease((u-1.574)/.076);
    constexpr double levels[]={0.,.022,.054,.191,.239,.289,.494,.701,.868,.91,.937,.976,1.};
    double z=std::lerp(sill,brow,levels[row]);
    if(row==12 && j==out)z=shoulder;
    return point(k*u,z,0.);
}
void shield(Model& m,int k){
    for(int j=0;j<out;j++){
        int l=k>0?j:j+1,r=k>0?j+1:j;
        for(int i=0;i<12;i++){
            V a=edge(l,k,i),b=edge(r,k,i),c=edge(r,k,i+1),d=edge(l,k,i+1);
            Surface mat=Body;
            if(!i)mat=Paint;
            else if(j<=16)mat=i<5 || i>=10 || j==16?(i==2?Body:Seal):Glazing;
            m.smooth(mat,a,b,c,d,frontNormal(a),frontNormal(b),frontNormal(c),frontNormal(d));
        }
        if(j<17){
            const V a=edge(l,k,5),b=edge(r,k,5);
            m.quad(Console,a,b,{-1.635,b.y,2.283},{-1.635,a.y,2.283});
        }
        // The glazing above the driver continues through a black central
        // ridge. Separate the crest and the side posts at the two rain ribs.
        auto hood=[&](int n,int i){
            double t=i/14.,v=std::abs(edge(n,k,12).y);
            auto e=edge(n,k,12);
            double f=std::lerp(.042,.84,t);
            V late{-driver,e.y,upper(v)};
            const double lift=1.-std::pow(1.-t,3.29);
            return V{std::lerp(e.x,late.x,t*f+.118*std::sin(t*pi*.5)+.042*t),
                     e.y,std::lerp(e.z,late.z,lift)};
        };
        for(int i=0;i<14;i++){
            V a=hood(l,i),b=hood(r,i),c=hood(r,i+1),d=hood(l,i+1);
            Surface mat=i<1 || j==0 || j>=20 || i==7?Body:Glazing;
            if(j>=22 && i>11)mat=Paint;
            m.quad(mat,a,b,c,d);
            if(i==7 || i==0)m.beam(Seal,a,b,.022,.023);
        }
        if(j==0 || j==19)
            for(int i=0;i<14;i++)m.beam(Seal,hood(j+1,i),hood(j+1,i+1),.036,.043);
    }
}
void lamps(Model& m,int k,bool rear){
    // A separate reflector around each matrix of LEDs. The red tail and
    // warm dipped beams switch ends with the driving cab.
    for(int i=0;i<4;i++){
        const double y=(1.372-i*.009)*k,z=2.019+.369*i;
        auto at=[&](double h,double w,double f){return point(y+w-.025*h*k,z+h,f);};
        auto band=[&](Surface mat,double d,double w,double h){
            for(int q=-4;q<4;q++){
                double l=q*w*.25,r=l+w*.25;
                m.quad(mat,at(-h,l,d),at(-h,r,d),at(h,r,d),at(h,l,d));
            }
        };
        band(Seal,.021,.121,.184);
        band(Alloy,.03,.102,.172);
        band(Iron,.041,.087,.158);
        const bool on=rear?i==3:i<3;
        for(int j=-1;j<=1;j++)for(int n=-2;n<=2;n++){
            auto p=at(n*.057,j*.048,.049);
            auto u=frontNormal(p);
            m.tube(Silver,p-u*.022,p,.023,8);
            m.tube(on?rear?RedLight:Light:CabSlate,p,p+u*.005,.017,8);
        }
        if((rear && i==3) || (!rear && i==1)){
            auto p=at(0.,0.,.064);
            m.lamps.push_back({p,rear?.084:.123,frontNormal(p)});
        }
    }
}
void skirt(Model& m,int k){
    auto rib=[&](int j,int n){
        const auto a=edge(j,k,0);
        const double y=std::abs(a.y);
        if(n==4)return a;
        const double front[]={.511,.184,.11,.176};
        const double z[]={.236,.443,.503,1.133};
        const double w[]={.889,.971,1.,1.};
        return V{-front[n]-.055*y*y-.423*express::arc(y,1.304),a.y*w[n],z[n]+.034*y*y};
    };
    for(int i=0;i<4;i++)for(int j=0;j<out;j++){
        int a=k>0?j:j+1,b=k>0?j+1:j;
        Surface finish=(i==2 && j<6)?Seal:i==0?Stripe:Paint;
        auto normal=[&](int u){
            if(u==out)return V{0.,double(k),0.};
            V across=(rib(std::min(out,u+1),i)-rib(std::max(0,u-1),i))*k;
            return across.cross(rib(u,i+1)-rib(u,i)).unit();
        };
        const V p=normal(a),q=normal(b);
        m.smooth(finish,rib(a,i),rib(b,i),rib(b,i+1),rib(a,i+1),p,q,q,p);
        if(!i){
            V l=rib(a,0),r=rib(b,0);
            m.quad(Iron,l,{-1.47,l.y,.236},{-1.47,r.y,.236},r);
        }
    }
    // Raked cutout ahead of the axle. Do not bury the damper or the
    // journal lid inside the pilot when the bogie steers on a curve.
    auto back=[&](int n){
        V v=rib(out,n);
        v.x=n==0?-1.367:n==1?-1.562:n==2?-1.707:n==3?-2.433:-driver;
        return v;
    };
    for(int i=0;i<4;i++){
        m.quad(Paint,rib(out,i),back(i),back(i+1),rib(out,i+1));
        if(i==3)m.triangle(Paint,back(i),{-driver,1.65*k,1.226},back(i+1));
        if(i<3)m.beam(Iron,back(i),back(i+1),.027,.036);
    }
    for(int n:{0,2,3})for(int j=0;j<out;j++){
        V a=rib(j,n),b=rib(j+1,n);
        m.quad(n==2?Silver:Stripe,a+V{0.,0.,-.007},b+V{0.,0.,-.007},
            b+V{.004,0.,.007},a+V{.004,0.,.007});
    }
    m.box(Seal,{-.149,.306*k,.799},{.11,.209,.458});
    m.tube(Iron,{-.123,.319*k,.818},{.053,.319*k,.818},.066,9);
    V a=point(k*.744,1.28,.057);
    for(int n=0;n<4;n++){
        auto corner=[&](int i){return a+V{-.017*k*(i%3?1:-1),i%3?.147:-.147,i>=2?.087:-.087};};
        m.beam(Stripe,corner(n),corner((n+1)%4),.007,.007);
    }
}
void crewDoor(Model& m,int k){
    auto start=edge(out,k,0);
    const double sill=start.z,line=1.047;
    for(int i=0;i<12;i++){
        V a=edge(out,k,i),b=edge(out,k,i+1);
        m.quad(Body,a,{-line,a.y,a.z},{-line,b.y,b.z},b);
    }
    const auto flat=[](double){return 1.65;};
    panes::Field nose,door,jamb;
    nose.cut({{1.094,1.995},{1.712,2.291},{1.719,3.174},{1.092,3.159}},.066);
    jamb.cut({{2.488,2.593},{3.203,3.078},{3.19,3.17},{2.488,3.17}},.057);
    nose.build(m,k,Body,Console,flat,line,1.767,sill,shoulder,{},.086,0.,0.);
    jamb.build(m,k,Body,Console,flat,2.404,driver,sill,shoulder,{},.086,0.,0.);
    door.light(2.085,2.814,.45,.754);
    door.build(m,k,Body,Console,flat,1.767,2.404,sill,shoulder,{},.086,0.,0.);
    // A diagonal colour boundary joins the champagne crest behind
    // the door. The hatch is for staff, not a passenger opening.
    m.quad(Paint,{start.x,k*1.653,sill},{-driver,k*1.653,sill},
           {-driver,k*1.653,3.046},{start.x,k*1.653,sill+.034});
    // Carry the visor into the first triangular transom. The last
    // shoulder panel rolls back to gold above the cab window.
    for(int j=0;j<8;j++){
        auto v=[&](int i,double edge){
            double z=shoulder+.579*std::sin(i*pi/16.),u=(z-shoulder)/.579;
            return V{-driver+edge*(1.242-.703*u),k*(width(z)+.004),z};
        };
        m.quad(Paint,v(j,0),v(j,1),v(j+1,1),v(j+1,0));
    }
    for(double x:{-1.767,-2.404}){
        m.tube(Seal,{x,k*1.661,1.366},{x,k*1.661,3.255},.013,7);
        m.tube(Silver,{x-.017,k*1.66,1.366},{x-.017,k*1.66,3.249},.006,6);
    }
    m.box(Seal,{-2.081,1.662*k,1.364},{.658,.019,.018});
    m.box(Seal,{-2.081,1.662*k,3.245},{.658,.018,.018});
    m.box(Stripe,{-2.297,k*1.673,1.787},{.107,.026,.194});
    m.box(Silver,{-2.246,k*1.69,1.828},{.158,.038,.024});
    for(int i=0;i<2;i++)m.box(Alloy,{-1.767,k*1.67,1.594+1.342*i},{.031,.028,.128});
}
}
void cab(Model& m,const Spec&,bool rear){
    for(int k:{-1,1}){
        shield(m,k);
        lamps(m,k,rear);
        skirt(m,k);
        crewDoor(m,k);
        m.box(Console,{-2.056,1.399*k,1.601},{2.32,.242,.726});
        m.box(Seal,{-2.394,1.52*k,3.275},{1.731,.099,.105});
    }
    m.box(Body,{-1.384,0,1.917},{1.752,2.714,.42});
    m.box(Iron,{-2.159,0,1.335},{2.196,2.909,.279});
    m.box(Carpet,{-2.209,0,1.535},{2.102,3.1,.144});
    m.tube(Iron,{-.539,0,.874},{-.071,0,.874},.18,16);
    tightCoupler(m,.874);
    m.box(Seal,{-.118,0,.617},{.251,.406,.13});
    m.tube(Alloy,{-.089,-.259,.58},{-.089,.259,.58},.019,9);
    for(int k:{-1,1}){
        auto cable=[&](int i){
            double t=i/10.;
            return V{-.018-.123*t,.132*k+k*.21*t,.631+.173*t-.124*std::sin(pi*t)};
        };
        for(int j=0;j<10;j++)m.tube(Rubber,cable(j),cable(j+1),.022,6);
        m.tube(Alloy,cable(0),cable(1),.034,8);
    }
}
}
