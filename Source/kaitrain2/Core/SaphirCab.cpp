#include "Saphir.h"
#include "Express.h"
#include "CarGlass.h"

namespace rail::izu {
// The face is continuous from the snow skirt to the two curved
// windscreen corners. Wipers and lights follow this same surface.
V point(double y,double z,double raise){
    const double ankle=.061*express::round(express::unit((.413-z)/.264));
    const double tilt=.066*(z-.14)+.448*std::max(z-1.121,0.)+.531*express::round(express::unit((z-2.746)/.98));
    const double taper=.061*y*y+.204*express::arc(y,.84)+.163*express::arc(y,1.293);
    return {-ankle-.078-tilt-taper+raise,y,z};
}
namespace {
constexpr int last=31;
V normal(V p){
    double y=p.y,z=p.z;
    V a=point(y+.0001,z,0.)-point(y-.0001,z,0.);
    V b=point(y,z+.0001,0.)-point(y,z-.0001,0.);
    if(std::abs(y)>1.64999)return {0.,y<0.?-1.:1.,0.};
    return a.cross(b).unit();
}
double horizon(double y){
    const double d=std::max(0.,y-1.05);
    return 3.697-.069*y*y-.2891475*express::round(d/.6);
}
double edge(int i){
    if(i<=2)return .727+.024*i;
    if(i<=4)return .806+.031*(i-3);
    if(i<8)return .855+.066*(i-5);
    if(i<=16)return 1.014+(i-8)*.044;
    return i==17?1.374:i==18?1.321:i==19?1.272:1.26;
}
double width(int i,int j){
    double w=edge(i);
    if(j<=14)return w*j/14.;
    if(j==15)return w+.035;
    if(j==16)return w+.126;
    return w+.126+(1.524-w)*std::sin((j-16)*pi/30.);
}
double level(int i,double y){
    constexpr double legs[]={.149,.231,.481,.718,1.092,1.371,1.617,1.689,1.754};
    if(i==20)return horizon(y);
    if(i<=5)return legs[i];
    double q=std::min(1.,y/edge(i));
    const double sill=1.773+.024*q*q+.068*std::pow(q,10);
    if(i<=7)return sill-(i==6?.127:.061);
    double visor=3.523-.029*q*q-.153*std::pow(q,9.);
    const double blend=express::unit((y-edge(i))/(1.65-edge(i)));
    double topEdge=std::lerp(visor,3.114,blend);
    if(i==19)return topEdge+.044+.058*blend;
    return std::lerp(sill,topEdge,(i-8)/10.);
}
V front(int i,int j,int k){
    const double y=width(i,j);
    return point(k*y,level(i,y),0.);
}
void nose(Model& m,int k){
    for(int j=0;j<last;j++){
        for(int i=0;i<20;i++){
            auto a=front(i,j,k),b=front(i,j+1,k),c=front(i+1,j+1,k),d=front(i+1,j,k);
            Surface mat=k==1?Body:Paint;
            if(j<16)mat=Stripe;
            if(i>=2 && i<4 && j<16)mat=Seal;
            if(i>=6 && i<19 && j<15)mat=i>=8 && i<18 && j<14?Glazing:Seal;
            if(i==19)mat=j<8 || j>=15?Stripe:Body;
            if(k<0){std::swap(a,b);std::swap(c,d);}
            m.smooth(mat,a,b,c,d,normal(a),normal(b),normal(c),normal(d));
        }
        const auto a=front(0,j,k),b=front(0,j+1,k);
        m.quad(Iron,a,b,{-2.015,b.y,.383},{-2.015,a.y,.383});
    }
    // The centre of the roof flares from the thin white brow stripe.
    // Fan out onto an elliptical roof exactly tangent at the side.
    auto at=[&](int i,int j){
        const auto a=front(20,j,k);
        double t=i/16.;
        // The white band rounds the corner over the side glass. End
        // exactly on the 0.187 radian break of the shoulder extrusion.
        const double from=width(20,24),to=.884+.766*std::cos(.187);
        double y=std::abs(a.y);
        const double u=y<from?express::unit((y-1.184)/(from-1.184)):(1.65-y)/(1.65-from);
        y+=(to-from)*u*express::ease(t*2.14);
        double z=top-.63*express::round(express::unit((y-.884)/.766));
        double v=1.-std::pow(1.-t,4);
        return V{std::lerp(a.x,-seam,t),y*k,std::lerp(a.z,z,v)};
    };
    auto nrm=[&](int i,int j){
        V u=at(i,std::min(j+1,last))-at(i,std::max(j-1,0));
        V v=at(std::min(16,i+1),j)-at(std::max(0,i-1),j);
        return (u.cross(v)*k).unit();
    };
    for(int i=0;i<16;i++)for(int j=0;j<last;j++){
        V a=at(i,j),b=at(i,j+1),c=at(i+1,j+1),d=at(i+1,j);
        V p=nrm(i,j),q=nrm(i,j+1),r=nrm(i+1,j+1),s=nrm(i+1,j);
        if(!i){p=normal(a);q=normal(b);}
        if(k<0){std::swap(a,b);std::swap(c,d);std::swap(p,q);std::swap(r,s);}
        m.smooth((j<8 && i<15) || j>=24?Stripe:Body,a,b,c,d,p,q,r,s);
    }
    // Narrowing white pillars wrap towards the side windows.
    const double y=1.65*k;
    auto side=[&](double d,double z){return V{-d,y,z};};
    for(int i=0;i<20;i++){
        auto a=front(i,last,k),b=front(i+1,last,k);
        double right=i<5?2.535:2.511;
        if(i==0)right=1.556;
        if(i==1)right=1.937;
        if(i==2)right=2.364;
        const double next=i==0?1.937:i==1?2.364:i==2?2.535:i==4?2.511:right;
        if(i<8 || i>=17){
            m.quad(Paint,a,b,side(next,b.z),side(right,a.z));
        }else{
            auto inner=[&](V v){return v-V{.15,0.,0.};};
            auto seal=[&](V v){return inner(v)-V{.048,0.,0.};};
            const bool bottom=i==8;
            auto cut=[&](V v){return v-V{.16+.185*express::ease((v.z-2.727)/.46),0.,0.};};
            m.quad(Stripe,a,b,inner(b),inner(a));
            m.quad(Seal,inner(a),inner(b),seal(b),seal(a));
            V u=side(2.307,a.z),v=side(2.307,b.z);
            m.quad(bottom?Body:Glazing,seal(a),seal(b),v,u);
            m.quad(Body,u,v,side(2.376,b.z),side(2.376,a.z));
            m.quad(Paint,side(2.376,a.z),side(2.376,b.z),side(next,b.z),side(right,a.z));
            if(!bottom){
                m.box(Body,{-1.694,k*1.65,(a.z+b.z)*.5},{.044,.046,b.z-a.z});
                m.quad(Body,cut(a)+V{0,.003*k,0},cut(b)+V{0,.003*k,0},
                       seal(b)+V{0,.003*k,0},seal(a)+V{0,.003*k,0});
            }
        }
    }
    // Taper of the skirt ahead of the leading wheel.
    m.quad(Paint,side(2.535,.718),side(3.619,.872),side(3.619,1.117),side(2.535,1.092));
    m.quad(Paint,side(2.535,1.092),side(2.511,1.371),side(2.511,1.118),side(3.619,1.117));
    m.box(Silver,{-2.846,1.636*k,1.115},{.704,.071,.057});
    m.box(Paint,{-3.407,1.621*k,2.152},{.428,.058,2.14});
    m.box(Seal,{-2.853,k*1.609,1.611},{.689,.072,.957});
    m.box(Paint,{-2.853,k*1.649,1.61},{.628,.025,.872});
    m.box(Paint,{-2.853,k*1.618,3.075},{.688,.064,.308});
    m.box(Body,{-2.853,k*1.647,3.012},{.684,.038,.035});
    for(bool in:{false,true})
        glass::window(m,-2.853,k*(in?1.581:1.65),.423,2.491,.655,.69,Body,.442,.169,in);
    for(int n:{-1,1}){
        m.box(Seal,{-2.853+.332*n,k*1.653,2.086},{.027,.019,1.876});
        m.box(Silver,{-2.853+.276*n,k*1.673,2.256},{.012,.036,.792});
        m.box(Seal,{-3.078,k*1.665,1.668+.323*n},{.077,.028,.093});
        m.box(Alloy,{-3.087,k*1.691,1.667+.323*n},{.102,.026,.029});
    }
}

void lenses(Model& m,int k,bool rear){
    // Two banks of five recessed LED cells sit beside each tow socket.
    auto corner=[&](double j,double h,double offset){
        return point(k*(1.157+j+.224*h),1.017+h+.106*j,offset);
    };
    for(int i=-6;i<6;i++){
        const double l=i*.047,r=l+.047;
        m.quad(Seal,corner(l,-.167,.027),corner(r,-.167,.027),corner(r,.167,.027),corner(l,.167,.027));
        m.quad(Body,corner(l,-.135,.034),corner(r,-.135,.034),corner(r,.135,.034),corner(l,.135,.034));
        for(int j:{-1,1})
            m.tube(Alloy,corner(l,.144*j,.036),corner(r,.144*j,.036),.011,6);
    }
    for(int i=-2;i<=2;i++)for(int n:{-1,1}){
        auto center=corner(i*.094,n*.056,.06),d=normal(center);
        m.tube(Silver,center-d*.035,center,.045,10);
        m.tube(Seal,center,center+d*.004,.039,9);
        m.tube(!rear && n==1?Light:CabMist,center+d*.004,center+d*.011,.033,9);
    }
    if(!rear)m.lamps.push_back({corner(0,.055,.096),.092,normal(corner(0,.055,0.))});

    // White accent triangles at the two upper corners turn red at the tail.
    V a=point(k*1.073,3.407,.016),b=point(k*1.296,3.312,.016);
    V c=point(k*1.236,3.131,.016);
    m.triangle(Seal,a,b,c);
    V center=(a+b+c)*(1./3.);
    auto inner=[&](V v){return center+(v-center)*.696+V{.008,0,0};};
    m.triangle(rear?RedLight:Enamel,inner(a),inner(b),inner(c));
    if(rear)m.lamps.push_back({center+V{.037,0,0},.081,normal(center)});
}
void coupler(Model& m){
    for(int k:{-1,1}){
        for(int i=0;i<8;i++){
            double a=i*.067*k,b=a+k*.067;
            auto panel=[&](double y,double z,double d){return point(y,z,d);};
            m.quad(Seal,panel(a,.567,.025),panel(b,.567,.025),panel(b,1.088,.025),panel(a,1.088,.025));
        }
        V v=point(.537*k,.588,.031);
        m.tube(Silver,v,point(.378*k,.172,.026),.009,6);
        m.tube(Seal,point(.646*k,.642,.017),point(.405*k,.239,.022),.014,7);
        m.box(Body,{-.165,.311*k,.895},{.142,.107,.146});
        m.tube(Iron,{-.17,.34*k,.924},{-.049,.34*k,.924},.044,7);
        m.tube(Zinc,{-.051,.34*k,.924},{-.044,.34*k,.924},.022,6);
        m.tube(Seal,{-.058,.175*k,.692},{-.128,.361*k,.618},.026,8);
    }
    m.box(Iron,{-.115,0,.901},{.231,.414,.23});
    m.box(Body,{-.054,0,.741},{.112,.572,.07});
    m.box(Alloy,{.002,0,.902},{.023,.294,.172});
    m.box(Seal,{.016,-.064,.913},{.012,.141,.111});
    m.tube(Iron,{.012,.073,.904},{.116,.073,.904},.054,8);
    m.tube(Alloy,{.114,.073,.904},{.121,.073,.904},.039,8);
    m.box(Body,{-.105,0,1.013},{.243,.258,.085});
}
}
void cab(Model& m,const Spec&,bool rear){
    for(int k:{-1,1}){
        nose(m,k);
        lenses(m,k,rear);
        m.box(Console,{-3.09,k*1.484,1.573},{1.072,.191,.864});
        m.box(Seal,{-2.789,k*1.518,3.098},{1.461,.129,.226});
    }
    coupler(m);
    m.box(Seal,{-1.332,0,1.742},{1.21,1.845,.071});
    m.box(Console,{-1.546,0,1.975},{.903,2.497,.327});
    // Recess the ledge into the curved white panel without clipping
    // through the cheeks below the glass.
    for(int i=-15;i<15;i++){
        V a=point(i*.079,1.731,-.039),b=point((i+1)*.079,1.731,-.039);
        m.quad(Seal,a,b,{-1.645,b.y,2.118},{-1.645,a.y,2.118});
    }
    m.box(Iron,{-2.471,0,1.386},{2.303,2.905,.493});
    m.box(Carpet,{-2.655,0,1.654},{1.949,3.077,.058});
    m.box(Body,{-2.939,0,3.584},{1.391,2.571,.075});
}
}
