#pragma once
#include "Geometry.h"

namespace rail::panes {
// Cut convex, rounded openings through both skins of an extruded coach.
// Distance d increases away from the front. The profile can roll up over
// the roof. Each surface uses the same horizontal cuts along its bends.
struct P {
    double d,z;
    P towards(P b,double t)const{return {std::lerp(d,b.d,t),std::lerp(z,b.z,t)};}
};
using Loop=std::vector<P>;
inline Loop rounded(const Loop& polygon,double radius,int steps){
    Loop out;
    int n=int(polygon.size());
    out.reserve(n*(steps+1));
    for(int i=0;i<n;i++){
        const auto x=polygon[i];
        auto handle=[&](P b){
            return x.towards(b,std::min(.446,radius/std::hypot(b.d-x.d,b.z-x.z)));
        };
        if(!steps || !radius){out.push_back(x);continue;}
        const auto a=handle(polygon[(i+n-1)%n]),b=handle(polygon[(i+1)%n]);
        for(int j=0;j<=steps;j++){
            double t=double(j)/steps;
            out.push_back(a.towards(x,t).towards(x.towards(b,t),t));
        }
    }
    return out;
}
struct Pane {
    Loop rim;
    Surface glass,trim;
    double seal;
};
struct Field {
    std::vector<Pane> holes;
    void cut(const Loop& polygon,double r=.138,int n=3,Surface glass=Glazing,double seal=.027,Surface trim=Seal){
        holes.push_back({rounded(polygon,r,n),glass,trim,seal});
    }
    void light(double d,double z,double w,double h,double r=.055,Surface glass=Glazing){
        const double x=w*.5,y=h*.5;
        cut({{d-x,z-y},{d+x,z-y},{d+x,z+y},{d-x,z+y}},r,w>.6?3:2,glass,w>.6?.029:.021);
    }
    // Between adjacent levels every edge is a straight line. Horizontal
    // edges do not participate. Walk left to right, filling the spaces
    // between panes and joining the skins only around each reveal.
    template<class Section>
    void build(Model& m,int side,Surface skin,Surface lining,const Section& profile,
               double a,double b,double bottom,double top,std::vector<double> cuts,
               double inset=.086,double flush=0.,double recess=.017)const{
        struct Line {
            double lo,hi;
            double center()const{return (lo+hi)*.5;}
        };
        struct Span { Line left,right;const Pane* pane; };
        std::vector<double> levels={bottom,top};
        for(auto z:cuts)if(z>bottom && z<top)levels.push_back(z);
        for(const auto& h:holes)for(auto& p:h.rim)levels.push_back(p.z);
        std::sort(levels.begin(),levels.end());
        levels.erase(std::unique(levels.begin(),levels.end(),[](double u,double v){return std::abs(u-v)<1.e-6;}),levels.end());
        std::vector<Span> active;
        for(size_t j=1;j<levels.size();j++){
            const double z=levels[j-1],h=levels[j],test=(z+h)*.5;
            active.clear();
            for(const auto& hole:holes){
                const Loop& loop=hole.rim;
                Line bounds[2];
                int count=0;
                P u=loop.back();
                for(const auto& v:loop){
                    if((u.z<test)!=(v.z<test)){
                        auto at=[&](double k){return u.towards(v,(k-u.z)/(v.z-u.z)).d;};
                        bounds[count++]={at(z),at(h)};
                        if(count==2)break;
                    }
                    u=v;
                }
                if(count==2){
                    if(bounds[1].center()<bounds[0].center())std::swap(bounds[0],bounds[1]);
                    active.push_back({bounds[0],bounds[1],&hole});
                }
            }
            std::sort(active.begin(),active.end(),[](const Span& l,const Span& r){return l.left.center()<r.left.center();});
            auto pt=[&](double d,double y,double rise){return V{-d,side*(profile(y)+flush+rise),y};};
            auto normal=[&](double k){
                double slope=(profile(k+.0001)-profile(k-.0001))/.0002;
                return V{0.,double(side),-slope}.unit();
            };
            V p=normal(z),q=normal(h);
            auto band=[&](Surface mat,Line u,Line v,double depth,bool in){
                if(u.center()+.000001>=v.center())return;
                if((side<0)!=in)std::swap(u,v);
                V n=p*(in?-1:1),t=q*(in?-1:1);
                m.smooth(mat,pt(u.lo,z,depth),pt(v.lo,z,depth),pt(v.hi,h,depth),pt(u.hi,h,depth),n,n,t,t);
            };
            auto wall=[&](Line u,Line v){
                band(skin,u,v,0.,false);
                band(lining,u,v,-inset,true);
            };
            Line left{a,a};
            for(const auto& span:active){
                wall(left,span.left);
                band(span.pane->glass,span.left,span.right,-recess,false);
                left=span.right;
            }
            wall(left,{b,b});
        }
        for(const auto& hole:holes){
            // Split long vertical returns at the shoulder too. A straight
            // chord across a curved window would leave daylight in the jamb.
            auto at=[&](P p,double r){return V{-p.d,side*(profile(p.z)+flush+r),p.z};};
            auto reveal=[&](P u,P v){
                auto p=at(u,-.011),q=at(v,-.011);
                if((p-q).norm()<.0001)return;
                m.quad(hole.trim,at(u,0),at(v,0),at(v,-inset),at(u,-inset));
                m.tube(hole.trim,p,q,hole.seal*.5,5);
            };
            auto prev=hole.rim.back();
            for(auto curr:hole.rim){
                P u=prev,v=curr;
                if(u.z>v.z)std::swap(u,v);
                P start=u;
                for(double level:cuts)if(level>u.z && level<v.z){
                    const P mid=u.towards(v,(level-u.z)/(v.z-u.z));
                    reveal(start,mid);
                    start=mid;
                }
                reveal(start,v);
                prev=curr;
            }
        }
    }
};
}
