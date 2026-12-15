#include "Spacia.h"
#include "Express.h"

namespace rail::spx {
namespace {
constexpr double base=1.028;
double brow(double y){
    const double q=std::abs(y/1.65);
    return 3.714-.111*q*q-.279*q*q*q-.104*express::round(q);
}
}

// The outer face follows the same rake as the front light array.
// Progressively increase the rake up to the top edge of the glass.
V point(double y,double z,double raise){
    const double t=std::max(0.,z-1.247);
    const double foot=.107*std::pow(std::max(0.,1.259-z)/.231,2);
    const double rake=.036+.187*t+.227*t*t+.059*t*t*t;
    const double cheek=.108*y*y+.179*express::arc(y,1.181);
    return {-rake-cheek-foot+raise,y,z};
}

namespace {
V normal(V p){
    if(std::abs(p.y)>1.6499)return {0,p.y>0?1.:-1.,0};
    const V a=point(p.y+.0001,p.z,0)-point(p.y-.0001,p.z,0);
    const V b=point(p.y,p.z+.0001,0)-point(p.y,p.z-.0001,0);
    return a.cross(b).unit();
}
double width(int row){
    if(row<4)return .562;
    if(row<=9)return .562+.056*(row-4);
    if(row<20)return .842+.052*(row-9);
    return 1.372;
}
double yAt(int row,int col){
    const double w=width(row);
    if(col<=16)return (w-.047)*col/16.;
    if(col==17)return w;
    return w+(1.65-w)*std::sin((col-17)*pi/22.);
}
double zAt(int row,double y){
    constexpr double levels[]={base,1.138,1.227,1.433,1.494,1.684,1.879,2.01,2.085,2.13};
    const double wind=3.487-.047*y*y-.218*std::max(0.,y-.782);
    if(row<=9)return levels[row];
    if(row<=19)return std::lerp(2.13,wind,(row-9)/10.);
    if(row==20)return wind+.043;
    // At the very outer edge leave the spring line perfectly level.
    return brow(y);
}
V front(int row,int j,int k){
    const double y=k*yAt(row,j);
    double z=zAt(row,std::abs(y));
    if(row>9 && row<21 && j>17){
        const double edge=width(row);
        double v=(std::abs(y)-edge)/(1.65-edge);
        z=std::lerp(zAt(row,edge),2.13+.088*(row-9),v);
    }
    return point(y,z,0.);
}
void browRoof(Model& m,int k,int j){
    auto at=[&](int i,int n){
        const auto p=front(21,n,k);
        const auto h=top-.36*express::round(std::pow(p.y/1.65,3));
        const double t=i/13.;
        // Shallow raised canopy with an abrupt step back down behind
        // the aerial. The outer corners stay flush to the crew door.
        const double q=std::abs(p.y/1.65);
        double r=1.-std::pow(1.-t,3);
        double lip=.207*std::min(1.,(1.-q)*2.319)*express::ease(t*3.4)*(1.-express::ease((t-.801)/.145));
        return V{std::lerp(p.x,-seam,t),p.y,std::lerp(p.z,h,r)+lip};
    };
    auto nrm=[&](int i,int n){
        const auto a=at(i,std::min(28,n+1))-at(i,std::max(0,n-1));
        const auto b=at(std::min(i+1,13),n)-at(std::max(0,i-1),n);
        return (a.cross(b)*k).unit();
    };
    for(int i=0;i<13;i++){
        V a=at(i,j),b=at(i,j+1),c=at(i+1,j+1),d=at(i+1,j);
        V p=nrm(i,j),q=nrm(i,j+1),r=nrm(i+1,j+1),s=nrm(i+1,j);
        if(!i){p=normal(a);q=normal(b);}
        if(k<0){std::swap(a,b);std::swap(c,d);std::swap(p,q);std::swap(r,s);}
        m.smooth(Paint,a,b,c,d,p,q,r,s);
        if(i<3 && j>=10 && j<16 && j>=10+2*i){
            auto mark=[&](int step,int col){
                auto v=at(step,col);
                v.z+=.006;
                return v;
            };
            auto p0=mark(i,j),p1=mark(i,j+1),p2=mark(i+1,j+1),p3=mark(i+1,j);
            if(j==10+2*i)m.triangle(Body,p0,p1,p1+(p2-p1)*.5);
            else if(j==11+2*i)m.quad(Body,p0,p1,p2,p0+(p3-p0)*.5);
            else m.quad(Body,p0,p1,p2,p3);
        }
    }
}
void shell(Model& m,int k){
    for(int j=0;j<28;j++){
        for(int i=0;i<21;i++){
            V a=front(i,j,k),b=front(i,j+1,k),c=front(i+1,j+1,k),d=front(i+1,j,k);
            Surface color=Paint;
            if(i>=3 && i<20 && j<17){
                color=Body;
                if(i>=9 && i<19)color=j==16?Seal:Glazing;
                if(i==8 || i==19)color=Seal;
            }
            if(k<0){std::swap(a,b);std::swap(c,d);}
            m.smooth(color,a,b,c,d,normal(a),normal(b),normal(c),normal(d));
        }
        browRoof(m,k,j);
        V a=front(0,j,k),b=front(0,j+1,k);
        m.quad(Iron,a,b,{-seam,b.y,base},{-seam,a.y,base});
    }
    // Triangular side glass, then a pentagonal quarterlight.
    const double y=1.65*k;
    auto edge=[&](int i){return front(i,28,k);};
    for(int i=0;i<21;i++){
        V a=edge(i),b=edge(i+1);
        auto joint=[&](V v,int col){
            const double h=v.z;
            const double u=express::unit((h-2.13)/.704);
            const double w=express::unit((h-2.13)/1.026);
            double a=std::lerp(.948,1.867,u);
            double x[]={-v.x,a-.054,a,std::lerp(1.986,2.038,u),2.081+.161*w,2.175+.144*w,
                2.784+.299*(1.-std::abs(1.92*w-1.)),2.843+.313*(1.-std::abs(1.92*w-1.)),3.289};
            // Continue the same skin from the oblique triangular tips
            // over the tops of the windows.
            if(col>=1 && col<=3 && h>2.834)x[col]=std::lerp(x[col],2.217,(h-2.834)/.39);
            if(col>=1)x[col]=std::max(x[col],-v.x+.003*col);
            return V{-x[col],y,v.z};
        };
        for(int j=0;j<8;j++){
            Surface color=Paint;
            if(i>=8 && i<=16 && j>=1 && j<3)color=i>=9 && i<=15 && j==2?Glazing:Seal;
            if(i>=8 && i<=19 && j>=4 && j<=6)color=i>=9 && i<=18 && j==5?Glazing:Seal;
            V p=joint(a,j),q=joint(b,j),r=joint(b,j+1),s=joint(a,j+1);
            if(k<0){std::swap(p,q);std::swap(r,s);}
            m.quad(color,p,q,r,s);
        }
    }
    m.box(CabSlate,{-2.173,k*1.563,2.054},{2.371,.173,.078});
    m.box(CabMist,{-2.354,k*1.584,1.614},{1.886,.099,.871});
    // A short crew door in line with the last side post.
    constexpr double a=3.289,b=3.817;
    auto panel=[&](double lo,double hi,Surface mat,double x,double w){
        m.box(mat,{-.5*(x+w),y-k*.041,.5*(hi+lo)},{w-x,.082,hi-lo});
    };
    panel(base,spring,Paint,b,seam);
    panel(base,2.243,Paint,a,b);
    panel(2.243,3.006,Paint,a,a+.093);
    panel(2.243,3.006,Paint,b-.093,b);
    panel(3.006,spring,Paint,a,b);
    m.quad(Glazing,{-a-.094,k*1.622,2.242},{-a-.094,k*1.622,3.007},
        {-b+.094,k*1.622,3.007},{-b+.094,k*1.622,2.242});
    for(double d:{a,b}){
        m.box(Zinc,{-d,k*1.653,2.184},{.017,.012,1.934});
        V q{-d+(d==a?.067:-.067),k*1.692,1.416};
        m.tube(Silver,q,q+V{0,0,1.084},.017,9);
        for(double v:{0.,1.084})m.tube(Zinc,q+V{0,0,v},q+V{0,-.065*k,v},.021,8);
    }
    m.box(Iron,{-3.553,k*1.651,1.248},{.519,.017,.014});
    m.box(Alloy,{-3.553,k*1.652,3.145},{.533,.011,.021});
    m.box(Seal,{-3.406,k*1.661,2.07},{.096,.039,.134});
    m.tube(Silver,{-3.411,k*1.689,2.078},{-3.559,k*1.689,2.078},.017,8);
    for(int j:{-1,1}){
        m.box(Rubber,{-3.553+j*.167,k*1.636,2.625},{.027,.043,.766});
        m.box(Rubber,{-3.553,k*1.636,2.625+j*.381},{.342,.043,.026});
    }
}

// Stepped surround, 16 columns of optic cells and a glazed lip.
void array(Model& m,const express::Hull& h,bool rear){
    for(int k:{-1,1}){
        h.line(m,Stripe,0.,1.527,.478*k,1.527,.018,.018,9);
        h.line(m,Stripe,.478*k,1.527,.664*k,1.842,.018,.018,8);
        h.line(m,Stripe,0.,1.842,.664*k,1.842,.018,.018,9);
        for(int i=0;i<8;i++)for(int j=0;j<3;j++){
            const double y=(i+.5)*(.067+.004*j)*k,z=1.606+.076*j;
            const auto p=point(y,z,.031),n=normal(p);
            const bool emitting=rear?(j==1 && i>=5):((i<=2 && j==1) || (i==1 && j!=1));
            Surface lens=emitting?(rear?RedLight:Light):CabSlate;
            m.tube(Seal,p-n*.06,p+n*.006,.034,9);
            m.tube(Zinc,p+n*.006,p+n*.011,.026,9);
            m.tube(lens,p+n*.011,p+n*.017,.017,9);
        }
        auto focus=point(k*(rear?.479:.119),1.687,.049);
        m.lamps.push_back({focus,rear?.067:.105,normal(focus)});
    }
    m.box(Console,{-.817,0,1.695},{.428,1.406,.251});
}
void pilot(Model& m,int k){
    auto rim=[&](int j,int i){
        const double u=i*pi/28.;
        double x=-.154-.281*std::sin(u)-1.565*(1.-std::cos(u));
        const double y=k*(.947+.641*std::sin(u));
        if(j==0)return V{x-.141-.035*std::sin(u),y,.997};
        if(j==1)return V{x-.118,y,.942};
        if(j==2)return V{x-.053-.013*std::sin(u),y,.611};
        if(j==3)return V{x-.071+.715*std::pow(std::sin(u),3),y,.216};
        return V{x-.095+.771*std::pow(std::sin(u),3),y,.147};
    };
    auto normal=[&](int j,int i){
        const auto a=rim(j,std::min(14,i+1))-rim(j,std::max(i-1,0));
        const auto b=rim(std::max(0,j-1),i)-rim(std::min(4,j+1),i);
        return (a.cross(b)*k).unit();
    };
    for(int i=0;i<14;i++){
        for(int j=0;j<4;j++){
            auto a=rim(j,i),b=rim(j+1,i),c=rim(j+1,i+1),d=rim(j,i+1);
            auto na=normal(j,i),nb=normal(j+1,i),nc=normal(j+1,i+1),nd=normal(j,i+1);
            if(k<0){std::swap(a,b);std::swap(c,d);std::swap(na,nb);std::swap(nc,nd);}
            m.smooth(j==0?Iron:Paint,a,b,c,d,na,nb,nc,nd);
        }
        auto a=rim(4,i),b=rim(4,i+1);
        m.quad(Iron,a,b,{-1.886,b.y,.336},{-1.886,a.y,.336});
    }
    for(int j=1;j<4;j++){
        auto a=rim(j,0),b=rim(j+1,0);
        m.quad(Stripe,a,b,{-1.231,b.y,b.z},{-1.231,a.y,a.z});
    }
    m.box(Iron,{-.717,k*.783,.694},{.764,.274,.413});
    for(int i=-2;i<=2;i++)m.box(Seal,{-.331,k*.773,.704+i*.058},{.021,.173,.035});
    m.box(Iron,{-1.396,k*.928,.761},{.456,.733,.349});
    // Thin black seam between the upper shell and snow guard.
    for(int i=0;i<24;i++){
        double t=i/24.;
        auto p=[&](double a){return point(1.65*k*a,base,.0);};
        m.tube(Iron,p(t),p(t+1./24.),.014,6);
    }
    m.box(Seal,{-1.311,k*1.541,.974},{1.444,.061,.068});
}
}
void cab(Model& m,const Spec& s,bool rear){
    for(int k:{-1,1}){
        shell(m,k);
        pilot(m,k);
    }
    array(m,express::Hull(s),rear);
    m.box(Paint,{-.682,0,.246},{.964,1.911,.154});
    m.box(Iron,{-.697,0,.334},{1.003,1.883,.021});
    m.box(Body,{-1.224,0,.688},{.413,2.249,.702});
    m.box(Iron,{-.621,0,.846},{1.126,.739,.116});
    m.box(Alloy,{-.361,0,.689},{.459,.523,.12});
    m.box(Zinc,{-.384,0,.569},{.466,.541,.109});
    m.tube(Zinc,{-.184,-.282,.618},{-.184,.282,.618},.072,16);
    m.box(Iron,{-.304,0,.872},{.534,.641,.174});
    // Rounded electrical cover projects past the open skirt.
    upholster(m,Zinc,{-.083,0,.948},{.165,.332,.191},{.072,.064,.059});
    upholster(m,Alloy,{.083,0,.939},{.023,.316,.172},{.021,.043,.041});
    m.tube(Alloy,{-.103,-.104,1.184},{-.103,.104,1.184},.011,6);
    for(int k:{-1,1}){
        m.tube(Alloy,{-.103,k*.107,1.126},{-.103,k*.107,1.188},.011,6);
        m.tube(Rubber,{-.253,k*.558,.897},{-.618,k*.668,.641},.037,9);
        m.box(Alloy,{-.172,k*.558,.916},{.196,.182,.294});
        m.tube(Seal,{-.179,k*.558,.939},{-.066,k*.558,.939},.054,12);
        m.tube(Silver,{-.074,k*.558,.939},{-.044,k*.558,.939},.034,12);
        for(int j:{-1,1}){
            V stud{-.083,.558*k+.054*j,.826};
            m.tube(Iron,stud,stud+V{.034,0,0},.014,6);
        }
        m.box(Iron,{-.267,k*.608,.731},{.204,.513,.061});
        m.beam(Zinc,{-.328,k*.243,.697},{-.252,k*.594,.737},.087,.098);
        m.box(Alloy,{-.276,k*.711,.957},{.183,.067,.094});
        m.tube(Silver,{-.187,k*.712,.936},{-.151,k*.712,.936},.03,6);
        // Hoses loop down from the socket on each side of the head.
        auto hose=[&](int j){
            double t=j/9.;
            return V{-.244-.666*t,.637*k+.143*k*t,.832-.214*t-.277*std::sin(t*pi)};
        };
        for(int j=0;j<9;j++)m.tube(j==2 || j==7?Zinc:Rubber,hose(j),hose(j+1),.025,7);
    }
    m.box(Carpet,{-2.473,0,1.078},{3.401,2.991,.094});
    m.box(Console,{-2.005,0,1.172},{2.656,2.832,.092});
    m.box(Iron,{-1.973,0,1.68},{1.382,2.833,.859});
    m.box(Console,{-1.554,0,2.028},{1.653,2.866,.111});
    m.box(Seal,{-3.213,0,3.443},{1.969,2.094,.114});
}
}
