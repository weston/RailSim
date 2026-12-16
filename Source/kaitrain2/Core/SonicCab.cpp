#include "Sonic.h"
#include "CarGlass.h"
#include "Express.h"
#include "NumberPlate.h"

namespace rail::sonic {
namespace {
using express::ease;
using express::Hull;
using express::unit;
constexpr double lip=.433, spring=3.344;
double seam(const Spec& s){return s.sonic()?step:s.nose();}
// Vertical section of the white coupling cover and the long, curved
// screen. Hermite slopes preserve the tangent across panel boundaries.
double profile(double z){
    struct Station {double z,d,m;};
    constexpr Station rows[]={{.411,.913,-7.3},{.482,.571,-3.26},{.657,.216,-1.284},
        {.863,.053,-.397},{1.016,.024,0.},{1.28,.098,.509},{1.695,.366,.791},
        {2.026,.686,1.142},{2.492,1.254,1.346},{2.982,2.003,1.785},
        {3.246,2.557,2.496},{3.504,3.307,3.519},{3.642,3.905,5.445},{3.704,4.566,30.}};
    for(size_t i=1;i<std::size(rows);++i){
        const auto a=rows[i-1],b=rows[i];
        if(z>b.z)continue;
        const double h=b.z-a.z,t=unit((z-a.z)/h);
        return std::lerp(a.d,b.d,ease(t))+h*t*(1.-t)*(a.m*(1.-t)-b.m*t);
    }
    return rows[std::size(rows)-1].d;
}
}

// Keep all fittings, seals and moving wipers on this same convex surface.
// Both the flat side and the crown are shared with the saloon section.
V point(const Spec& s,double y,double z,double off){
    const double u=unit(std::abs(y)/1.65);
    const double cap=spring+.36*std::sqrt(std::max(0.,1.-std::pow(u,6)));
    const double f=profile(std::min(z,cap));
    const double side=1.778+.27*ease((z-1.139)/.975)+1.374*ease((z-2.046)/1.439);
    const double rounded=express::round(u);
    const double corner=std::lerp(.333,.101,ease((z-1.331)/1.403));
    const double arc=std::lerp(rounded,u*u,corner);
    const double atCap=std::max(0.,profile(cap)-side);
    const double extra=(4.592-profile(cap))*.65*ease((z-spring)/.36);
    const double tail=side+atCap*ease((z-spring)/std::max(.001,cap-spring))+extra;
    return {-std::lerp(f,tail,arc)*seam(s)/step+off,y,z};
}

namespace {
void bow(Model& m,const Hull& h){
    // Sweep across the opening. The blue surround is cut into the
    // same skin as the windscreen, including the two upturned corners.
    constexpr double inner=.959,outer=1.226,edge=.047;
    auto section=[&](double u,int row){
        const double t=std::min(1.,std::abs(u)),r=t*t;
        double low=2.223+.024*r+.053*std::pow(t,17);
        double high=3.257-.173*r-.206*std::pow(t,8);
        const bool outside=std::abs(u)>1.;
        const double v=std::max(0.,std::abs(u)-1.);
        const double across=std::copysign(unit(v/edge),u);
        const double width=outside?std::copysign(1.,u):u;
        const double s=unit((v-edge)/(1.-edge));
        // The eyebrow and seal vary in width around the glass.
        const double blend=row<1?0.:row==1?.121:row==2?.15:row==3?.176:
                              row>16?1.:.176+.763*(row-3)/13.;
        const double y0=std::lerp(inner,outer,blend)+.042*std::sin(pi*blend);
        double y=width*y0+across*std::min(v,edge);
        if(v>edge)y=std::lerp(y,std::copysign(1.65,u),s);
        double z=row==0?low-.154:row==1?low-.033:row==2?low-.021:row<=16?
                 std::lerp(low,high,(row-3)/13.):row==17?high+.018:high+.044;
        if(row>13 && v>0.)z+=.044*std::abs(across)*(1.-s)*(18-row)/5.;
        return V{0,y,z};
    };
    std::vector<double> stations;
    for(int i=-22;i<=22;i++)stations.push_back(i/22.);
    for(int k:{-1,1})for(double u:{1.019,1.047,1.138,1.239,1.354,1.468,1.587,1.692,1.782,1.856,1.92,1.962,1.987,1.997,2.})
        stations.push_back(k*u);
    std::sort(stations.begin(),stations.end());
    auto skin=[&](Surface s,V a,V b,V c,V d){
        auto p=[&](V v){return h.point(v.y,v.z);};
        auto n=[&](V v){return h.normal(v.y,v.z);};
        m.smooth(s,p(a),p(b),p(c),p(d),n(a),n(b),n(c),n(d));
    };
    for(size_t j=1;j<stations.size();j++){
        double a=stations[j-1],b=stations[j];
        const double mid=std::abs(.5*(a+b));
        V la=section(a,0),lb=section(b,0);
        constexpr double levels[]={.433,.455,.489,.534,.583,.626,.68,.737,.795,.855,.932,
            1.02,1.116,1.213,1.322,1.447,1.55,1.666,1.788,1.899,1.962};
        V p{0,la.y,levels[0]},q{0,lb.y,levels[0]};
        for(size_t i=1;i<=std::size(levels);i++){
            const double z=i==std::size(levels)?2.069:levels[i];
            V r=i==std::size(levels)?la:V{0,la.y,z};
            V s=i==std::size(levels)?lb:V{0,lb.y,z};
            skin(Body,p,q,s,r);
            p=r;q=s;
        }
        for(int i=1;i<=18;i++){
            V r=section(a,i),s=section(b,i);
            Surface mat=mid>1.047?Body:mid>1.019 || i==1 || i==18?Paint:
                        mid>1. || i<=3 || i==17?Seal:Glazing;
            skin(mat,p,q,s,r);
            if(mat==Body || mat==Paint || mat==Seal){
                auto in=[&](V v){return h.point(v.y,v.z,-.021);};
                m.quad(Seal,in(q),in(p),in(r),in(s));
            }
            p=r;q=s;
        }
        auto toRoof=[&](double u,int t){
            V v=section(u,18);
            return V{0,v.y,std::lerp(v.z,h.roof(v.y),1.-std::pow(1.-t/10.,2))};
        };
        for(int i=1;i<=10;i++){
            V r=toRoof(a,i),s=toRoof(b,i);
            skin(Body,p,q,s,r);
            p=r;q=s;
        }
        auto normal=[&](V v){
            return V{0,.655*std::pow(v.y/1.65,5),(v.z-spring)/.36}.unit();
        };
        const V l=h.point(p.y,p.z),r=h.point(q.y,q.z);
        m.smooth(Body,l,r,{-seam(h.s),r.y,r.z},{-seam(h.s),l.y,l.z},normal(p),normal(q),normal(q),normal(p));
    }
}

void quarters(Model& m,const Hull& h){
    const double end=seam(h.s);
    for(int k:{-1,1}){
        const double y=k*1.65;
        auto at=[&](double x,double z,double detail=0.){return V{-x*end/step,y+k*detail,z};};
        auto edge=[&](double z){return h.point(y,z);};
        auto sheet=[&](Surface s,double a,double b,double lo,double hi,double out=0.){
            m.quad(s,at(a,lo,out),at(b,lo,out),at(b,hi,out),at(a,hi,out));
        };
        constexpr double edgeDoor=3.558,backDoor=4.229;
        // A thin skirt behind the steps leaves room for the first wheel.
        for(int j=0;j<24;j++){
            double a=std::lerp(lip,2.139,j/24.),b=std::lerp(lip,2.139,(j+1)/24.);
            double rear=a<.912?2.234:edgeDoor;
            m.quad(Body,edge(a),edge(b),at(rear,b),at(rear,a));
        }
        sheet(Stripe,2.278,edgeDoor,.933,1.139,.007);
        sheet(Paint,2.278,edgeDoor,1.062,1.119,.011);
        sheet(Stripe,backDoor,step,.933,1.139);
        sheet(Paint,backDoor,step,1.062,1.119,.012);
        // A long triangular side light ends at the metal cab door.
        auto pane=[&](double t,double u){
            const double x=2.137+1.421*t;
            return at(x,std::lerp(2.173,2.201+.69*std::pow(t,.825),u));
        };
        for(int i=0;i<12;i++){
            const double a=i/12.,b=(i+1)/12.;
            auto c=pane(a,1.),d=pane(b,1.);
            m.quad(Glazing,pane(a,0.),pane(b,0.),d,c);
            m.beam(Seal,c,d,.029,.028);
        }
        for(int i=0;i<16;i++){
            const double z=std::lerp(2.139,spring,i/16.),w=std::lerp(2.139,spring,(i+1)/16.);
            // Fill from the outside of the nose to the top of the triangle.
            auto frame=[&](double u){
                const double t=std::pow(unit((u-2.201)/.69),1./.825);
                return at(2.137+1.421*t,u);
            };
            m.quad(Body,edge(z),edge(w),frame(w),frame(z));
        }
        sheet(Seal,2.123,edgeDoor,2.139,2.176);
        sheet(Seal,3.29,edgeDoor,2.176,2.827,.006);
        sheet(Stripe,backDoor,step,2.156,2.937,.006);
        sheet(Body,backDoor,step,1.139,spring);
        sheet(Body,edgeDoor,backDoor,2.94,spring);
        sheet(Seal,edgeDoor,backDoor,1.102,2.221);
        sheet(Body,edgeDoor+.023,backDoor-.023,1.124,2.19,.012);
        sheet(Stripe,edgeDoor,backDoor,2.169,2.214);
        sheet(Stripe,edgeDoor,backDoor,2.922,2.94);
        for(double x:{edgeDoor,backDoor-.026})sheet(Stripe,x,x+.026,2.214,2.922);
        glass::window(m,-3.893*end/step,y+k*.026,.491*end/step,2.568,.626,.625*end/step,Seal,.356,.226);
        m.box(Iron,at(3.777,1.921,.021),{.108,.023,.123});
        m.tube(Silver,at(3.753,1.953,.047),at(3.902,1.933,.047),.016);
        for(double x:{3.525,4.259}){
            m.tube(Silver,at(x,1.219,.044),at(x,2.391,.044),.012);
            for(double z:{1.219,2.391})m.tube(Silver,at(x,z),at(x,z,.05),.015);
        }
        m.box(Alloy,at(3.881,1.098,.008),{.834,.126,.029});
        m.box(CabSlate,at(3.891,1.692,-.105),{1.014,.168,.93});
        upholster(m,Body,at(2.136,1.09,-.034),{.424,.126,.117},{.121,.071,.093});
        upholster(m,Body,at(2.665,.622,-.283),{.218,.168,.215},{.167,.11,.161});
        for(double z:{.61,.647})m.box(Seal,at(2.647,z,-.113),{.223,.008,.016});
        m.box(Body,at(2.234,.587,-.231),{.053,.388,.341});
        m.box(Alloy,at(1.909,.87,-.023),{.46,.034,.017});
    }
    m.box(CabSlate,{-end*.765,0,1.172},{end*.469,2.942,.21});
    m.box(CabSlate,{-end*.681,0,1.954},{end*.29,2.38,.108});
    m.box(CabSlate,{-end*.789,0,1.701},{.037,2.089,.476});
    m.box(Rubber,{-end*.815,-.16,1.544},{.585,.506,.087});
    m.box(Alloy,{-end*.848,-.831,1.804},{.081,.415,.312});
    for(int j=0;j<6;j++)m.box(CabSlate,{-end*.858,-.831,1.704+j*.036},{.015,.367,.014});
    m.box(CabSlate,{-end*.849,0,3.455},{end*.205,1.684,.082});
    m.box(Console,{-end*.791,0,3.406},{end*.078,1.536,.044});
    for(int k:{-1,1})m.box(DeckLamp,{-end*.858,k*.717,3.402},{.457,.103,.034});
}

void fittings(Model& m,const Hull& h,bool rear){
    // Recessed high beam. Only the two main beams operate in daylight.
    h.oval(m,Seal,0,3.407,.23,.123,.301,.034);
    h.oval(m,Iron,0,3.407,.19,.103,.332,.04);
    h.oval(m,Alloy,0,3.407,.12,.069,.47,.047);
    for(int k:{-1,1}){
        double y=k*.909;
        h.oval(m,Seal,y,1.849,.553,.341,.32,.026,-.034*k,.093*k);
        h.oval(m,Stripe,y,1.849,.491,.29,.4,.037,-.034*k,.085*k);
        h.projector(m,k*.961,1.866,.097,rear?Zinc:Light,.059);
        h.oval(m,rear?RedLight:Iron,k*.89,1.737,.261,.046,.428,.064,-.014*k,.012*k);
        // Recessed pilot vents and the split line around the coupler cover.
        h.oval(m,Iron,k*.938,.769,.223,.242,.82,.025);
        h.oval(m,Seal,k*.938,.769,.192,.211,.86,.038);
        for(int j=-2;j<=2;j++)h.line(m,Rubber,k*.868,.766+.023*j,k*1.002,.766+.023*j,.006,.043,4);
        for(int j=0;j<15;j++){
            auto p=[&](int i){
                const double a=i*pi/30.;
                return h.point(k*1.054*std::sin(a),1.088+.519*std::pow(std::cos(a),.586),.009);
            };
            m.tube(Seal,p(j),p(j+1),.0074,6);
        }
        h.line(m,Zinc,k*1.054,1.088,k*.589,.468,.007,.015,9);
        h.line(m,Silver,k*1.101,1.603,k*1.432,2.148,.009,.027,12);
        h.line(m,Rubber,.044*k,1.016,.044*k,1.091,.013,.02,4);
        h.line(m,Seal,.245*k,1.597,.262*k,1.627,.008,.023,2);
        const double x=seam(h.s)/step;
        // A double tubular guard wraps around the towing recess.
        for(double z:{.284,.391}){
            m.tube(Body,{-.589*x,k*.762,z},{-.946*x,k*.821,z},.026);
            m.tube(Body,{-.611*x,0,z},{-.589*x,k*.762,z},.026,14);
            m.tube(Body,{-.946*x,k*.821,z},{-1.497*x,k*.897,z+.043},.033);
            m.tube(Body,{-.738*x,k*.423,z},{-1.31*x,k*.423,z+.053},.028);
        }
        for(double y:{.336,.71})
            m.tube(Body,{-.611*x,k*y,.283},{-.597*x,k*y,.391},.024);
        m.tube(Body,{-.946*x,k*.821,.283},{-.946*x,k*.821,.391},.029);
        m.box(Iron,{-1.616*x,k*.709,.476},{.349,.52,.38});
        h.line(m,Silver,k*1.118,1.14,k*1.596,1.847,.009,.021,14);
        for(auto [y,z]:{std::pair{.994,1.292},std::pair{.966,1.342},std::pair{.407,1.574}})
            h.oval(m,Iron,y*k,z,.022,.022,.722,.019);
    }
    m.box(Zinc,{-1.411,0,.362},{.917,1.473,.05});
    m.box(Iron,{-1.578,0,.482},{.732,2.164,.116});
    h.line(m,Zinc,0,.457,0,1.608,.007,.009,24);
    numberPlate(m,h.point(.21,1.15,.043),{1,0,.32},{0,1,0},"885",.084,Stripe,Body,false);
    h.oval(m,Zinc,0,1.907,.165,.123,.986,.025);
    h.oval(m,Body,0,1.907,.128,.093,.986,.033);
    for(int k:{-1,1})h.line(m,Alloy,.088*k,1.82,0,1.721,.012,.022,6);
    h.line(m,Seal,-.585,2.04,.585,2.04,.023,.024,24);
    V center=h.point(.787,2.161,.069);
    numberPlate(m,center,h.normal(.787,2.161),{-.735,1.,0.},"SM11",.065,Linen,Paint,false);
}
}
void cab(Model& body,const Spec& s,bool rear){
    Model m;
    Hull h(s);
    bow(m,h);
    quarters(m,h);
    fittings(m,h,rear);
    // Roll the lower cheeks under the prow and taper the shoulders
    // above the triangular side lights. Apply the inverse transpose
    // of each deformation to keep the highlights continuous.
    for(auto& [_,surface]:m.meshes)for(auto& v:surface.vertices){
        if(v.z>2.94 && std::abs(v.y)>1.271){
            const double side=v.y<0?-1.:1.;
            const double a=unit((v.x+seam(s))*step/(1.893*seam(s)));
            const double b=unit((std::abs(v.y)-1.271)/.422);
            const double c=unit((v.z-2.94)/.657);
            const double weight=ease(a)*ease(b)*ease(c);
            const V roll{0.,side*.119,.187};
            const V g{6.*a*(1.-a)*ease(b)*ease(c)/1.571,
                      6.*b*(1.-b)*ease(a)*ease(c)*side/.422,
                      6.*c*(1.-c)*ease(a)*ease(b)/.657};
            const V n=(V{v.nx,v.ny,v.nz}+g*((v.ny*roll.y+v.nz*roll.z)/(1.-g.y*roll.y-g.z*roll.z))).unit();
            v.y-=weight*roll.y;
            v.z-=weight*roll.z;
            v.nx=n.x;v.ny=n.y;v.nz=n.z;
        }
        if(v.z>=1.161)continue;
        const double t=(1.161-v.z)/.728;
        const double scale=1.-.242*t*t,change=2.*.242*t/.728;
        const V n=V{v.nx,v.ny/scale,v.nz-v.ny*v.y*change/scale}.unit();
        v.y*=scale;
        v.nx=n.x;v.ny=n.y;v.nz=n.z;
    }
    body.mount(m,{{},{1,0,0},{0,1,0}});
}
}
