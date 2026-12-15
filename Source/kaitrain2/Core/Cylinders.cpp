#include "Engines.h"

namespace rail {
namespace {
// The outer jacket splits along the centre plane in the shop. The
// closed version uses the same curved shell but skips the unseen bore.
struct Cylinder {
    Model& frame;
    Model* cover;
    int k;
    double y,z,inner,outer;
    V at(double x,double r,double a)const{
        return {x,k*(y+r*std::sin(a)),z+r*std::cos(a)};
    }

    // A surface of revolution, also used for the bevels and flange faces.
    void band(Model& m,Surface skin,double from,double a,double to,double b,int start,int end)const{
        auto n=[&](double t){
            const double h=to-from;
            return V{a-b,k*h*std::sin(t),h*std::cos(t)}.unit();
        };
        for(int i=start;i<end;i++){
            double u=(k<0?i+1:i)*pi/18,v=(k<0?i:i+1)*pi/18;
            m.smooth(skin,at(from,a,u),at(to,b,u),at(to,b,v),at(from,a,v),n(u),n(u),n(v),n(v));
        }
    }

    void shell(bool spool)const{
        const double rear=chestCenter-.458,front=chestCenter+.458;
        const double tail=-2.649,nose=spool?-1.429:-1.476;
        const double ridge=spool?.013:.021;
        // The flanges straddle the four corners of the opening.
        auto lip=[&](Model& m,double a,double b,int start,int end){
            band(m,Iron,a,outer,a+.006,outer+ridge,start,end);
            band(m,Alloy,a+.006,outer+ridge,a+.011,outer+ridge,start,end);
            band(m,Iron,a+.011,outer+ridge,b-.006,outer+ridge,start,end);
            band(m,Iron,b-.006,outer+ridge,b,outer,start,end);
        };
        band(frame,Paint,tail,outer,rear,outer,0,36);
        band(frame,Paint,front,outer,nose,outer,0,36);
        lip(frame,tail,tail+.046,0,36);
        lip(frame,nose-.046,nose,0,36);
        auto jacket=[&](Model& m,int start,int end){
            band(m,Paint,rear,outer,front,outer,start,end);
            lip(m,rear+.024,rear+.056,start,end);
            lip(m,front-.056,front-.024,start,end);
        };
        if(!cover){
            jacket(frame,0,36);
        }else{
            jacket(frame,18,36);
            jacket(*cover,0,18);
            band(frame,Alloy,front,inner,rear,inner,18,36);
            // Brass-coloured cut edges and a narrow steel liner.
            for(double t:{0.,pi}){
                auto edge=[&](Surface skin,double a,double b){
                    auto p=at(rear,a,t),q=at(rear,b,t),u=at(front,b,t),v=at(front,a,t);
                    if((k>0)==(t==0.))frame.quad(skin,p,q,u,v);
                    else frame.quad(skin,v,u,q,p);
                };
                edge(Bronze,inner+.009,outer);
                edge(Silver,inner,inner+.009);
            }
            for(double x:{rear,front}){
                double dir=x<chestCenter?-1.:1.;
                frame.tube(Alloy,at(x,0,0),at(x+dir*.026,0,0),outer,36);
                frame.tube(Iron,at(x-dir*.005,0,0),at(x,0,0),inner,36);
            }
        }
        // Cast end plates, gland at the rear and a circle of studs.
        for(double x:{tail,nose}){
            double dir=x==tail?-1.:1.;
            auto disk=[&](Surface mat,double a,double b,double r){
                frame.tube(mat,at(x+dir*a,0,0),at(x+dir*b,0,0),r,32);
            };
            disk(Iron,-.009,.022,outer);
            disk(Paint,.019,.047,outer*.838);
            disk(Iron,.046,.061,outer*.513);
            disk(Alloy,.06,.066,outer*.481);
            disk(Iron,.063,.078,spool?.057:.091);
            if(x==tail)disk(Bronze,.078,.097,spool?.04:.063);
            int count=spool?8:16;
            for(int i=0;i<count;i++){
                double t=2*pi*i/count;
                auto p=at(x+dir*.043,outer*.749,t);
                frame.tube(Alloy,p,p+V{dir*.019,0,0},spool?.012:.022,6);
            }
        }
    }
};

void porting(Model& frame,Model* cover,const SteamLayout& g,int k){
    const double r=g.bore*.5,low=g.radius+r,high=g.radius+valveHeight-.105;
    frame.box(Paint,{chestCenter,k*1.103,(low+high)*.5},{.946,.152,high-low+.041});
    Model& jacket=cover?*cover:frame;
    jacket.box(Paint,{chestCenter,k*1.263,(low+high)*.5},{.946,.163,high-low+.096});
    for(int i=-2;i<=2;i++){
        jacket.box(Iron,{chestCenter+i*.182,k*1.349,(low+high)*.5},{.025,.021,high-low+.069});
        jacket.tube(Alloy,{chestCenter+i*.182,k*1.352,low+.044},{chestCenter+i*.182,k*1.376,low+.044},.018,6);
    }
    if(!cover)return;
    // In section the two sloping passages run from the valve sleeve
    // to opposite ends of the working cylinder.
    for(double d:{-1.,1.}){
        V a{chestCenter+.404*d,1.184*k,low},b{chestCenter+.236*d,1.236*k,high};
        for(double offset:{-.036,.036}){
            V shift{offset,0,0};
            frame.beam(Bronze,a+shift,b+shift,.039,.018);
        }
        frame.beam(Seal,a,b,.036,.042);
        frame.box(Iron,a,{.064,.063,.014});
        frame.box(Iron,b,{.072,.05,.016});
    }
}

void drainLines(Model& m,const SteamLayout& g,int k){
    double z=g.radius-g.bore*.5+.021;
    m.tube(Paint,{-1.586,k*1.289,z},{-1.658,k*1.338,.229},.034,10);
    m.tube(Alloy,{-1.618,k*1.464,z},{-2.512,k*1.464,z},.018);
    for(double x:{-1.618,-2.512}){
        m.tube(Iron,{x,k*1.274,z},{x,k*1.464,z},.032);
        m.tube(Iron,{x-.042,k*1.464,z},{x+.042,k*1.464,z},.046,12);
        m.tube(Bronze,{x,k*1.464,z-.077},{x,k*1.464,z-.028},.029,8);
    }
}
}

void steamCylinders(Model& frame,const SteamLayout& g,Model* cover){
    for(int k:{-1,1}){
        Cylinder{frame,cover,k,1.184,g.radius,g.bore*.5,g.bore*.5+.073}.shell(false);
        Cylinder{frame,cover,k,1.236,g.radius+valveHeight,.105,.139}.shell(true);
        porting(frame,cover,g,k);
        drainLines(cover?*cover:frame,g,k);
        for(double d:{-1.,1.}){
            double z=g.radius+d*.146;
            frame.box(Iron,{-3.293,k*1.17,z},{1.338,.153,.072});
            frame.box(Silver,{-3.321,k*1.176,z-.034*d},{1.242,.133,.008});
            for(double x:{-3.915,-2.78})
                frame.tube(Alloy,{x,k*1.211,z},{x,k*1.266,z},.022,6);
        }
    }
}

// Only part of the foreground assembly when viewed in the workshop.
// Both sets of rings stay in the moving piston or spindle frame.
void pistonRings(Model& m,const Mechanism& p){
    const bool spool=p.kind==Part::Valve;
    const double y=spool?-.107*p.side:0.;
    const double r=spool?.103:p.bore*.5-.002;
    const double center=chestCenter-(spool?valveCenter:slideCenter);
    auto disk=[&](Surface mat,double a,double b,double radius){
        m.tube(mat,{center+a,y,0},{center+b,y,0},radius,28);
    };
    auto head=[&](double x,double width){
        disk(Iron,x-width,x+width,r-.009);
        for(int d:{-1,1}){
            disk(Alloy,x+width*d,x+(width+.009)*d,r-.007);
            disk(Bronze,x+width*d*.62,x+width*d*.844,r);
            disk(Silver,x+width*d*.142,x+width*d*.399,r);
            disk(Iron,x+width*d,x+(width+.023)*d,r*.572);
        }
    };
    if(spool){
        head(-.236,.039);head(.236,.039);
    }else{
        head(0.,.049);
        disk(Bronze,.069,.086,r*.331);
        disk(Silver,.086,.096,r*.223);
    }
}
}
