#include "CabDetail.h"
#include "NumberPlate.h"

namespace rail {
namespace {
// The V set has three separate front volumes. A pointed ivory hood
// rolls into the flat windscreen, with a blue pilot set back below it.
// Stations are distances on the nominal nose in metres.
constexpr double length=6.85,foot=4.284,head=5.249;
double ease(double u){
    u=std::clamp(u,0.,1.);
    return u*u*(3.-2.*u);
}
double roundEnd(double x,double run){
    double k=std::clamp(x/run,0.,1.)-1.;
    return std::sqrt(1.-k*k);
}
struct Hikari {
    double scale;
    double width(double x)const{
        return 1.65*std::pow(roundEnd(x,4.238),1.281)*(.851+.149*ease((x-.846)/2.343));
    }
    double sill(double x)const{
        return 1.347-.329*ease((x-.537)/.885)+.252*ease((x-1.314)/3.571);
    }
    V deck(double d,double a)const{
        // Retreat at the two corner posts. The centre glass is nearly
        // flat. The triangular quarter lights turn across the flanks.
        const double t=std::abs(a);
        const double curve=.226*t*t+2.654*std::max(0.,t-.754);
        const double v=ease((d-2.37)/1.886)*(1.-ease((d-head)/(length-head)));
        const double depth=d+curve*v;
        double z;
        if(d<=foot)z=1.347+(.494+.222*d)*roundEnd(d,1.056);
        else if(d<head)z=std::lerp(1.347+.494+.222*foot,3.502,(d-foot)/(head-foot));
        else z=3.502+.308*roundEnd(d-head,.924);
        const double shoulder=ease((d-.2)/3.985);
        const double radius=std::lerp(.494+.197*d,.336,shoulder)+.024*ease((d-head)/.82);
        double roll=radius*roundEnd(d,1.056);
        const double power=2.+5.*shoulder-ease((d-head)/1.33);
        return {-scale*depth,a*width(depth),z-roll*(1.-std::sqrt(std::max(0.,1.-std::pow(t,power))))};
    }
    V floor(double x,double a)const{
        const double deep=ease((x-1.587)/2.661);
        const double lift=std::sqrt(std::max(0.,1.-std::pow(std::abs(a),2.+4.*deep)));
        const double keel=1.347-.414*roundEnd(x,1.122)-.643*deep;
        return {-scale*x,a*width(x),std::lerp(sill(x),keel,lift)};
    }
    V screen(double d,double y,double gap=0.)const{
        return deck(d,y/1.65)+V{gap*.62,0,gap*.81};
    }
    // Sample the rounded hood at a lamp height. This also places each
    // ridge of the reeded lens against the changing shoulder curvature.
    V lens(double x,double z,int k,double gap)const{
        const double h=deck(x,0.).z;
        const double power=2.+5.*ease((x-.2)/3.985);
        const double rise=std::clamp((z-h)/(h-deck(x,1.).z)+1.,0.,1.);
        const double a=std::pow(1.-rise*rise,1./power);
        return {-scale*x,k*(a*width(x)+gap),z};
    }
};

// Adaptive stations include the glazing edges so the four openings
// meet the hood and roof without overlapping a second opaque surface.
void shell(Model& m,const Hikari& h){
    constexpr int rings=24;
    constexpr double quarter=.921;
    struct Row {V pt[rings+2],normal[rings+2];};
    for(int k:{-1,1}){
        for(bool top:{false,true}){
            Row previous;
            V upper{},lower{};
            auto section=[&](double d,bool start,bool glazed,double from,double to){
                auto sample=[&](double x,double a){
                    return top?h.deck(x,a):h.floor(-h.deck(x,1.).x/h.scale,a);
                };
                Row current;
                for(int j=0;j<=rings+1;j++){
                    double a=j==18?quarter:std::sin((j>18?j-1:j)*pi/(2*rings));
                    double x=std::max(.001,d);
                    double lo=std::clamp(x-.0001,from,to),hi=std::clamp(x+.0001,from,to);
                    double u=k*a;
                    V pt=sample(d,u);
                    V along=sample(hi,u)-sample(lo,u);
                    V across=sample(x,std::min(1.,u+.0001))-sample(x,std::max(-1.,u-.0001));
                    V normal=across.cross(along).unit()*(top?1.:-1.);
                    if(a==1.)normal=V{-pt.x<4.564*h.scale?along.y*k:0.,-along.x*k,0}.unit();
                    current.pt[j]=pt;
                    current.normal[j]=normal;
                    if(!j || start)continue;
                    Surface mat=glazed && j<=18?Glazing:Body;
                    if(!top && d>1.32)mat=d>3.34 && j<23?Iron:Paint;
                    int a1=j-1,a2=j;
                    if((k>0)==top)std::swap(a1,a2);
                    m.smooth(mat,previous.pt[a1],current.pt[a1],current.pt[a2],previous.pt[a2],
                        previous.normal[a1],current.normal[a1],current.normal[a2],previous.normal[a2]);
                }
                if(top){
                    // Stitch each edge directly to its matching point on
                    // the undertray. The glass rake shifts both stations.
                    V p=current.pt[rings+1],q=h.floor(-p.x/h.scale,k);
                    if(!start){
                        if(k>0)m.quad(Body,lower,q,p,upper);
                        else m.quad(Body,lower,upper,p,q);
                    }
                    upper=p;lower=q;
                }
                previous=current;
            };
            auto patch=[&](double a,double b,int count,bool glazed=false){
                for(int j=0;j<=count;j++){
                    double u=double(j)/count;
                    section(std::lerp(a,b,a==0.?u*u:u),!j,glazed,a,b);
                }
            };
            patch(0.,1.32,28);
            patch(1.32,foot,26);
            patch(foot,head,10,top);
            patch(head,length,21);
        }
    }
}
void runningLight(Model& m,const Hikari& h,int k,bool rear){
    const double x=1.679,z=1.652;
    auto pt=[&](double u,double v,double gap){
        return h.lens(x+u,z+v,k,gap);
    };
    for(int end:{-1,1})for(int j=0;j<20;j++){
        auto rim=[&](int i,double width,double gap){
            double a=(i-10)*pi/20.;
            return pt(end*(.477+std::cos(a)*width),std::sin(a)*width,gap);
        };
        auto arc=[&](Surface mat,double high,double low,double a,double b){
            m.quad(mat,rim(j,high,a),rim(j+1,high,a),rim(j+1,low,b),rim(j,low,b));
        };
        arc(Silver,.116,.104,.015,.028);
        arc(Seal,.104,.077,.028,.022);
        m.triangle(Rubber,pt(end*.477,0.,.019),rim(j,.077,.022),rim(j+1,.077,.022));
    }
    for(int j=0;j<36;j++){
        double a=.477*(j/18.-1),b=a+.477/18;
        for(int side:{-1,1}){
            auto band=[&](Surface mat,double high,double low,double out,double in){
                m.quad(mat,pt(a,side*high,out),pt(b,side*high,out),pt(b,side*low,in),pt(a,side*low,in));
            };
            band(Silver,.116,.104,.015,.028);
            band(Seal,.104,.077,.028,.022);
            band(rear?Carmine:Bronze,.077,.054,.022,.026);
            band(rear?Carmine:Alloy,.054,0.,.026,.023);
        }
    }
    // Reflectors and warm filaments behind a line of fluted lenses.
    for(int p=0;p<4;p++){
        double u=(p-1.5)*.236;
        const bool lit=!rear || p==0 || p==3;
        const Surface lens=lit?(rear?RedLight:Light):Carmine;
        auto across=pt(u+.003,0.,0.)-pt(u-.003,0.,0.);
        auto up=pt(u,.003,0.)-pt(u,-.003,0.);
        const V normal=across.cross(up).unit()*k;
        auto center=pt(u,0.,.041)+normal*.023;
        for(int j=0;j<20;j++){
            auto circle=[&](int i,double radius,double gap){
                return pt(u+1.431*radius*std::cos(i*pi/10),radius*std::sin(i*pi/10),gap);
            };
            m.quad(rear?Carmine:Bronze,circle(j,.075,.034),circle(j+1,.075,.034),
                    circle(j+1,.057,.041),circle(j,.057,.041));
            m.triangle(lens,circle(j,.057,.041),circle(j+k,.057,.041),center);
        }
        if(lit)m.lamps.push_back({center,.059,normal});
        for(double v:{-.038,0.,.038}){
            auto a=pt(u+v,-.053,.048);
            m.beam(rear?Carmine:Bronze,a,pt(u+v,.053,.048),.004,.003);
        }
    }
}

void trim(Model& m,const Hikari& h){
    const V roof=h.deck(head,0.);
    // Raked surround, outer gaskets and the two swept corner posts.
    for(int k:{-1,1}){
        auto glass=[&](double d,double a,double gap){
            return h.deck(d,k*a)+V{gap,.75*gap*k*a,gap};
        };
        for(double d:{foot,head}){
            V last{};
            for(int i=0;i<=24;i++){
                V next=glass(d,.921*i/24.,.006);
                if(i)m.beam(Seal,last,next,.037,.033);
                last=next;
            }
        }
        for(double a:{.754,.921}){
            V last{};
            for(int i=0;i<=10;i++){
                double t=i/10.;
                V next=glass(std::lerp(foot,head,t),a==.921?a:a-.021*t,.014);
                if(i)m.beam(Rubber,last,next,.044,.055);
                last=next;
            }
        }
        // V9 carries a blue window band above the narrow blue line.
        auto band=[&](Surface mat,double lo,double hi,double a,double b){
            auto p=[&](double d,double z){return V{-d*h.scale,k*1.654,z};};
            m.quad(mat,p(a,lo),p(length,lo),p(length,hi),p(b,hi));
        };
        band(Stripe,1.95,2.038,5.005,5.091);
        band(Paint,2.125,3.21,5.171,6.243);
        // Bolted coupling cover and ventilation slots under the nose.
        for(bool top:{false,true}){
            V last{};
            for(int j=0;j<=34;j++){
                double a=k*std::sin(j*pi/68);
                V p=top?h.deck(.863,a):h.floor(.863,a);
                p.x+=.009;
                if(j)m.beam(Iron,last,p,.013,.011);
                last=p;
            }
        }
        m.beam(Iron,h.deck(.863,k)+V{.005,.003*k,0},h.floor(.863,k)+V{.005,.003*k,0},.012,.012);
        for(int j=0;j<6;j++){
            double y=k*(.055+j*.121);
            V p=h.floor(.997,y),q=h.floor(1.041,y);
            m.beam(Seal,p-V{0,0,.006},q-V{0,0,.006},.081,.007);
        }
    }
    V normal={.766,0.,.643*h.scale};
    auto label=h.screen(foot+.132,-1.053,.021);
    numberPlate(m,label,normal.unit(),{0,1,0},"V9",.098,Body,Seal,false);
    // Marker plate over the windscreen.
    m.box(Alloy,roof+V{-.136,0,.161},{.044,.236,.073});
    m.box(Seal,roof+V{-.109,0,.162},{.016,.203,.048});
    for(double k:{-.055,.055})m.box(Silver,roof+V{-.098,k,.162},{.016,.049,.026});
}
void pilot(Model& m,const Hikari& h){
    // The pressed pilot leans under the hood and ends in a diagonal
    // return just before the leading truck. A row of bolt heads follows
    // the joint with the ivory fibreglass.
    for(int k:{-1,1}){
        auto surface=[&](double a,double u){
            double depth=std::lerp(.96,1.33,u)+std::lerp(3.12,1.671,u)*(1.-std::cos(a));
            double y=k*(1.401+.068*u)*std::sin(a);
            double height=std::lerp(.198+.038*std::cos(a),.978+.163*std::sin(a),u);
            // The bolster stays at the same physical distance from the
            // coupling, even when the workshop stretches the upper hood.
            return V{-depth*std::min(1.,h.scale),y,height};
        };
        auto normal=[&](double a){
            return (surface(a+.0001,.5)-surface(a-.0001,.5)).cross(surface(a,1.)-surface(a,0.)).unit()*k;
        };
        for(int j=0;j<36;j++){
            double a=pi*j/72.,b=pi*(j+1)/72.;
            auto strip=[&](Surface mat,double lo,double hi){
                V n=normal(a),q=normal(b);
                if(k>0)m.smooth(mat,surface(a,lo),surface(b,lo),surface(b,hi),surface(a,hi),n,q,q,n);
                else m.smooth(mat,surface(b,lo),surface(a,lo),surface(a,hi),surface(b,hi),q,n,n,q);
            };
            strip(Iron,0,.029);strip(Paint,.029,.95);strip(Seal,.95,.969);strip(Paint,.969,1.);
            for(double u:{0.,1.}){
                V p=surface(a,u),q=surface(b,u);
                auto back=[&](V p){return V{-4.367*h.scale,p.y,u==0.?.259:1.101};};
                m.quad(u==0.?Shadow:Paint,p,q,back(q),back(p));
            }
            if(j%3==1){
                V p=surface(a,.891);
                m.tube(Alloy,p,p+normal(a)*.038,.021,8);
            }
            if(j>=13 && j<19){
                V delta=normal(a)*.029;
                auto panel=[&](double t,double v){return surface(t,v)+delta;};
                m.quad(Silver,panel(a,.044),panel(b,.044),panel(b,.219),panel(a,.219));
                auto p=panel((a+b)*.5,.134);
                m.tube(Iron,p,p+normal(a)*.017,.023,8);
            }
        }
        auto low=surface(pi*.5,0.),high=surface(pi*.5,1.);
        m.quad(Iron,low,high,{-length*h.scale,1.514*k,1.031},{-length*h.scale,1.364*k,.413});
    }
}
} // namespace

void grandHikari(Model& m,const Spec& spec,bool rear){
    const Hikari h{spec.nose()/length};
    shell(m,h);
    trim(m,h);
    for(int k:{-1,1})runningLight(m,h,k,rear);
    pilot(m,h);
}

WiperSweep hikariSweep(){
    return {(foot+.082)/length,(head-.057)/length,1.043,true};
}
V hikariScreen(const Spec& spec,double t,double y,double gap){
    return Hikari{spec.nose()/length}.screen(length*t,y,gap);
}
}
