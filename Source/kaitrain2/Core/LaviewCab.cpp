#include "Laview.h"
#include "Express.h"

namespace rail::laview {
namespace {
constexpr double axis=2.252,center=2.626,half=1.289,high=.754;
constexpr int bow=48,sides=18,N=(bow+sides)*2;
constexpr double bottom=1.27;
}

// The glazing is a section of a 1.5 m sphere. Account for the final
// width correction here so the two physical radii match on the railway.
V point(double y,double z,double raise){
    const double d=z-axis;
    return {-1.5+std::sqrt(std::max(.001,2.25-d*d-y*y*scale*scale))+raise,y,z};
}
V section(int j,bool upper){
    const double q=std::cos(j*pi/bow);
    const double r=std::sqrt(std::max(0.,1.-std::pow(q,6)));
    return {-seam,1.65*q,upper?spring+(top-spring)*r:bottom-.337*r};
}

namespace {
V seamPoint(int j){
    j=(j+N)%N;
    if(j<=bow)return section(j,true);
    if(j<bow+sides)return {-seam,-1.65,std::lerp(spring,bottom,(j-bow)/double(sides))};
    if(j<=N-sides)return section(N-sides-j,false);
    return {-seam,1.65,std::lerp(bottom,spring,(j-N+sides)/double(sides))};
}
V edge(V b){
    const double t=std::pow(std::pow(std::abs(b.y/half),2.6)+std::pow(std::abs((b.z-center)/high),2.6),-1./2.6);
    return point(b.y*t,center+(b.z-center)*t,0.);
}
V glassNormal(V p){
    return V{p.x+1.5,p.y*scale*scale,p.z-axis}.unit();
}
// Each rib starts tangent to the windscreen and ends parallel to the
// length of the car. That keeps the shoulder reflection continuous on
// the compound curve between the round glass and the extruded body.
struct Rib {
    V rim,mid,shoulder,end;
    Rib(int j){
        end=seamPoint(j);
        rim=edge(end);
        const V d=end-rim;
        const double x=-(scale*scale*rim.y*d.y+(rim.z-axis)*d.z)/(rim.x+1.5);
        mid=rim+V{x,d.y,d.z}.unit()*std::min(.543,.711*(rim.x-end.x));
        shoulder=end+V{.244,0.,0.};
    }
    V at(double t)const{
        const double u=1.-t;
        return rim*(u*u*u)+mid*(3.*u*u*t)+shoulder*(3.*u*t*t)+end*(t*t*t);
    }
    V slope(double t)const{
        return (mid-rim)*((1.-t)*(1.-t))+(shoulder-mid)*(2.*t*(1.-t))+(end-shoulder)*(t*t);
    }
    V screen(double t)const{return point(rim.y*t,center+(rim.z-center)*t,.0);}
};
void face(Model& m){
    constexpr int bands=14,reach=13;
    for(int j=0;j<N;j++){
        const Rib a(j),b(j+1),left(j-1),right(j+2);
        m.triangle(Glazing,a.screen(0),a.screen(1./bands),b.screen(1./bands));
        for(int i=1;i<bands;i++){
            const double r=i==bands-1?.973:i/double(bands);
            const double t=i==bands-2?.973:(i+1.)/bands;
            V x=a.screen(r),y=a.screen(t),z=b.screen(t),w=b.screen(r);
            m.smooth(i==bands-1?Seal:Glazing,x,y,z,w,glassNormal(x),glassNormal(y),glassNormal(z),glassNormal(w));
        }
        auto n=[&](const Rib& r,const Rib& before,const Rib& after,double t){
            if(t==0.)return glassNormal(r.rim);
            return r.slope(t).cross(after.at(t)-before.at(t)).unit();
        };
        for(int i=0;i<reach;i++){
            const double u=i/double(reach),v=(i+1.)/reach;
            m.smooth(Paint,a.at(u),a.at(v),b.at(v),b.at(u),
                n(a,left,b,u),n(a,left,b,v),n(b,a,right,v),n(b,a,right,u));
        }
        m.tube(Rubber,a.rim,b.rim,.009,5);
    }
    // Flush access panels. These two joints continue the centre post
    // over the crown and down to the lip above the exposed coupling.
    for(int j:{bow/2,N-sides-bow/2}){
        const Rib r(j);
        V last=r.rim;
        for(int i=1;i<=reach;i++){
            V p=r.at(i/double(reach));
            m.tube(Zinc,last,p,.005,5);
            last=p;
        }
    }
}
void apron(Model& m,int k,bool rear){
    // Wrap the low skirt around a flat-topped cutout for the coupler.
    // First four segments continue past the skirt to the centreline.
    auto at=[&](int i,int j){
        double t=j/20.;
        double w=j<=4?j*.104:std::lerp(.416,1.604,std::sin((j-4)*pi/32.));
        double x=-.246-.151*w*w-1.068*std::pow(w/1.604,6);
        if(i==0)return V{x-.18,k*.963*w,.139+.154*std::pow(t,5)};
        if(i==1)return V{x-.151,k*.978*w,.174+.124*std::pow(t,5)};
        if(i==2)return V{x-.075,k*.996*w,.47+.018*std::pow(t,4)};
        if(i==3)return V{x-.017,k*w,.777};
        return V{x,k*w,.828};
    };
    auto norm=[&](int i,int j){
        return ((at(i,std::min(20,j+1))-at(i,std::max(0,j-1))).cross(
            at(std::min(4,i+1),j)-at(std::max(0,i-1),j))*k).unit();
    };
    for(int j=0;j<20;j++){
        const int last=j<4?2:4;
        for(int i=0;i<last;i++){
            V a=at(i,j),b=at(i,j+1),c=at(i+1,j+1),d=at(i+1,j);
            V u=norm(i,j),v=norm(i,j+1),w=norm(i+1,j+1),x=norm(i+1,j);
            if(k<0){std::swap(a,b);std::swap(c,d);std::swap(u,v);std::swap(w,x);}
            m.smooth(i==0?Zinc:Paint,a,b,c,d,u,v,w,x);
        }
        auto a=at(last,j),b=at(last,j+1);
        m.quad(Iron,a,b,{-1.751,b.y,b.z},{-1.751,a.y,a.z});
        a=at(0,j);b=at(0,j+1);
        m.quad(Iron,a,b,{-1.755,b.y,.321},{-1.755,a.y,.321});
    }
    for(int i=0;i<4;i++){
        auto a=at(i,14),b=at(i+1,14);
        m.tube(Iron,a,b,.006,6);
        if(i==1 || i==3)
            m.tube(Zinc,a-V{.006,k*.034,0},a+V{.006,k*.034,0},.021,8);
    }
    auto pos=at(4,9);
    pos.z+=.038;
    m.box(Rubber,pos-V{.109,0,0},{.209,.251,.088});
    m.box(rear?RedLight:Carmine,pos,{.011,.187,.026});
    m.beam(Iron,pos-V{.568,0,0},pos-V{.099,0,0},.131,.099);
    if(rear)m.lamps.push_back({pos+V{.076,0,0},.057,{1,0,0}});
}
}
void cab(Model& m,const Spec& s,bool rear){
    face(m);
    const express::Hull h(s);
    h.line(m,Seal,0,center-high,0,center+high,.039,.002,32);
    h.line(m,Zinc,0,center-high,0,center+high,.011,.036,32);
    h.line(m,Silver,-.539,1.677,.539,1.677,.019,.028,22);
    for(int k:{-1,1}){
        const double post=k*1.018;
        const double span=high*std::pow(1.-std::pow(1.018/half,2.6),1./2.6);
        h.line(m,Seal,post,center-span,post,center+span,.043,.002,26);
        h.line(m,Rubber,post,center-span,post,center+span,.013,.037,26);
        h.oval(m,Seal,k*.493,3.142,.324,.309,.988,.015);
        h.projector(m,k*.493,3.142,.091,rear?Alloy:Light,.038,Silver);
        apron(m,k,rear);
    }
    m.box(Console,{-1.342,0,1.078},{.661,1.977,.114});
    m.box(Rubber,{-1.294,0,.857},{.536,2.327,.121});
    for(int k:{-1,1}){
        m.box(Zinc,{-1.641,k*1.239,.752},{.331,.278,.337});
        m.box(Iron,{-1.192,k*.636,.777},{1.017,.216,.239});
        m.beam(Alloy,{-1.31,k*.733,.461},{-.412,k*.741,.761},.063,.085);
        m.tube(Silver,{-.212,k*.314,.832},{-.441,k*.454,.978},.023,10);
    }
    // Shibata-type automatic coupler and flexible hoses.
    m.box(Iron,{-.606,0,.753},{.939,.369,.207});
    m.box(Zinc,{-.129,0,.741},{.177,.457,.245});
    m.box(Iron,{-.041,-.112,.739},{.062,.178,.183});
    m.tube(BoilerBlack,{-.04,.108,.742},{.058,.108,.742},.074,10);
    for(int k:{-1,1}){
        m.tube(Rubber,{-.577,k*.338,.813},{-.349,k*.334,.591},.026,8);
        m.tube(Alloy,{-.349,k*.334,.591},{-.213,k*.278,.595},.035,8);
    }
}
}
