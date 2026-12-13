#include "Geometry.h"
#include <algorithm>
namespace rail {
// Section profiles for the observation, airport and overnight trains. The
// horizontal curvature, windscreen and lower apron can be varied independently.
void buildPanorama(Model& m,const Spec& s,bool rear){
    auto id=s.series;
    bool rapit=id==Series::Rapit,gse=id==Series::GSE,vse=id==Series::VSE,sky=id==Series::Skyliner;
    bool bird=id==Series::Hinotori,crystal=id==Series::Shimakaze,spacia=id==Series::Spacia;
    bool orb=id==Series::Laview,saphir=id==Series::Saphir,gold=id==Series::ShikiShima;
    bool green=id==Series::Mizukaze;
    double L=s.nose(),h=s.roof(),cap=h-.36;
    auto ramp=[](double v){return std::clamp(v,0.,1.);};
    auto ease=[&](double v){v=ramp(v);return v*v*(3.-2.*v);};
    auto point=[&](double y,double z){
        double w=std::abs(y)/1.65;
        double oval=1-std::sqrt(std::max(0.,1-w*w));
        double lip=ease((1.55-z)/.63);
        double x=.6*oval+.6*ease((z-1.52)/2.)+.15*lip;
        if(rapit)x=.286*lip+.68*ease((z-1.14)/2.4)+1.21*oval+
            .44*ease((std::abs(y)-.68)/.77)*ease((z-1.21)/1.18);
        if(gse || vse)x=.24*lip+(gse?.71:.85)*oval+.32*ease((z-1.27)/1.84)
            +(vse?.45:.56)*L*ease((z-2.96)/1.26);
        if(bird)x=.28*lip+.87*oval+L*.445*ease((z-1.21)/2.78);
        if(crystal)x=.26*lip+.94*std::max(0.,w-.47)+L*.32*ramp((z-1.57)/2.19);
        if(spacia)x=.16*lip+.45*oval+.27*w+L*.32*ease((z-1.41)/2.21);
        if(orb){
            double d=(z-2.08)/1.56;
            x=1.435*(1-std::sqrt(std::max(0.,1-d*d))*(1-oval));
        }
        if(sky)x=.17*lip+.82*oval+L*.59*ease((z-1.13)/2.54);
        if(saphir)x=.11*lip+.47*oval+L*.26*ease((z-1.4)/2.3);
        if(gold)x=.09*lip+.96*std::max(0.,w-.62)+.23*w+L*.32*ramp((z-1.41)/2.5);
        if(green)x=.13*lip+.68*oval+.51*L*ease((z-1.9)/2.5);
        return V{-std::min(x,L-.16),y,z};
    };
    auto normal=[&](double y,double z){
        return (point(y+.0001,z)-point(y-.0001,z)).cross(point(y,z+.0001)-point(y,z-.0001)).unit();
    };
    auto paint=[&](double y,double z){
        double w=std::abs(y),rise=s.cabRise();
        Surface skin=crystal||saphir||sky?Body:Paint;
        if(z<1.055)skin=Iron;
        if(bird && z<1.32)skin=Seal;
        if((gse||vse) && z>1.81 && z<3.084 && w<1.53)
            return z<1.91||z>3.01||w>1.46?Seal:Glazing;
        if(green && z>1.73 && z<2.64 && w<1.33)return w<.05?Seal:Glazing;
        double lower=2.01+rise,upper=3.347+rise,width=1.52;
        if(gse||vse){lower=3.337;upper=4.146;width=1.24;}
        if(rapit){lower=2.075;upper=3.48;width=1.09;}
        if(crystal){lower=1.997;upper=3.68;width=1.61;}
        if(orb){lower=1.97;upper=3.39;width=1.535;}
        if(green){lower=2.94;upper=3.83;width=1.29;}
        if(gold){lower=1.66;upper=3.34;width=1.42;}
        if(sky){lower=2.39;upper=3.36;width=1.22;}
        double u=w/width,v=std::abs((z-.5*(lower+upper))*2/(upper-lower));
        double aperture=std::max(u,v);
        if(orb||rapit||bird||spacia)aperture=std::pow(std::pow(u,3.)+std::pow(v,3.),1./3.);
        if(gold||crystal)aperture=std::max(aperture,(u+v)/1.79);
        if(aperture<=1.){
            if(crystal && std::abs(w-.775)<.04)return Seal;
            if((saphir||green||gold) && w<.046)return Seal;
            return Glazing;
        }
        if(aperture<1.085)return Seal;
        if(rapit && w>.98 && w<1.265 && z>1.52)return Seal;
        if(sky && w<.52+.65*ramp(z-1.41))return Paint;
        if(crystal && z<1.84)return Paint;
        if(saphir && (z>3.54 || z<2.19))return Paint;
        if(spacia && z<1.46)return Alloy;
        if((vse||bird||green) && std::abs(z-1.62)<.045)return Stripe;
        if(gold && w>.97 && w<1.44 && z<1.92)return Seal;
        return skin;
    };
    // Split boundary triangles at the actual glazing edge. This keeps the
    // round Laview windscreen and the facet lines clean at cab distance.
    struct Sample{double y,z;Surface mat;};
    auto sample=[&](double y,double z){return Sample{y,z,paint(y,z)};};
    auto emit=[&](Surface mat,Sample a,Sample b,Sample c,Sample d){
        m.smooth(mat,point(a.y,a.z),point(b.y,b.z),point(c.y,c.z),point(d.y,d.z),
            normal(a.y,a.z),normal(b.y,b.z),normal(c.y,c.z),normal(d.y,d.z));
    };
    auto boundary=[&](Sample a,Sample b){
        for(int n=0;n<10;n++){
            auto mid=sample((a.y+b.y)/2,(a.z+b.z)/2);
            if(mid.mat==a.mat)a=mid;else b=mid;
        }
        return a;
    };
    auto triangle=[&](Sample a,Sample b,Sample c){
        if(a.mat==b.mat && b.mat==c.mat){emit(a.mat,a,b,c,c);return;}
        if(a.mat==b.mat)std::swap(a,c);
        else if(a.mat==c.mat)std::swap(a,b);
        auto ab=boundary(a,b),ac=boundary(a,c);
        emit(a.mat,a,ab,ac,ac);
        if(b.mat==c.mat)emit(b.mat,ab,b,c,ac);
        else{
            auto bc=boundary(b,c);
            emit(b.mat,ab,b,bc,ac);emit(c.mat,bc,c,ac,ac);
        }
    };
    auto crown=[&](double y){return cap+.36*std::sqrt(std::max(0.,1-std::pow(y/1.65,6)));};
    for(int k=0;k<88;k++){
        double a=(k-44)*1.65/44,b=(k-43)*1.65/44;
        for(int i=0;i<72;i++){
            double z=.92+(cap-.92)*i/72,t=.92+(cap-.92)*(i+1)/72;
            auto ll=sample(a,z),lr=sample(b,z),ur=sample(b,t),ul=sample(a,t);
            if(ll.mat==lr.mat && ll.mat==ur.mat && ll.mat==ul.mat)emit(ll.mat,ll,lr,ur,ul);
            else {triangle(ll,lr,ur);triangle(ll,ur,ul);}
        }
        V p=point(a,cap),q=point(b,cap);
        V top{p.x-.12,a,crown(a)},next{q.x-.12,b,crown(b)};
        m.quad(Paint,p,q,next,top);
        m.quad(Paint,top,next,{-L,b,next.z},{-L,a,top.z});
        m.quad(Iron,point(b,.92),point(a,.92),{-L,a,.92},{-L,b,.92});
    }
    auto head=rear?RedLight:Light;
    for(double sign:{-1.,1.}){
        double y=sign*1.65;
        for(int i=0;i<64;i++){
            double lo=.92+(cap-.92)*i/64,hi=lo+(cap-.92)/64;
            V a=point(y,lo),b=point(y,hi);
            auto side=[&](V p,double t){p.x=std::lerp(p.x,-L,t);return p;};
            for(int j=0;j<16;j++){
                double t=j/16.,u=(j+1)/16.;
                auto mat=paint(y,lo);
                double z=lo-s.cabRise();
                bool port=z>2.086 && z<3.28 && j>3 && j<14;
                if(gse||vse)port=(lo>1.87 && lo<3.025 && j<14)||(lo>3.44 && lo<4.11 && j>5 && j<14);
                if(port)mat=j==4||j==13?Seal:Glazing;
                if(rapit && j<3)mat=Paint;
                m.quad(mat,side(a,t),side(b,t),side(b,u),side(a,u));
            }
        }
        auto mount=[&](double d,double z){return point(d*sign,z)+V{.038,0,0};};
        if(rapit){
            for(int k=0;k<4;k++){
                V p=mount(1.154,2.34+k*.181);
                m.tube(Silver,p,p+V{.08,0,0},.098,24);
                m.tube(k==2?RedLight:head,p+V{.081,0,0},p+V{.09,0,0},.071,24);
            }
            for(int k=0;k<21;k++){
                double a=1.49+k*.098;
                V p=mount(1.29,a);
                m.tube(Silver,p,p+V{.026,0,0},.022,9);
            }
        }else if(green){
            // Art-deco grille, twin elevated searchlights and open observation rail.
            for(int i=0;i<5;i++)m.tube(Stripe,mount(.014,1.22+i*.065),mount(1.295,1.22+i*.065),.017);
            for(int i=0;i<19;i++){
                double a=i*pi/38,b=(i+1)*pi/38;
                auto rail=[&](double v,double z){return V{.61*std::cos(v)-.35,sign*1.48*std::sin(v),z};};
                for(double z:{1.57,1.93,2.29})m.tube(Stripe,rail(a,z),rail(b,z),.022);
                if(i%3==0)m.tube(Silver,rail(a,1.47),rail(a,2.29),.019);
            }
            V p=mount(1.24,3.74);
            m.tube(Stripe,p,p+V{.201,0,0},.16,36);
            m.tube(head,p+V{.202,0,0},p+V{.216,0,0},.124,32);
        }else{
            double z=gse||vse?3.199:sky?1.912:orb?1.445:1.67;
            double start=gold?1.139:orb?.98:sky?.68:.89;
            double slope=bird?.43:crystal?.27:spacia?-.19:0.;
            for(int i=0;i<9;i++){
                V a=mount(start+i*.033,z+slope*i/9),b=mount(start+(i+1)*.033,z+slope*(i+1)/9);
                m.tube(Seal,a,b,.083,10);
                m.tube(head,a+V{.072,0,0},b+V{.072,0,0},.037,10);
            }
        }
        double z=gse||vse?3.48:green?3.09:sky?2.47:2.166+s.cabRise();
        V a=mount(.47,z),b=mount(.983,z+.211);
        m.tube(Rubber,a,b,.017,8);
        m.tube(Rubber,b+V{0,0,-.18},b+V{0,0,.21},.014,8);
        m.beam(Iron,{-.23,sign*.24,.657},{-.68,sign*1.27,.733},.49,.45);
        if(gse || vse){
            for(double x=1.6;x<L*.61;x+=1.12){
                m.box(Fabric,{-x,sign*.777,1.62},{.56,.95,.145});
                m.beam(Fabric,{-x-.22,sign*.777,1.56},{-x-.32,sign*.777,2.27},.94,.147);
            }
        }
    }
    m.box(Rubber,{-.21,0,.769},{.84,.51,.28});
    m.box(Alloy,{.218,0,.765},{.168,.42,.236});
}
}
