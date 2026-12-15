#include "Odakyu.h"
#include "Express.h"

namespace rail::odakyu {
namespace {
constexpr double edgeZ=3.697;
constexpr double skirt=.636,chin=1.217,sill=1.864,brow=3.086,deck=3.498;
using express::ease;
double roofZ(double y){
    return edgeZ+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
}
}
// Project the lights, windscreen wiper and sheet metal onto the same
// compound curve. The folds beneath the observation pane stay sharp.
V point(double y,double z,double raise){
    const double v=std::abs(y),t=v/1.65,r=t*t;
    const double corner=express::arc(y,1.128);
    double length;
    if(z<chin){
        length=.051+.681*(chin-z)+.062*r+.633*corner;
    }else if(z<sill){
        length=.051+.583*(z-chin)+.062*r+.633*corner+
            (.118*r+.158*corner)*(z-chin)/(sill-chin);
    }else if(z<brow){
        const double a=(z-sill)/(brow-sill);
        length=.428+.611*a+.586*a*a+.18*r+.791*corner+a*(.051*r+.203*corner);
    }else{
        const double a=z-brow;
        length=1.625+1.247*a+1.144*a*a+.231*r+.994*corner
              +.163*ease((z-deck)/.45)*r
              +.161*express::round(ease((z-roofZ(y)+.108)/.108));
    }
    return {-length+raise,y,z};
}
namespace {
V paneNormal(double y,double z){
    if(std::abs(y)>1.649)return {0,y>0?1.:-1.,0};
    const V rise=point(y,z+.0001)-point(y,z-.0001);
    return (point(y+.0001,z)-point(y-.0001,z)).cross(rise).unit();
}
void face(Model& m,const Spec& s,bool rear){
    // The upper glass has a domed outline. Two metallic pillars
    // surround a single, unbroken piece of glass on the lower floor.
    const auto limit=[](double v){
        return 4.034-.313*express::round(v/1.531);
    };
    std::vector<double> positions;
    for(int i=0;i<=28;i++)positions.push_back(1.65*std::sin(i*pi/56.));
    for(double a:{1.476,1.496,1.512,1.531,1.553,1.579,1.601,1.625,1.64,1.646})positions.push_back(a);
    std::sort(positions.begin(),positions.end());
    for(int k:{-1,1})for(size_t j=1;j<positions.size();j++){
        const auto left=positions[j-1],right=positions[j];
        double a=k>0?left:-right,b=k>0?right:-left;
        auto panel=[&](Surface mat,double lo,double hi,double start,double end,int steps){
            for(int i=0;i<steps;i++){
                const double t=double(i)/steps,u=double(i+1)/steps;
                const double z=std::lerp(lo,hi,t),h=std::lerp(lo,hi,u);
                const double p=std::lerp(start,end,t),q=std::lerp(start,end,u);
                m.smooth(mat,point(a,z),point(b,p),point(b,q),point(a,h),
                         paneNormal(a,z+.0001),paneNormal(b,p+.0001),
                         paneNormal(b,q-.0001),paneNormal(a,h-.0001));
            }
        };
        auto band=[&](Surface mat,double lo,double hi,int steps){
            panel(mat,lo,hi,lo,hi,steps);
        };
        band(Alloy,.193,skirt-.011,1);
        band(Seal,skirt-.011,skirt,1);
        band(Paint,skirt,chin,1);
        band(Paint,chin,sill,1);
        const bool glass=right<=1.512;
        const auto pillar=right<=1.531?Seal:Zinc;
        band(glass?Seal:pillar,sill,sill+.039,1);
        band(glass?Glazing:pillar,sill+.039,brow-.047,18);
        band(glass?Seal:pillar,brow-.047,brow,1);
        band(Paint,brow,deck,6);
        if(right<=1.531){
            band(Seal,deck,deck+.026,1);
            panel(right>1.496?Seal:Glazing,deck+.026,limit(std::abs(a))-.028,
                  deck+.026,limit(std::abs(b))-.028,8);
            panel(Seal,limit(std::abs(a))-.028,limit(std::abs(a)),
                  limit(std::abs(b))-.028,limit(std::abs(b)),1);
            panel(Paint,limit(std::abs(a)),roofZ(a),limit(std::abs(b)),roofZ(b),6);
        }else panel(Paint,deck,roofZ(a),deck,roofZ(b),9);
        const V p=point(a,roofZ(a)),q=point(b,roofZ(b));
        auto normal=[&](double y){
            return V{0,.66*std::pow(y/1.65,5),(roofZ(y)-edgeZ)/.36}.unit();
        };
        if(left>=1.531){
            // The two side windows curve into the roof of the driving cab.
            auto top=[&](Surface mat,double start,double end){
                const V u=start?V{-start,a,p.z}:p;
                const V v=start?V{-start,b,q.z}:q;
                m.smooth(mat,u,v,{-end,b,q.z},{-end,a,p.z},normal(a),normal(b),normal(b),normal(a));
            };
            const auto trim=right<=1.553?Paint:right<=1.579?Seal:Glazing;
            top(trim,0.,4.838);
            top(Paint,4.838,4.873);
            top(trim,4.873,5.419);
            top(Paint,5.419,join);
        }else m.smooth(Paint,p,q,{-join,b,q.z},{-join,a,p.z},normal(a),normal(b),normal(b),normal(a));
        m.quad(Iron,point(b,.193),point(a,.193),{-2.916,a,.193},{-2.916,b,.193});
    }
    const express::Hull h(s);
    // Recessed coupling access, with clipped upper corners.
    h.line(m,Body,-.43,1.123,.43,1.123,.005,.008,16);
    for(int k:{-1,1}){
        h.line(m,Body,.43*k,1.123,.537*k,1.037,.005,.008,4);
        h.line(m,Body,.537*k,1.037,.567*k,.642,.005,.008,5);
        h.line(m,Iron,.517*k,.604,.517*k,.217,.003,.006,4);
        // An inset rectangular projector above the panorama, with a
        // circular marker light set very low in the apron.
        const double y=1.186*k;
        h.oval(m,Body,y,3.296,.338,.222,.271,.021);
        h.oval(m,Seal,y,3.296,.286,.194,.271,.028);
        h.projector(m,y,3.295,.074,rear?Seal:Light,.065);
        h.projector(m,.912*k,.849,.048,rear?RedLight:Carmine,.026,Seal);
        h.line(m,Iron,0.,skirt,k*1.612,skirt,.009,.012,21);
        h.line(m,Body,k*1.464,.689,k*1.464,1.189,.007,.012,7);
    }
}
struct Return {
    Model& m;
    int k;
    void sheet(Surface mat,double a,double b,double z,double h,double inset=0.)const{
        if(b<=a)return;
        double y=k*(1.65-inset);
        m.quad(mat,{-a,y,z},{-b,y,z},{-b,y,h},{-a,y,h});
    }
    // Side of the panorama. Keep the raked pillar tangent to the
    // rounded corner on the front shell, all the way down to the sill.
    void panel(Surface mat,double z0,double z1,double lo,double hi,int n=1)const{
        auto p=[&](int j,double d){
            double z=std::lerp(z0,z1,double(j)/n);
            return d<0?point(1.65*k,z)+V{d+1.,0,0}:V{-d,1.65*k,z};
        };
        for(int j=0;j<n;j++)m.quad(mat,p(j,lo),p(j,hi),p(j+1,hi),p(j+1,lo));
    }
    void walls()const{
        double y=k*1.65;
        // Keep clear of the front bogie as the upper skirt narrows.
        m.quad(Alloy,point(y,.193),{-2.687,y,.193},{-3.243,y,skirt},point(y,skirt));
        m.quad(Paint,point(y,skirt),{-3.243,y,skirt},{-3.611,y,.865},point(y,.865));
        panel(Paint,.865,chin,-1,join);
        panel(Paint,chin,sill,-1,join);
        panel(Seal,sill,1.909,-1,join);
        constexpr double seam=3.854;
        panel(Zinc,1.909,3.011,-1,-1.145,16);
        panel(Seal,1.909,3.011,-1.145,-1.177,16);
        panel(Glazing,1.909,3.011,-1.177,seam-.033,16);
        sheet(Seal,seam-.033,seam+.033,1.909,3.011);
        sheet(Glazing,seam+.033,join-.056,1.909,3.011);
        sheet(Seal,join-.056,join,1.909,3.011);
        panel(Seal,3.011,brow,-1,join,2);
        panel(Paint,brow,3.47,-1,join,8);
        // Two sliding side panels on the raised operating deck.
        panel(Seal,3.47,3.499,-1,4.286,2);
        panel(Glazing,3.499,edgeZ,-1,4.286,12);
        for(double x:{4.562,5.143}){
            sheet(Glazing,x-.276,x+.276,3.47,edgeZ);
            if(x>5.)m.box(Paint,{.287-x,y,3.584},{.035,.022,.242});
            m.box(Seal,{-x,y,3.483},{.568,.027,.026});
        }
        sheet(Paint,5.419,join,3.47,edgeZ);
        // Door-independent emergency hatches above the bogie.
        m.box(Stripe,{-4.884,y+k*.006,1.738},{2.154,.021,.042});
        for(double x:{-3.893,-5.032}){
            m.box(Body,{x,y+.002*k,1.014},{.671,.015,.189});
            m.box(Paint,{x,y+.008*k,1.015},{.648,.019,.171});
            for(int j:{-1,1})m.box(Iron,{x+.278*j,y+.021*k,1.02},{.046,.011,.042});
        }
        for(double at:{1.914,3.008}){
            m.box(Seal,{-4.562,k*1.616,at},{2.742,.073,.055});
            m.box(Linen,{-4.548,k*1.568,at-.009},{2.755,.053,.059});
        }
        m.box(CamphorWood,{-3.954,k*1.561,1.563},{3.997,.067,.642});
        m.box(Linen,{-4.049,k*1.477,1.887},{3.824,.212,.039});
    }
};

// A low ash cabinet curves across the observation car. The horizontal
// rim frames the view without covering the bottom of the front pane.
void panorama(Model& m){
    for(int i=-22;i<22;i++){
        auto end=[&](int j,bool outside,double z){
            double t=j/22.;
            double y=1.513*t;
            const double x=point(y,sill).x-.063;
            return V{outside?x:std::min(-1.118-.174*t*t,x-.206),y,z};
        };
        auto shelf=[&](Surface surface,double z){
            m.quad(surface,end(i,false,z),end(i,true,z),end(i+1,true,z),end(i+1,false,z));
        };
        shelf(Console,1.833);
        shelf(Carpet,through);
        m.beam(Iron,end(i,true,1.846),end(i+1,true,1.846),.054,.093);
        m.beam(Linen,end(i,false,1.819),end(i+1,false,1.819),.054,.068);
        const V a=end(i,false,1.814),b=end(i+1,false,1.814),drop{0,0,.57};
        m.quad(CamphorWood,b,a,a-drop,b-drop);
        m.beam(CherryWood,a-drop*.75,b-drop*.75,.024,.025);
    }
    for(int k:{-1,1}){
        // The driver's shallow floor arches over the panorama. Use a
        // thin underside here so the lights don't float above the glass.
        constexpr double z=2.973;
        auto p=[&](int i){
            return point(k*1.615*i/22.,brow-.071,-.044);
        };
        for(int i=0;i<22;i++){
            V a=p(i),b=p(i+1);
            m.quad(Linen,a,b,{-3.24,b.y,z},{-3.24,a.y,z});
            m.beam(Console,a,b,.08,.079);
            m.beam(Iron,a-V{0,0,.039},b-V{0,0,.039},.047,.026);
        }
        for(int i=0;i<14;i++){
            double y=k*1.595;
            auto rim=[&](int j){return point(y,1.814+1.221*j/14.,-.107);};
            m.beam(Linen,rim(i),rim(i+1),.131,.091);
        }
        m.box(Alloy,{-4.526,k*1.293,2.942},{2.881,.106,.053});
        m.box(Light,{-4.556,k*1.296,2.913},{2.816,.069,.012});
        for(int j=0;j<3;j++)m.box(Console,{-3.243-j*1.103,k*1.296,2.907},{.027,.084,.017});
        m.box(Seal,{-.931,k*.613,1.842},{.326,.675,.019});
        for(int j=-3;j<=3;j++)
            m.box(Iron,{-.93+.034*j,k*.613,1.854},{.023,.633,.013});
        // Taper the sills out at the diagonal pillars.
        m.quad(Linen,{-1.9,k*1.559,1.905},{-2.174,k*1.381,1.893},
                     {-1.387,k*1.379,1.81},{-1.014,k*1.558,1.866});
        m.box(CherryWood,{-3.852,k*1.516,1.556},{3.976,.053,.062});
    }
    m.box(Seal,{-1.193,0,1.773},{.206,.362,.039});
    upholster(m,Linen,{-1.171,0,1.826},{.152,.211,.03},{.12,.074,.014});
    m.box(Seal,{-1.142,0,1.654},{.027,.244,.014});
    m.box(Carpet,{-(join+1.05)*.5,0,through-.038},{join-1.05,3.118,.076});
    m.box(Linen,{-(5.431+3.231)*.5,0,2.988},{5.431-3.231,3.12,.048});
    // Low coaming below the curved driver windscreen.
    for(int i=-20;i<20;i++){
        auto p=[](int j,bool near){
            double y=1.556*j/20.;
            return near?V{-3.756,y,3.425}:point(y,deck,-.045);
        };
        V a=p(i,true),b=p(i,false),c=p(i+1,false),d=p(i+1,true);
        m.quad(Console,a,b,c,d);
        m.beam(Seal,b,c,.043,.049);
        m.quad(Iron,b,c,c-V{0,0,.358},b-V{0,0,.358});
    }
    // Hollow side returns run up to the operating deck.
    for(int k:{-1,1}){
        m.box(Console,{-4.832,k*1.433,3.191},{2.234,.361,.361});
        m.box(Seal,{-4.856,k*1.431,3.371},{2.187,.354,.021});
        for(int j=-7;j<8;j++)m.box(Iron,{-4.829+.067*j,k*1.431,3.387},{.032,.263,.021});
    }
}
}

void cab(Model& m,const Spec& s,bool rear){
    face(m,s,rear);
    for(int k:{-1,1})Return{m,k}.walls();
    m.box(Iron,{-4.57,0,.884},{2.782,3.221,.178});
    m.box(Seal,{-2.028,0,.637},{1.744,3.251,.031});
    panorama(m);
}
}
