#include "Skyliner.h"
#include "Express.h"
#include "NumberPlate.h"

namespace rail::ae {
namespace {
constexpr double lip=.798;
double topAt(double y){
    return spring+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
}
double crown(double y){
    const double q=std::abs(y)/1.65;
    return 3.473-.31*std::pow(q,5);
}
}
// The blue shell ends in a low folded point. At the sides the rounded
// corners recede near rail level, but the upper edge tucks straight in
// to clear the triangular cab windows.
V point(double y,double z,double off){
    double a=std::abs(y),q=a/1.65,t=std::max(0.,z-lip);
    double r=.061+.215*a+.056*y*y;
    r+=t*(.676+.11*t+.016*t*t)+.069*std::pow(express::unit((z-3.007)/.466),3);
    r+=.435*express::arc(y,1.211)*express::ease((2.867-z)/1.74);
    r-=.266*q*q*express::ease((z-2.27)/1.014);
    return {-r+off,y,z};
}
namespace {
V normal(V p){
    const V a=point(p.y+.0001,p.z,0)-point(p.y-.0001,p.z,0);
    const V b=point(p.y,p.z+.0001,0)-point(p.y,p.z-.0001,0);
    return a.cross(b).unit();
}
// Intersect the raked window sill and the arch with the same surface
// used by the wipers, bezel, lamp lenses and centre post.
double line(int i,double y){
    const double q=std::abs(y)/1.65;
    const double low=2.182+.144*q+.236*q*q;
    const double high=crown(y)-.063-.021*std::abs(y);
    if(i<=9)return std::lerp(lip,low,i/9.);
    if(i==10)return low+.038;
    if(i<=16)return std::lerp(low+.038,high,(i-10)/6.);
    if(i==17)return high+.033;
    return crown(y);
}
double edge(int i){
    double a=std::min(i/9.,1.);
    return .816+.657*a+.071*std::sin(pi*a)-.088*express::ease((i-15.)/3.);
}
void mask(Model& m){
    for(int k:{-1,1}){
        auto strip=[&](int i,int j){
            const double u=edge(i);
            if(j<=3)return std::min(.041*j,u*.142);
            if(j<=17)return std::lerp(.123,i>=9?1.286:u-.121,(j-3.)/14.);
            if(j==18)return i>=9?1.316:u-.089;
            if(j==19)return u-.047;
            if(j==20)return u;
            return std::lerp(u,1.65,std::sin((j-20)*pi/24.));
        };
        auto at=[&](int i,int j){
            const double y=k*strip(i,j);
            return point(y,line(i,y),0.);
        };
        for(int j=0;j<32;j++){
            for(int i=0;i<18;i++){
                auto a=at(i,j),b=at(i,j+1),c=at(i+1,j+1),d=at(i+1,j);
                Surface finish=j<20?Paint:Body;
                if(j==19)finish=Stripe;
                if(i>=9 && i<17 && j>0 && j<18){
                    finish=(i==9 || i==16 || j==17)?Seal:Glazing;
                }
                auto skin=[&](Surface mat,V p,V q,V r,V s){
                    if(k<0){std::swap(p,q);std::swap(r,s);}
                    m.smooth(mat,p,q,r,s,normal(p),normal(q),normal(r),normal(s));
                };
                // The lower rim of the indigo side band runs all
                // the way to the tip, over the projecting cheeks.
                if(j<20){skin(finish,a,b,c,d);continue;}
                // Three longitudinal cuts per row. Cross a boundary
                // at a shared vertex, never halfway through an edge.
                const double left=(j-20.)/3.-i,right=(j-19.)/3.-i;
                if(left>=1.)skin(Body,a,b,c,d);
                else if(right<=0.)skin(Stripe,a,b,c,d);
                else{
                    auto u=a+(d-a)*express::unit(left),v=b+(c-b)*express::unit(right);
                    skin(Body,a,b,v,u);
                    skin(Stripe,u,v,c,d);
                }
            }
            // Hand over to the regular roof with a rounded crest.
            auto arc=[&](int t,int j){
                double u=t/14.,y=k*strip(18,j);
                V a=at(18,j);
                double x=std::lerp(a.x,-seam,u);
                return V{x,y,std::lerp(a.z,topAt(y),1.-(1.-u)*(1.-u))};
            };
            for(int i=0;i<14;i++){
                auto a=arc(i,j),b=arc(i,j+1),c=arc(i+1,j+1),d=arc(i+1,j);
                auto up=[&](int t,int l){
                    const V dx=arc(t+1,l)-arc(t-1,l);
                    const V dy=arc(t,l<32?l+1:32)-arc(t,l>0?l-1:0);
                    return (dy.cross(dx)*k).unit();
                };
                auto na=up(i,j),nb=up(i,j+1),nc=up(i+1,j+1),nd=up(i+1,j);
                if(k<0){std::swap(a,b);std::swap(c,d);std::swap(na,nb);std::swap(nc,nd);}
                m.smooth(j<19?Paint:Stripe,a,b,c,d,na,nb,nc,nd);
            }
            auto guard=[&](int i,int j){
                auto a=at(0,j);
                double taper=std::max(0.,std::abs(a.y)-1.276)/.374;
                switch(i){
                    case 0:return a;
                    case 1:return a+V{-.013,-.003*a.y,-.021};
                    case 2:return a+V{-.396,-.014*a.y,-.168};
                    case 3:return a+V{-.742,-.056*a.y,-.418+.078*taper};
                    default:return a+V{-.825,-.056*a.y,-.442+.078*taper};
                }
            };
            for(int i=0;i<4;i++)
                m.quad(i==0?Rubber:i==1?Zinc:i==3?Stripe:Body,guard(i,j),guard(i,j+1),guard(i+1,j+1),guard(i+1,j));
            auto a=guard(4,j),b=guard(4,j+1);
            m.quad(Iron,a,b,{-2.091,b.y,.84},{-2.091,a.y,.84});
        }
    }
}

// Draw the blue wing and the two quarterlights on the actual side of
// the nose. Its upper edge follows the last strip of the roof exactly.
void side(Model& m,int k){
    const double y=1.65*k;
    auto crest=[&](double a){
        const V edge=point(y,crown(y),0.);
        return V{std::lerp(edge.x,-seam,a),y,std::lerp(edge.z,spring,1.-(1.-a)*(1.-a))};
    };
    // A tapered side window sits below an opaque brow.
    constexpr double levels[]={.798,.907,1.048,1.507,2.432,2.472,2.53,2.574,2.665,
        2.753,2.812,2.876,2.937,2.998,3.047,3.102,3.138,3.206,3.28};
    auto row=[&](int i,int j){
        double t=j/14.;
        V a=point(y,line(i,y),0.);
        if(i==18)return crest(t);
        return V{std::lerp(a.x,-seam,t),y,std::lerp(a.z,levels[i],t)};
    };
    for(int i=0;i<18;i++)for(int j=0;j<14;j++){
        Surface c=i<4?Body:Stripe;
        if(i>=7 && i<=15 && j>=4 && j<=12)
            c=(j==4 || j==12 || i==7 || i==15)?Rubber:Glazing;
        m.quad(c,row(i,j),row(i,j+1),row(i+1,j+1),row(i+1,j));
    }
    // Taper the lower skirt back before the first wheel.
    const V a=row(0,0);
    for(int j=0;j<3;j++){
        constexpr double x[]={0.,.013,.396,.742};
        constexpr double dz[]={0.,-.021,-.168,-.34};
        constexpr double inset[]={0.,.003,.014,.056};
        auto q=[&](double d,int i){return V{-d,y*(1.-inset[i]),lip+dz[i]};};
        auto near=[&](int i){return q(-a.x+x[i],i);};
        auto far=[&](int i){return q(2.193-.086*i,i);};
        m.quad(j==1?Zinc:Body,near(j),near(j+1),far(j+1),far(j));
    }
    m.box(Iron,{-2.941,k*1.493,.893},{1.982,.234,.051});
}
void lamps(Model& m,const express::Hull& h,int k,bool rear){
    // Four lenses under the central divider. The surround follows
    // the V in the bottom of the glass, right down to the tip.
    auto lipLine=[](double u,double v){
        return std::lerp(1.653+.114*u,2.124+.07*u,v);
    };
    for(int j=0;j<14;j++)for(int i=0;i<8;i++){
        auto q=[&](int x,int z){
            const double v=z/14.,u=x/8.;
            return point(k*(.047+(.241+.046*v)*u),lipLine(u,v),.022);
        };
        auto mat=(j==0 || j==13 || i==7 || i==0)?Stripe:Seal;
        m.quad(mat,q(i,j),q(i+1,j),q(i+1,j+1),q(i,j+1));
    }
    for(int i=0;i<2;i++){
        const double y=k*(.169+.016*i),z=1.816+.207*i;
        h.oval(m,Zinc,y,z,.192,.145,.402,.041,.014*k,.003*k);
        h.projector(m,y,z,.071,rear?RedLight:Light,.065);
    }
    h.line(m,Stripe,.016*k,.829,.016*k,1.635,.007,.009);
    h.line(m,Seal,0.,1.408,.937*k,1.016,.008,.012,16);
    h.line(m,Seal,1.304*k,2.46,1.304*k,3.318,.017,.021,14);
}
}
void cab(Model& m,const Spec& s,bool rear){
    mask(m);
    const express::Hull h(s);
    // The little vehicle ID sits behind the top of the right hand
    // screen, clear of the driver's forward view and the wiper.
    {
        Model sign;
        sign.box(Seal,{-.019,0,0},{.041,.647,.132});
        numberPlate(sign,{},{1,0,0},{0,1,0},"AE01",.081,DeckLamp,Seal,false);
        const V at=point(-.704,3.222,-.067);
        const V n=normal(at),r=(point(-.702,3.222,0)-point(-.706,3.222,0)).unit();
        m.mount(sign,{at,n,r,n.cross(r).unit()});
    }
    for(int k:{-1,1}){
        side(m,k);
        lamps(m,h,k,rear);
        m.box(CabMist,{-3.355,k*1.533,1.689},{1.327,.106,1.311});
        m.box(Console,{-3.622,k*1.433,2.347},{.551,.239,.052});
        m.box(Iron,{-3.493,k*1.326,1.793},{.079,.132,.39});
        m.box(Alloy,{-3.462,k*1.326,1.945},{.043,.092,.031});
        m.beam(CabSlate,{-2.072,1.362*k,2.375},{-3.234,1.309*k,3.274},.076,.087);
    }
    m.box(Console,{-2.843,0,1.039},{2.272,2.949,.11});
    m.box(Iron,{-2.941,0,.842},{2.031,2.98,.077});
}
}
