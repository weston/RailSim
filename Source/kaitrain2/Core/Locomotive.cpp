#include "CabDetail.h"
#include "Engines.h"
#include "NumberPlate.h"
#include "SevenStars.h"
#include "Parcels.h"
#include "Koki.h"
#include "Kintaro.h"
#include <algorithm>

namespace rail {
namespace {
using enum Series;
double blend(double t){t=std::clamp(t,0.,1.);return t*t*(3.-2.*t);}
double shoulder(Series id){
    return id==SevenStars?1.318:id==EH500?1.465:id==DD51?1.514:id==M250?1.283:1.389;
}
double brow(Series id){
    return id==DD51?3.614:id==SevenStars?3.317:3.412;
}
double sill(Series id){
    return id==DD51?2.68:id==SevenStars?2.432:id==M250?2.693:2.527;
}
}
V powerPoint(Series id,double y,double z,double depth){
    const double edge=shoulder(id),radius=1.65-edge;
    double r=std::max(0.,(std::abs(y)-edge)/radius);
    double round=radius*(1.-std::sqrt(std::max(0.,1.-r*r)));
    double top=std::max(0.,z-sill(id)+.023);
    double a=std::abs(y);
    double back=.012*a*a;
    switch(id){
        case DD51:back=.015*top;break;
        case EH500:back=.064*top+.047*blend((z-3.389)/.317);break;
        case M250:back=.039*a*a+.239*top+.165*blend((z-3.409)/.357);break;
        case SevenStars:
            back=.071*a*a+.362*top+.223*blend((z-3.288)/.512)-.056*blend((1.644-z)/.419);
            break;
        default:back+=.238*top+.109*blend((z-3.407)/.346);break;
    }
    return {-round-back+depth,y,z};
}
WiperSweep powerGlass(const Spec& s){
    if(s.aichi())return {2.788,3.457,.43,true,.859};
    if(s.kintaro())return {2.62,3.326,.464,true,.801,true};
    if(s.momotaro())return {2.832,3.516,.452,true,.756,true};
    if(s.railCargo())return {2.772,3.395,.461,true,.823,true};
    return {sill(s.bodySeries())+.043,brow(s.bodySeries())-.056,s.series==DD51?.444:.498,true,.715,s.nanatsu()};
}
namespace {
struct Face {
    Series id;
    bool early=false;
    V p(double y,double z,double lift=0.)const{return powerPoint(id,y,z,lift);}
    V n(double y,double z)const{
        if(std::abs(y)>1.6499)return {0.,y>0.?1.:-1.,0.};
        return (p(y+.0001,z)-p(y-.0001,z)).cross(p(y,z+.0001)-p(y,z-.0001)).unit();
    }
    void skin(Model& m,Surface mat,double a,double b,double z,double h,double lift=0.)const{
        m.smooth(mat,p(a,z,lift),p(b,z,lift),p(b,h,lift),p(a,h,lift),n(a,z),n(b,z),n(b,h),n(a,h));
    }
    Surface livery(double z,bool end)const{
        if(id==DD51)return z>3.625?Iron:z>=2.18 && z<2.31?Stripe:Paint;
        if(id==SevenStars)return Paint;
        if(z<1.242)return Alloy;
        if(id==M250)return z<1.649?Body:Paint;
        if(early && z>=2.14 && z<2.525)return Seal;
        if((end || early) && z>=1.778 && z<2.14)return Stripe;
        return Paint;
    }
};
void headlamp(Model& m,V p,double r,bool bright,bool marker,Surface frame=Silver){
    auto body=[&](Surface mat,double a,double b,double scale){
        m.tube(mat,p+V{a*r,0,0},p+V{b*r,0,0},r*scale,18);
    };
    body(Seal,-.443,.035,1.167);
    body(frame,.031,.193,1.063);
    body(Rubber,.185,.261,.939);
    body(marker?(bright?RedLight:Carmine):(bright?Light:Iron),.25,.29,.832);
    body(marker?(bright?RedLight:Rust):(bright?Light:Alloy),.286,.33,.614);
    if(bright)m.lamps.push_back({p+V{.33*r,0,0},.832*r});
    for(double y:{-.39,0.,.39})m.beam(Alloy,p+V{.331*r,y*r,-.648*r},p+V{.331*r,y*r,.648*r},.003,.004);
}
void unit(Model& m,const Face& f,double center,double z,double width,double height,bool rear){
    // Rolled metal trim, dark retaining seal, flat lamp back and two
    // independent reflectors. The long axis follows the nose surface.
    bool special=f.id==SevenStars;
    int count=24;
    auto rim=[&](int j,double gap,double lift){
        double a=2.*pi*j/count;
        auto bend=[&](double v){return std::copysign(std::pow(std::abs(v),special?.62:.255),v);};
        return f.p(center+(.5*width+gap)*bend(std::cos(a)),z+(.5*height+gap)*bend(std::sin(a)),lift);
    };
    for(int i=0;i<count;i++){
        auto stamp=[&](Surface mat,double u,double x,double v,double y){
            m.quad(mat,rim(i,u,x),rim(i+1,u,x),rim(i+1,v,y),rim(i,v,y));
        };
        stamp(special?Stripe:Silver,.027,.001,.012,.041);
        stamp(Iron,.012,.041,-.011,.046);
        stamp(Seal,-.011,.046,-.026,.031);
        m.triangle(Seal,rim(i,-.026,.031),rim(i+1,-.026,.031),f.p(center,z,.029));
    }
    const double pitch=width*.235;
    double side=center<0?-1.:1.;
    for(int k:{-1,1}){
        bool marker=std::abs(center)>.12 && (k>0)!=special;
        V p=f.p(center+k*pitch*side,z,.056);
        headlamp(m,p,height*(marker?.293:.381),marker?rear:!rear,marker);
    }
}
void coolingGrille(Model& m,const Face& f){
    auto width=[](double t){
        return .329-.162*t-.226*(1.-blend(t/.158))-.122*blend((t-.789)/.211);
    };
    for(int k:{-1,1}){
        auto p=[&](int i,double dy,double d){
            double t=i/16.;
            return f.p(k*(width(t)+dy),1.375+.881*t,d);
        };
        for(int i=0;i<16;i++){
            m.quad(Shadow,f.p(0,p(i,0,0).z,.037),p(i,0,.037),p(i+1,0,.037),f.p(0,p(i+1,0,0).z,.037));
            m.beam(Stripe,p(i,0,.066),p(i+1,0,.066),.023,.036);
            if(i>0 && i%2==0)m.beam(Stripe,f.p(0,p(i,0,0).z,.087),p(i,-.008,.066),.042,.018);
        }
        for(int i:{0,16})m.beam(Stripe,f.p(0,p(i,0,0).z,.066),p(i,0,.066),.022,.027);
        stars::compass(m,f.p(k*.721,1.713,.041),{1.,0.,0.},.146);
        // Fine coach lining rises over the paired lamps.
        for(int j=0;j<15;j++){
            auto v=[&](int i){
                double y=(.186+i*.081),z=2.242+.093*blend((y-.18)/.58);
                return f.p(k*y,z,.019);
            };
            m.tube(Stripe,v(j),v(j+1),.012,6);
            auto low=[&](int n){
                const double t=n/15.,y=.186+1.215*t;
                return f.p(k*y,2.242+.093*blend((y-.18)/.58)-.091*std::sin(pi*t),.019);
            };
            m.tube(Stripe,low(j),low(j+1),.012,6);
        }
        m.beam(Stripe,f.p(k*1.047,1.957,.04),f.p(k*1.172,1.321,.04),.018,.018);
    }
    m.beam(Stripe,f.p(0.,1.373,.084),f.p(0.,2.25,.084),.017,.018);
}

void lampDeck(Model& m,const Face& f,bool rear){
    const auto id=f.id;
    if(id==SevenStars){
        coolingGrille(m,f);
        for(int j:{-1,1}){
            unit(m,f,j*1.041,2.091,.624,.26,rear);
            headlamp(m,f.p(j*.211,3.537,.067),.081,!rear,false,Body);
        }
        // The third high beam sits above the two recessed spots on a
        // raised bracket, with a fin running down the centre mullion.
        V lamp{-.505,0.,3.907};
        m.tube(Body,lamp-V{.493,0.,0.},lamp,.155,22);
        m.tube(Paint,lamp-V{.429,0.,0.},lamp-V{.075,0.,0.},.161,22);
        m.box(Body,{-.804,0.,3.772},{.253,.162,.278});
        headlamp(m,lamp,.122,!rear,false,Body);
        for(int i=0;i<15;i++){
            auto pt=[&](int j){return f.p(0,2.318+.097*j,.042);};
            m.beam(Paint,pt(i),pt(i+1),.066,.052);
        }
        return;
    }
    if(id==DD51){
        // The forward lights ride on the long hood. The driving trailer
        // has no hood, so mount the lamps directly on the end panel.
        if(rear)for(int k:{-1,1})unit(m,f,k*1.041,1.893,.563,.292,true);
        return;
    }
    const char* number=id==M250?"M250-3":id==EH500?(f.early?"EH500-3":"EH500-21"):"EF210-2";
    double z=id==M250?2.437:2.319;
    numberPlate(m,f.p(.812,z,.059),{1,0,0},{0,1,0},number,.135,Shell,Seal,false);
    for(int k:{-1,1}){
        unit(m,f,k*(id==M250?.951:1.017),id==M250?1.942:1.958,.694,.294,rear);
        if(id!=EF210){
            // Guards for the two lower plugs.
            m.box(Paint,{-.007,k*.893,1.509},{.128,.936,.346});
            m.tube(Iron,{.061,k*1.304,1.328},{.061,k*1.304,1.58},.024);
            m.tube(Iron,{.061,k*.472,1.329},{.061,k*.472,1.58},.024);
        }
        if(id==M250)headlamp(m,f.p(k*.927,3.56,.102),.075,false,true);
    }
    if(id==M250||id==EH500){
        unit(m,f,0.,3.586,.562,.255,rear);
        m.box(Iron,f.p(0,3.723,-.1),{.325,.674,.039});
    }
    if(id==M250){
        // Unbranded medallion and two raised chevrons.
        for(int i=0;i<32;i++){
            auto v=[&](int j){double a=j*pi/16.;return f.p(.449*std::sin(a),1.982+.276*std::cos(a),.074);};
            m.triangle(Body,f.p(0,1.982,.077),v(i),v(i+1));
            m.tube(Shell,v(i),v(i+1),.013,6);
        }
        for(double y:{-.216,-.083,.05})for(int k:{-1,1})
            m.beam(Shell,{.088,y,1.982+.096*k},{.088,y+.185,1.982},.011,.048);
    }
}

void pilot(Model& m,const Spec& s){
    const bool luxury=s.series==SevenStars;
    const Surface base=luxury?Paint:Alloy;
    drawgear(m,s);
    // The full-depth plough wraps around the centre coupling.
    for(int side:{-1,1}){
        double k=side,w=s.series==M250?1.602:1.51;
        V a{.003,k*.315,.989},b{-.026,k*w,.999},c{-.069,k*(w-.196),.381};
        V d{.009,k*.662,.278},e{.053,k*.312,.421};
        m.quad(base,a,b,c,e);m.triangle(base,c,d,e);
        m.quad(base,c,b,b-V{.427,0,0},c-V{.631,0,0});
        m.beam(Iron,d,e,.021,.025);
        m.beam(Iron,c,d,.026,.022);
        m.box(base,{.022,k*.165,1.067},{.103,.33,.25});
        m.box(Iron,{.035,k*.158,.34},{.138,.341,.127});
        m.box(Shadow,{.042,k*.316,.738},{.067,.049,.46});
        m.box(base,{.058,k*.713,1.062},{.131,.831,.189});
        m.beam(Seal,{.126,0,1.174},{.058,k*1.554,1.174},.039,.037);
        m.beam(Silver,{.116,0,1.162},{.064,k*1.562,1.162},.018,.071);
        m.box(Iron,{-.153,k*1.38,.379},{.412,.486,.039});
        m.box(Silver,{.046,k*1.38,.398},{.045,.485,.026});
        for(double y:{.471,1.193}){
            auto v=V{.017,k*y,.869};
            m.tube(Iron,v-V{.073,0,0},v+V{.056,0,0},.064,9);
            m.tube(Silver,v+V{.051,0,0},v+V{.092,0,0},.044,7);
        }
        for(int j=0;j<12;j++){
            auto at=[&](int i){
                double t=i/12.;
                return V{.106+.065*std::sin(t*pi),k*(1.196*.5*(1.+std::cos(t*pi))+.255*t),
                         .869-.366*std::sin(t*pi)-.235*t};
            };
            m.tube(Rubber,at(j),at(j+1),.032,7);
        }
        for(int j=0;j<6;j++){
            V p{.008,k*(.499+j*.144),.934};
            m.tube(Iron,p-V{.042,0,0},p+V{.011,0,0},.017,6);
        }
    }
}

void cladding(Model& m,const Spec& s,const Face& f){
    const double L=s.nose(),roof=s.roof(),top=roof-.264;
    const auto id=s.bodySeries();
    const bool diesel=id==DD51,elegant=id==SevenStars,cargo=id==M250;
    const double z0=sill(id),z1=brow(id),edge=shoulder(id);
    const double pillar=elegant?.079:id==EH500?.064:diesel?.152:.043;
    const double levels[]={.932,1.073,1.242,1.49,1.649,1.778,2.14,2.18,2.31,z0-.063,z0,z1,z1+.046,top};
    auto roofZ=[&](double y){return top+.264*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));};
    auto arch=[&](double y,double z){return V{0.,.48*std::pow(y/1.65,5),(z-top)/.264}.unit();};
    for(int k:{-1,1}){
        auto coord=[&](int j){
            double lens=edge-.046;
            if(j<=2)return k*pillar*j*.5;
            if(j<=26)return k*(pillar+(lens-pillar)*(j-2)/24.);
            if(j<=28)return k*(lens+.023*(j-26));
            return k*(edge+(1.65-edge)*std::sin((j-28)*pi/24.));
        };
        for(int j=0;j<40;j++){
            double a=coord(j),b=coord(j+1);
            if(a>b)std::swap(a,b);
            for(int i=0;i<13;i++){
                double base=levels[i];
                Surface mat=f.livery(base,true);
                if(s.series==Series::Annaka && mat==Stripe && j>=26)mat=Paint;
                if(i==10 && j>=2 && j<26)mat=Glazing;
                else if(i>=9 && i<=11 && j<28)mat=diesel&&j<2?Paint:Seal;
                else if(cargo && j>=28 && i>8)mat=Seal;
                f.skin(m,mat,a,b,base,levels[i+1]);
            }
            for(double z:{z0-.035,z1+.013})if(j<28)f.skin(m,Rubber,a,b,z,z+.017,.009);
            if(elegant)f.skin(m,Stripe,a,b,1.264,1.281,.012);
            double za=roofZ(a),zb=roofZ(b);
            V p=f.p(a,za),q=f.p(b,zb);
            m.smooth(diesel?Iron:Paint,f.p(a,top),f.p(b,top),q,p,
                     f.n(a,top),f.n(b,top),f.n(b,zb),f.n(a,za));
            m.smooth(diesel?Iron:Paint,p,q,{-L,b,zb},{-L,a,za},
                     arch(a,za),arch(b,zb),arch(b,zb),arch(a,za));
            m.quad(Iron,f.p(b,.932),f.p(a,.932),{-L,a,.932},{-L,b,.932});
        }
        const double y=k*1.65;
        for(int j=0;j<13;j++){
            double z=levels[j],h=levels[j+1];
            V a=f.p(y,z),b=f.p(y,h);
            double x=-L+.359,far=-L+1.013;
            Surface mat=f.livery(z,false);
            if(j==9||j==11)mat=Seal;
            if(j==10){
                V c=a-V{.121,0,0},d=b-V{.121,0,0};
                m.quad(Seal,a,b,d,c);
                m.quad(Glazing,c,d,{far,y,h},{far,y,z});
                m.quad(Seal,{far,y,z},{far,y,h},{far-.069,y,h},{far-.069,y,z});
                m.quad(Glazing,{far-.069,y,z},{far-.069,y,h},{x,y,h},{x,y,z});
                m.quad(Paint,{x,y,z},{x,y,h},{-L,y,h},{-L,y,z});
            }else{
                m.quad(mat,a,b,{-L,y,h},{-L,y,z});
            }
        }
        for(double z:{z0-.017,z1+.029}){
            auto p=f.p(y,z);
            m.beam(Rubber,p,{-L,y,z},.035,.031);
            m.beam(Alloy,p+V{0,k*.021,0},{-L,y+k*.021,z},.013,.017);
        }
        m.box(Iron,{-L+.446,y+.014*k,z0+.12},{.058,.039,.191});
        m.box(Silver,{-L+.446,y+.037*k,z0+.119},{.019,.028,.158});
        if(diesel){
            m.box(Iron,{-L*.5+.093,y,3.696},{L+.328,.282,.088});
            m.box(Rubber,{-L*.5+.093,y,3.636},{L+.325,.251,.038});
        }
        if(elegant){
            m.beam(Stripe,f.p(y,1.276),{-L,y,1.276},.028,.017);
            for(int j=0;j<6;j++){
                V c=f.p(k*(.418+.139*j),3.485,.047);
                m.tube(Body,c-V{.095,0,0},c,.015,7);
            }
        }
        // Service covers and radio aerials on the cab roof.
        m.box(diesel?Iron:Paint,{-L+.441,k*.649,roof-.018},{.634,.4,.148});
        m.tube(Seal,{-L+.386,k*.551,roof+.05},{-L+.386,k*.551,roof+.126},.054,10);
        m.tube(Alloy,{-L+.386,k*.551,roof+.115},{-L+.386,k*.551,roof+.277},.032,10);
    }
    // The driver's sun blind and padded instrument coaming shield the
    // rear of the lighting units. Neither overlaps the glazed opening.
    m.box(Console,{elegant?-1.032:-.783,0,z1+.164},{.184,2.944,.307});
    m.box(Seal,{-.892,0,z1+.048},{.078,2.862,.044});
    for(int k=-1;k<=1;k++){
        m.box(diesel?Moss:Iron,{elegant?-1.132:-.88,.923*k,z1+.17},{.037,.916,.166});
        m.box(Seal,{elegant?-1.155:-.905,.923*k,z1+.155},{.02,.217,.059});
    }
}
}

void powerCab(Model& m,const Spec& s,bool rear){
    if(s.kintaro())return kintaro::cab(m,s.annaka(),rear);
    if(s.momotaro())return koki::efCab(m,s,rear);
    if(s.railCargo())return parcel::nose(m,s,rear);
    Face f{s.bodySeries(),s.series==EH500};
    cladding(m,s,f);
    lampDeck(m,f,rear);
    if(s.series!=DD51 || rear)pilot(m,s);
}
}

namespace rail {
void powerRoof(Model& m,const Spec& s){
    const double L=s.nose(),top=s.roof()-.264;
    const bool diesel=s.series==Series::DD51;
    // Match the last section of the windscreen loft across the access door.
    auto section=[&](int i,double x){
        double y=1.65*std::cos(pi*i/32.);
        return V{x,y,top+.264*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)))};
    };
    for(int j=0;j<32;j++){
        auto n=[&](V p){return V{0,.48*std::pow(p.y/1.65,5),(p.z-top)/.264}.unit();};
        V a=section(j,-L),b=section(j+1,-L),d{-2.43,0,0};
        m.smooth(diesel?Iron:Paint,a,b,b+d,a+d,n(a),n(b),n(b),n(a));
        m.quad(diesel?Paint:Alloy,a+d,b+d,{b.x+d.x,b.y,top},{a.x+d.x,a.y,top});
    }
    m.box(Console,{-L-1.212,0,top-.01},{2.422,3.245,.052});
    for(int k:{-1,1}){
        double y=k*1.65;
        m.box(Paint,{-L-1.215,y-.027*k,(3.32+top)*.5},{2.43,.054,top-3.32});
        m.box(diesel?Iron:Paint,{-L-1.212,y,top},{2.43,diesel?.21:.064,.075});
        m.box(Iron,{-L-1.55,y,1.132},{1.323,.161,.141});
        m.box(Alloy,{-L-1.55,y+.031*k,1.212},{1.357,.176,.038});
        for(double z:{.503,.694,.883}){
            m.box(Iron,{-L-1.587,y-.186*k,z},{.796,.188,.046});
            m.box(Alloy,{-L-1.587,y-.112*k,z+.027},{.771,.052,.015});
        }
        for(double dx:{1.214,1.96})
            m.beam(Iron,{-L-dx,y-.174*k,.469},{-L-dx,y-.089*k,1.081},.056,.094);
    }
}
}
