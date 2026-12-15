#include "Vse.h"
#include "Express.h"

namespace rail::vse {
namespace {
constexpr double lip=.528,tip=1.036,base=1.773,driver=3.347;
constexpr double lower=1.474,upper=1.139;
using express::round;
using express::unit;
double cap(double y){
    return 3.034+.941*std::sqrt(std::max(0.,1.-std::pow(std::abs(y)/1.65,2.604)));
}
// Longitudinal waterlines. The lower nose is a single fairing with a
// sharp tip while the two windscreens are tangent to separate arcs.
double section(double z){
    if(z<tip)return .058+.484*(tip-z);
    const double u=z-tip;
    if(z<driver)return .058+.789*u+.232*u*u+.026*u*u*u;
    return .058+.789*u+.232*u*u+.026*u*u*u-.341*(z-driver);
}
double edge(double z){
    if(z<tip)return 2.036-.137*(tip-z);
    const double v=z-tip;
    return 2.036-.681*v+.899*v*v;
}
double sweep(double y){
    return 1.-std::sqrt(std::max(0.,1.-std::pow(std::abs(y)/1.65,2.93)));
}
V topNormal(double y){
    if(std::abs(y)>=1.65)return {0.,std::copysign(1.,y),0.};
    return V{0.,cap(y-.0001)-cap(y+.0001),.0002}.unit();
}
}
// Project both the wiper and the two rows of trim onto the front skin.
// The shoulder meets the side at a right angle to the transverse axis.
V point(double y,double z,double lift){
    const auto c=cap(y);
    const double flare=round(unit((z-c+.187)/.187));
    const double cheek=sweep(y);
    const double outer=edge(std::min(z,3.034))+.331*std::max(0.,z-3.034);
    const double taper=unit((tip-z)/(tip-lip));
    return {-std::lerp(section(z),outer,cheek)-.346*flare+lift,y*(1.-.136*taper),z};
}

namespace {
struct Band {
    double z[11];
    explicit Band(double y){
        const double v=std::abs(y),a=v/lower,b=v/upper;
        const double sill=base+.062*a*a+.167*round(std::pow(a,4));
        const double brow=3.017-.246*a*a-.208*round(std::pow(a,4));
        const double start=driver+.041*b*b+.073*round(std::pow(b,3));
        const double head=std::min(cap(y)-.042,3.945-.127*b*b-.147*round(std::pow(b,3)));
        z[0]=lip;z[1]=tip;
        z[2]=sill;z[3]=sill+.031;
        z[4]=brow-.041;z[5]=brow;
        z[6]=std::min(cap(y),start);
        z[7]=std::min(cap(y),start+.026);
        z[8]=std::max(z[7],head-.017);
        z[9]=std::max(z[8],head);
        z[10]=cap(y);
    }
};
void shell(Model& m,const Spec& s){
    const express::Hull h(s);
    std::vector<double> cuts={1.094,upper,1.165,1.207,1.303,1.431,1.443,lower,1.532,1.569};
    for(int i=0;i<=32;i++)cuts.push_back(1.65*std::sin(i*pi/64.));
    std::sort(cuts.begin(),cuts.end());
    for(int k:{-1,1})for(size_t i=1;i<cuts.size();i++){
        const double left=cuts[i-1],right=cuts[i];
        const double a=k>0?left:-right,b=k>0?right:-left;
        const Band start(a),end(b);
        const Surface rim=right<=lower?Seal:Paint;
        const Surface frame=right<=upper?Seal:Paint;
        const Surface surfaces[]={Paint,Paint,rim,right<=1.443?Glazing:rim,rim,Paint,frame,
                                   right<=1.094?Glazing:frame,frame,Paint};
        constexpr int n[]={4,4,1,15,1,6,1,9,1,6};
        for(int j=0;j<10;j++){
            const double z=start.z[j],p=start.z[j+1],w=end.z[j],q=end.z[j+1];
            if(p<=z && q<=w)continue;
            auto normal=[&](double y,double level,double dv){
                if(level>=cap(y)-.0001)return topNormal(y);
                return h.normal(y,level+dv);
            };
            for(int t=0;t<n[j];t++){
                const double u=double(t)/n[j],v=double(t+1)/n[j];
                const double c=std::lerp(z,p,u),d=std::lerp(w,q,u),e=std::lerp(w,q,v),f=std::lerp(z,p,v);
                m.smooth(surfaces[j],point(a,c),point(b,d),point(b,e),point(a,f),
                         normal(a,c,.0002),normal(b,d,.0002),normal(b,e,-.0002),normal(a,f,-.0002));
            }
        }
        auto at=[](double y,double u){
            auto p=point(y,cap(y));
            return V{std::lerp(p.x,-seam,u),y,p.z-.06*u};
        };
        // A narrow triangular quarter light on either side of the cab.
        auto glazing=[&](double u,double v,Surface mat){
            m.smooth(mat,at(a,u),at(b,u),at(b,v),at(a,v),topNormal(a),topNormal(b),topNormal(b),topNormal(a));
        };
        if(left>=1.165 && right<=1.532){
            glazing(0,.134,Paint);
            glazing(.134,.158,Seal);
            glazing(.158,.724,right<=1.207 || left>=1.474?Seal:Glazing);
            glazing(.724,.739,Seal);
            glazing(.739,1.,Paint);
        }else glazing(0,1.,Paint);
        m.quad(Iron,point(b,lip),point(a,lip),{-2.704,a,lip},{-2.704,b,lip});
    }
}
void flank(Model& m,int k){
    const double y=k*1.65;
    auto panel=[&](Surface mat,double z,double h,double a,double b,int n=1){
        auto p=[&](double height,double d){
            return d<0?point(y,height)+V{d+1.,0,0}:V{-d,y,height};
        };
        for(int j=0;j<n;j++){
            const double v=std::lerp(z,h,double(j)/n),w=std::lerp(z,h,double(j+1)/n);
            m.quad(mat,p(v,a),p(v,b),p(w,b),p(w,a));
        }
    };
    panel(Paint,lip,tip,-1,seam,4);
    panel(Paint,tip,1.691,-1,seam,8);
    panel(Paint,1.691,1.761,-1,seam,2);
    panel(Paint,1.761,ledge,-1,seam);
    // Swept sill, tapering to the chrome strip just below the side glass.
    m.quad(Stripe,{-seam,y+k*.004,1.719},{-seam,y+k*.004,1.788},
                  {-2.232,y+k*.004,1.759},{-2.232,y+k*.004,1.752});
    auto opening=[](double z){
        const double t=unit((z-ledge)/.814);
        return 2.171+1.103*t+1.148*round(t);
    };
    constexpr double split=4.497;
    auto above=[&](double t){return ledge+.814*t;};
    for(int j=0;j<28;j++){
        auto h=above(std::sin(j*pi/56.)),z=above(std::sin((j+1)*pi/56.));
        auto p=[&](double t,double dt){return V{-opening(t)-dt,y,t};};
        m.quad(Paint,point(y,h),p(h,0),p(z,0),point(y,z));
        m.quad(Seal,p(h,0),p(h,.049),p(z,.049),p(z,0));
        m.quad(Glazing,p(h,.049),{-split,y,h},{-split,y,z},p(z,.049));
    }
    panel(Glazing,ledge,ledge+.814,split,seam);
    m.box(Seal,{-split,y-.012*k,ledge+.407},{.043,.046,.814});
    m.box(Seal,{-4.425,y-.024*k,ledge},{4.509,.061,.033});
    m.box(Seal,{-5.552,y-.021*k,ledge+.81},{2.261,.056,.033});
    panel(Paint,ledge+.814,2.974,-1,seam,20);
    // The roof tapers into the main arch. Close the small triangular
    // strip along its edge without overpainting the start of the roof.
    const V top=point(y,cap(y));
    for(int j=0;j<12;j++){
        auto p=point(y,2.974+j*.005),q=point(y,2.974+(j+1)*.005);
        m.triangle(Paint,p,{-seam,y,2.974},q);
    }
    m.beam(Paint,top,{-seam,y,2.974},.017,.012);
    // Rolled fairing extension below the saloon. The wheel inspection
    // camera lifts the near side to expose the two smaller idler wheels.
    m.quad(Paint,{-2.342,y,lip},{-seam,y,lip},{-seam,y,.234},{-3.049,y,.234});
    m.box(Seal,{-4.797,y,.244},{3.771,.031,.021});
    m.box(Alloy,{-5.384,y-.029*k,.819},{2.613,.069,.023});
    m.box(Paint,{-5.391,y+.002*k,.785},{2.572,.029,.047});
    for(int j=0;j<3;j++){
        const double x=-4.86-.65*j;
        m.box(Seal,{x,y+k*.009,.69},{.207,.018,.038});
        m.box(Silver,{x,y+k*.02,.69},{.177,.018,.023});
    }
}
void lookout(Model& m){
    // Flush ash trim below the low, wrap-around observation window.
    auto at=[](int j,double t){
        const double y=1.558*j/21.;
        auto p=point(y,base,-.137);
        return V{std::lerp(p.x,-1.847,t),y,1.746-.022*t};
    };
    for(int j=-21;j<21;j++){
        const V a=at(j,0.),b=at(j+1,0.),c=at(j+1,1.),d=at(j,1.),drop{0,0,.697};
        m.quad(Console,a,b,c,d);
        m.beam(Seal,a,b,.074,.072);
        m.beam(CherryWood,c,d,.068,.113);
        m.quad(Oak,d,c,c-drop,d-drop);
        m.beam(Silver,d-V{0,0,.159},c-V{0,0,.159},.027,.052);
    }
    m.box(Carpet,{-4.237,0,low-.036},{5.011,3.117,.072});
    m.box(Seal,{-1.736,0,1.777},{.152,.382,.047});
    for(int k:{-1,1}){
        m.box(Oak,{-4.446,k*1.557,1.451},{4.481,.062,.776});
        m.box(CherryWood,{-4.474,k*1.466,1.806},{4.384,.226,.059});
        m.box(CamphorWood,{-4.441,k*1.494,1.851},{4.427,.187,.046});
        m.box(Seal,{-4.826,k*1.591,1.859},{3.729,.05,.053});
        for(int j=0;j<12;j++)m.box(Iron,{-1.367+j*.026,k*.609,1.779},{.012,.754,.029});
        // Shoe rests along the lower edge of the bulkhead.
        m.tube(Silver,{-1.945,k*.216,1.289},{-1.945,k*1.346,1.289},.022,12);
        // Bridge the top of the panorama to the underside of the
        // operating deck. A pair of slim LED signs faces the cabin.
        m.box(Linen,{-4.923,k*.692,2.885},{3.514,1.392,.038});
        m.beam(Linen,{-6.675,k*1.262,2.856},{-6.675,k*1.559,2.646},.047,.079);
        m.box(Iron,{-4.644,k*1.273,2.859},{3.206,.117,.031});
        m.box(Light,{-4.653,k*1.265,2.849},{3.144,.051,.018});
        for(int j=0;j<21;j++){
            const double y=k*lower*j/21.,v=k*lower*(j+1)/21.;
            V a=point(y,Band(y).z[5]-.015,-.077),b=point(v,Band(v).z[5]-.015,-.077);
            m.quad(Linen,a,b,{-3.388,b.y,2.884},{-3.388,a.y,2.884});
            m.beam(Seal,a,b,.08,.062);
            auto dash=[](double y){return point(y,driver,-.062);};
            a=dash(y);b=dash(v);
            m.quad(CabSlate,a,b,{-4.246,b.y,3.302},{-4.246,a.y,3.302});
            m.beam(Seal,a,b,.065,.054);
        }
        // Wrapped cabin reveal. Keep the inner frame off the end
        // passenger's line of sight through the panoramic screen.
        for(int j=0;j<16;j++){
            double t=j/16.,u=(j+1)/16.;
            auto pillar=[&](double level){
                const auto b=Band(lower);
                return point(k*lower,std::lerp(b.z[2],b.z[5],level),-.057);
            };
            auto end=[&](double level){
                return V{-2.196-1.128*level,k*1.568,ledge+.664*level};
            };
            m.quad(Linen,pillar(t),pillar(u),end(u),end(t));
            m.beam(Linen,pillar(t),pillar(u),.083,.071);
        }
        m.beam(Linen,{-3.387,k*1.398,2.876},{-seam,k*1.398,2.876},.187,.064);
        m.quad(Linen,{-3.438,k*1.382,2.892},{-seam,k*1.382,2.892},
                     {-seam,k*1.573,2.681},{-3.438,k*1.573,2.681});
    }
}
}

void cab(Model& m,const Spec& s,bool rear){
    shell(m,s);
    for(int k:{-1,1})flank(m,k);
    const express::Hull h(s);
    // Projector pair and smaller paired tail lamps in a single dark
    // recess. The joint follows the change in slope under the lenses.
    h.oval(m,Body,0,1.143,1.276,.228,.21,.024);
    h.oval(m,Seal,0,1.142,1.217,.213,.22,.034);
    for(int k:{-1,1}){
        h.projector(m,k*.139,1.141,.068,rear?Iron:Light,.074);
        h.projector(m,k*.417,1.141,.046,rear?RedLight:Carmine,.058);
        h.line(m,Alloy,k*.628,1.225,k*.891,.569,.006,.012,13);
        h.line(m,Alloy,0.,.57,k*.865,.57,.005,.011,11);
    }
    lookout(m);
}
}
