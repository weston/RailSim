#include "Lse.h"
#include "Express.h"
#include "NumberPlate.h"

namespace rail::lse {
namespace {
// Separate profiles down the centre and along the sides. The large
// window is raked 48 degrees. A shallow transverse curve carries the
// cream band around the cheeks to a straight return at the side.
struct Station{double z,front,corner,width;};
constexpr Station profile[]={
    {.317,.142,1.595,1.437},{.411,.154,1.636,1.449},{.876,.177,1.699,1.502},
    {.917,.117,1.544,1.573},{1.012,.098,1.532,1.605},{1.264,.071,1.534,1.638},
    {1.336,.066,1.547,1.643},{1.352,.065,1.552,1.644},{1.579,.194,1.722,1.65},
    {1.761,.31,1.865,1.65},{1.822,.357,1.921,1.65},{1.849,.382,1.945,1.65},
    {2.699,1.147,2.583,1.65},{2.737,1.19,2.617,1.65},{2.808,1.273,2.72,1.65},
    {2.916,1.556,3.071,1.65},{2.998,1.903,3.323,1.643},
    {3.034,2.059,3.418,1.635},{3.12,2.481,3.608,1.593},{3.203,3.02,3.827,1.477},
    {3.289,3.113,3.909,1.389},{3.338,3.164,3.974,1.335},
    {3.379,3.209,4.015,1.303},{3.824,3.634,4.347,1.224},
    {3.861,3.679,4.389,1.201},{3.907,3.74,4.433,1.137},
    {3.967,3.822,4.512,.951},{4.016,3.908,4.584,.718},
    {4.047,3.988,4.641,.39},{4.06,4.13,4.716,.029}
};
Station section(double z){
    for(size_t i=1;i<std::size(profile);++i){
        const Station a=profile[i-1],b=profile[i];
        if(z>b.z)continue;
        const double v=std::clamp((z-a.z)/(b.z-a.z),0.,1.);
        return {z,std::lerp(a.front,b.front,v),std::lerp(a.corner,b.corner,v),std::lerp(a.width,b.width,v)};
    }
    return profile[std::size(profile)-1];
}
}
V point(double y,double z,double lift){
    const auto ring=section(z);
    const double u=std::clamp(y/1.65,-1.,1.);
    const double square=u*u;
    const double round=1.-std::sqrt(std::max(0.,1.-square*square*square));
    const double x=std::lerp(ring.front,ring.corner,.19*square+.81*round);
    return {-x+lift,u*ring.width,z};
}

namespace {
V bulb(double y,double z){
    const auto a=point(y-.0001,z),b=point(y+.0001,z),c=point(y,z-.0001),d=point(y,z+.0001);
    return (b-a).cross(d-c).unit();
}
Surface front(double v,double h){
    if(h<1.579)return Paint;
    if(h<1.761)return Stripe;
    if(h<1.849)return h<1.822?Silver:Seal;
    if(h<2.699){
        if(v>.712 && v<.746)return Silver;
        if(v>.702 && v<.757)return Seal;
        return Glazing;
    }
    if(h<2.737)return Seal;
    if(h<2.808)return Silver;
    if(h<3.203)return Paint;
    if(h<3.338)return Body;
    if(h<3.861){
        if(h<3.379 || h>3.824 || v<.036)return Seal;
        return Glazing;
    }
    return Body;
}
void shell(Model& m){
    // A pair of thin diagonal posts divide the broad lower lights.
    std::vector<double> column;
    for(int i=0;i<=56;i++)column.push_back(-1.65*std::cos(pi*i/56));
    for(double y:{.036,.702,.712,.746,.757})for(int k:{-1,1})column.push_back(k*y);
    std::sort(column.begin(),column.end());
    for(size_t i=1;i<column.size();i++){
        const double a=column[i-1],b=column[i];
        for(size_t j=1;j<std::size(profile);j++){
            const double h=profile[j-1].z,t=profile[j].z;
            const auto mat=front(std::abs(.5*(a+b)),.5*(h+t));
            m.smooth(mat,point(a,h),point(b,h),point(b,t),point(a,t),
                       bulb(a,h),bulb(b,h),bulb(b,t),bulb(a,t));
        }
        const V u=point(a,.317),v=point(b,.317);
        m.quad(Iron,u,{-1.75,u.y,.317},{-1.75,v.y,.317},v);
        m.quad(Body,point(a,4.06),point(b,4.06),{-seam,b/1.65*.029,4.06},{-seam,a/1.65*.029,4.06});
    }
}
void flank(Model& m,int k){
    auto sheet=[&](Surface mat,double z,double h,double a,double b,double c,double d,double lift=0.){
        auto p=[&](double x,double v){return V{-x,k*(section(v).width+lift),v};};
        m.quad(mat,p(a,z),p(b,z),p(d,h),p(c,h));
    };
    for(size_t j=1;j<std::size(profile);j++){
        auto l=profile[j-1],u=profile[j];
        const double z=l.z,h=u.z;
        if(z<.917){
            auto lip=[](double v){return 1.948+.704*express::unit((v-.447)/.47);};
            sheet(Paint,z,h,l.corner,lip(z),u.corner,lip(h));
            continue;
        }
        if(z==1.849 || z==3.379){
            const bool upper=z>3.;
            const auto mat=upper?Body:Paint;
            const double cross=upper?4.62:3.58,post=upper?.036:.026,end=upper?5.226:5.078;
            const auto rear=upper?end-.376:end;
            sheet(Glazing,z,h,l.corner,cross-post,u.corner,cross-post);
            sheet(upper?Seal:Silver,z,h,cross-post,cross+post,cross-post,cross+post);
            sheet(Glazing,z,h,cross+post,end,u.corner>cross?u.corner:cross+post,rear);
            sheet(mat,z,h,end,seam,rear,seam);
            auto rail=[&](double x,double v){return V{-x,k*(section(v).width+.005),v};};
            m.beam(upper?Seal:Silver,rail(end,z),rail(rear,h),.064,.042);
            m.beam(upper?Silver:Seal,rail(end-.017,z),rail(rear-.017,h),.021,.022);
            m.box(Seal,{-cross,k*(l.width-.024),(z+h)*.5},{post*1.7,.041,h-z});
            continue;
        }
        if(z>=3.338 && h<=3.861){
            sheet(Body,z,h,l.corner,seam,u.corner,seam);
            const double a=z>3.7?4.848:5.226;
            sheet(Seal,z,h,l.corner,a,u.corner,a,.003);
            continue;
        }
        if(z>=1.761 && h<=2.808){
            sheet(Paint,z,h,l.corner,seam,u.corner,seam);
            sheet(z==1.822 || z==2.699?Seal:Silver,z,h,l.corner,5.082,u.corner,5.082,.005);
            continue;
        }
        Surface mat=z<1.579?Paint:z<1.761?Stripe:z<2.998?Paint:Body;
        sheet(mat,z,h,l.corner,seam,u.corner,seam);
        if(z>=2.916 && z<3.203){
            auto edge=[](double v){return std::lerp(seam,3.827,(v-2.916)/.287);};
            if(z>=2.998)sheet(Paint,z,h,l.corner,edge(z),u.corner,edge(h),.003);
        }
    }
    // Twin pinstripes make a short return inside the swept grey panel.
    auto p=[&](double d,double z){return V{-d,k*(section(z).width+.008),z};};
    for(int i=0;i<9;i++){
        auto v=[&](int n){return 1.023+n*.036;};
        auto tip=[&](int n){return 1.943+.571*std::pow((9.-n)/9.,1.8);};
        m.quad(Body,p(tip(i),v(i)),p(seam,v(i)),p(seam,v(i+1)),p(tip(i+1),v(i+1)));
    }
    for(double z:{1.134,1.247})sheet(Stripe,z,z+.024,z<1.2?2.511:2.334,seam,z<1.2?2.511:2.334,seam,.014);
    // Loft back from the actual cab perimeter. The first section of
    // the air conditioner sits above the arched saloon roof.
    const double stop=seam+1.619;
    auto edge=[&](double z){return V{-seam,k*section(z).width,z};};
    auto crown=[&](int i){
        const double angle=(16-i)*pi/32.;
        return V{-stop,k*(1.65-.279*.054)*std::sin(angle),
                       shoulder+(arch-shoulder)*std::pow(std::cos(angle),.727)};
    };
    constexpr double heights[]={3.034,3.12,3.203,3.289,3.338,3.379,3.49,3.603,
        3.713,3.824,3.861,3.907,3.967,4.016,4.047,4.06};
    for(int i=0;i<16;i++){
        const auto a=edge(heights[i]);
        const auto b=i==15?V{-seam,0,4.06}:edge(heights[i+1]);
        const auto c=crown(i+1),d=crown(i);
        auto sideNormal=[&](int j){
            const V forward=(a-d+b-c)*.5;
            const auto slope=j==0?V{0,0,1}:j==16?V{0.,-double(k),0.}:crown(j+1)-crown(j-1);
            return slope.cross(forward).unit()*k;
        };
        m.smooth(Body,a,b,c,d,sideNormal(i),sideNormal(i+1),sideNormal(i+1),sideNormal(i));
    }
}

void observation(Model& m){
    // Low front shelf, central air intake and slim valance behind the sill.
    m.box(Carpet,{-3.444,0,low-.06},{3.827,3.087,.12});
    m.box(Carpet,{-1.384,0,low-.06},{.63,2.627,.12});
    m.box(Oak,{-1.006,0,1.394},{.069,2.691,.606});
    m.box(CherryWood,{-1.082,0,1.699},{.079,2.647,.118});
    m.box(Seal,{-1.05,0,1.308},{.029,.881,.261});
    for(int i=0;i<9;i++)m.box(Alloy,{-1.071,0,1.199+i*.027},{.024,.873,.009});
    for(int i=0;i<36;i++){
        const double a=(i-18)*.088,b=a+.088;
        auto at=[](double y){
            const auto p=point(y,1.809);
            return V{p.x-.036,p.y,1.769};
        };
        const V p=at(a),q=at(b),r{std::min(-1.142,q.x-.046),q.y,1.769},
                t{std::min(-1.142,p.x-.046),p.y,1.769};
        m.quad(CherryWood,p,q,r,t);
        m.beam(Oak,t,r,.034,.034);
        auto arch=[](double y){
            auto v=point(y,2.762);
            return V{v.x-.056,v.y,2.751};
        };
        auto edge=[&](double y){return V{-2.707,y,2.96-.201*std::pow(y/1.6,4)};};
        m.quad(Linen,arch(a),arch(b),edge(b),edge(a));
        m.quad(Linen,edge(a),edge(b),{-seam,b,edge(b).z},{-seam,a,edge(a).z});
    }
    for(int k:{-1,1}){
        const double y=k*1.529;
        m.box(Oak,{-3.69,y,1.443},{3.316,.119,.699});
        m.box(CherryWood,{-3.692,k*1.499,1.778},{3.315,.217,.044});
        m.box(Silver,{-3.689,k*1.401,1.749},{3.311,.015,.028});
        m.box(Oak,{-5.209,k*1.549,2.262},{.229,.123,.816});
        m.box(Linen,{-4.079,k*1.573,2.733},{2.51,.133,.086});
        m.box(Seal,{-3.838,k*1.473,2.823},{2.948,.041,.019});
        m.box(Light,{-3.829,k*1.181,2.881},{2.916,.066,.028});
        // The padded return joins the instrument hood to the side
        // window. The orange outer skin stays below this inner ledge.
        m.box(Seal,{-4.574,k*1.139,3.326},{1.446,.133,.039});
        m.box(CabSlate,{-4.558,k*1.141,3.122},{1.493,.086,.391});
        m.box(CabGreen,{-4.607,k*1.095,3.27},{1.368,.045,.063});
        m.box(Seal,{-4.77,k*1.072,3.177},{.497,.022,.087});
        m.box(Alloy,{-4.771,k*1.056,3.172},{.389,.017,.021});
        m.box(Iron,{-3.828,k*1.116,3.027},{.093,.121,.183});
    }
    m.box(Seal,{-4.47,0,2.914},{1.727,2.238,.026});
    m.box(CabSlate,{-5.322,0,3.476},{.043,2.209,.896});
    m.box(Iron,{-4.452,0,3.965},{1.641,1.523,.036});
    for(int k:{-1,1}){
        m.box(Console,{-4.612,k*.585,3.942},{.591,.265,.051});
        for(int j=0;j<5;j++)m.box(Iron,{-4.44-.034*j,k*.585,3.914},{.018,.183,.012});
    }
}
void headboard(Model& m,const express::Hull& h,bool rear){
    // A light box between pairs of recessed rectangular lamp clusters.
    h.oval(m,Body,0,1.555,1.109,.327,.243,.015);
    h.oval(m,Silver,0,1.555,1.078,.309,.238,.024);
    h.oval(m,Seal,0,1.555,1.013,.279,.209,.034);
    h.oval(m,Linen,0,1.555,.946,.248,.199,.041);
    // Use physical lettering for renderers without the scrolling headboard.
    Model letters;
    numberPlate(letters,{},{1,0,0},{0,1,0},"HAKONE",.092,Iron,Stripe,false);
    m.mount(letters,{point(0,1.555,.053),{.86,0,.51},{0,1,0},{-.51,0,.86}});
    for(int k:{-1,1}){
        const auto y=k*.986;
        h.oval(m,Silver,y,1.548,.721,.322,.192,.018);
        h.oval(m,Seal,y,1.548,.687,.291,.212,.028);
        h.oval(m,Iron,y,1.548,.628,.252,.238,.037);
        h.oval(m,Alloy,k*.903,1.559,.244,.17,.317,.045);
        h.projector(m,k*.903,1.559,.076,rear?Iron:Light,.078);
        h.oval(m,Seal,k*1.186,1.552,.124,.196,.372,.049);
        h.oval(m,rear?RedLight:Carmine,k*1.186,1.552,.097,.172,.397,.059);
        h.line(m,Silver,k*.571,1.428,k*.571,1.715,.007,.029,6);
        h.oval(m,Seal,k*.726,.566,.617,.276,.566,.016);
        h.oval(m,Iron,k*.726,.566,.56,.237,.554,.023);
        for(int j=0;j<7;j++){
            const double z=.481+j*.028;
            h.line(m,Rubber,k*.514,z,k*.936,z,.008,.03,4);
        }
        h.line(m,Iron,k*.581,.915,k*.581,1.247,.005,.007);
        h.line(m,Iron,0.,1.247,k*.581,1.247,.005,.007);
        h.oval(m,Body,k*1.222,3.279,.189,.087,.26,.022);
        h.oval(m,Seal,k*1.222,3.279,.147,.061,.26,.029);
        h.oval(m,Alloy,k*1.222,3.279,.103,.035,.4,.038);
    }
}
}
void cab(Model& m,const Spec& s,bool rear){
    shell(m);
    for(int k:{-1,1})flank(m,k);
    observation(m);
    headboard(m,express::Hull(s),rear);
}
}
