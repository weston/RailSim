#include "Express.h"
#include "Sonic.h"
#include "Odakyu.h"
#include "Vse.h"
#include "Lse.h"
#include "Shima.h"
#include "Hinotori.h"
#include "Narita.h"
#include "Azusa.h"
#include "Skyliner.h"
#include "Laview.h"
#include "Spacia.h"
#include "Saphir.h"
#include "Shiki.h"
#include "Mizukaze.h"

namespace rail::express {
using enum Series;
double Window::lower(double y)const{
    const double v=std::min(std::abs(y),width);
    const double edge=corner>0.?corner*round(unit(1.-(width-v)/corner)):0.;
    return bottom+lowerCurve*v*v/(width*width)+edge+std::max(0.,v-lowKnee)*lowSlope;
}
double Window::upper(double y)const{
    const double v=std::min(std::abs(y),width);
    const double edge=corner>0.?corner*round(unit(1.-(width-v)/corner)):0.;
    return top+upperCurve*v*v/(width*width)-edge+std::max(0.,v-highKnee)*highSlope;
}
double Hull::roof(double y)const{
    return height-.36+.36*std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
}
V Hull::point(double y,double z,double raise)const{
    const double cheek=std::abs(y);
    const double lip=ease((1.46-z)/.56);
    double x=.0;
    switch(id){
        case WhiteSonic:return sonic::point(s,y,z,raise);
        case E353:
            if(s.azusa())return azusa::point(y,z,raise);
            [[fallthrough]];
        case E259:
            if(s.narita())return narita::point(y,z,raise);
            x=.037*y*y+.526*arc(y,1.008)+.206*ease((cheek-.788)/.785)
                +.34*ease((z-2.986)/1.241)+.394*ease((z-3.05)/1.12)*ease((cheek-.69)/.95)+.083*lip;
            break;
        case Sunrise:
            if(s.seto()){
                const double screen=ease((z-2.709)/1.418);
                x=.051*y*y+.521*arc(y,.843)+.776*screen+
                  .082*screen*ease((cheek-.773)/.77)+.091*lip;
                break;
            }
            x=.063*y*y+.611*arc(y,.876)+.568*ease((z-2.955)/1.408)
                +.198*ease((z-3.13)/1.13)*ease((cheek-.64)/.981)+.067*lip;
            break;
        case Rapit:{
            if(s.kansai()){
                // The glass is carried on a cylindrical brow. The two
                // undercuts meet the sharp prow just below the sill.
                const double prow=.061+.938*cheek+.716*arc(y,1.08);
                const double stem=.129*ease(cheek/.176)*(1.-ease((z-2.113)/.294));
                const double cut=.118*ease((cheek-.067)/.429)*(1.-ease((cheek-1.223)/.396));
                const double waist=ease((z-1.371)/.404)*ease((2.411-z)/.637);
                const double crown=.598+.072*y*y+1.016*arc(y,.287)+.298*ease((z-2.417)/.986);
                const double shoulder=.893*ease((cheek-1.237)/.441);
                const double roll=1.311*round(unit((z-3.129)/.735));
                x=stem+cut*waist+std::lerp(prow+.061*ease((z-1.02)/.926),crown+shoulder+roll,
                    ease((z-1.226-.103*cheek)/(1.172-.103*cheek)));
                break;
            }
            // Raised crest, the two hollowed-out cheeks below the glass
            // and a narrow, full-depth blade below the centre pillar.
            double fin=.181*ease(cheek/.113)*(1.-ease((z-2.369)/1.521));
            double cut=.228*ease((cheek-.389)/.612)*(1.-ease((cheek-1.08)/.481));
            double plate=.881*cheek+.569*arc(y);
            double dome=.113*cheek+1.487*arc(y);
            x=fin+std::lerp(plate,dome,ease((z-1.293)/1.058))+.102*ease((z-1.528)/2.09)
                +cut*ease((z-1.17)/.529)*ease((2.418-z)/.391)+.219*ease((z-2.495)/1.047)
                +.725*round(unit((z-3.281)/.795))+.223*ease((cheek-1.131)/.379);
            break;
        }
        case Skyliner:
            if(s.skyliner())return ae::point(y,z,raise);
            x=.153*cheek+.083*y*y+.706*arc(y,1.24)+.491*length*ease((z-1.316)/2.751)
                +.844*ease((cheek-.972)/.678)*ease((z-.951)/1.687)+.033*lip;
            break;
        case Saphir:
            if(s.saphir())return izu::point(y,z,raise);
            x=.079*y*y+.536*arc(y,1.091)+.337*length*ease((z-1.294)/2.931)
                +.289*ease((cheek-1.084)/.561)+.148*lip;
            break;
        case Laview:{
            if(s.laview())return laview::point(y,z,raise);
            const double d=(z-2.348)/1.499;
            x=1.677*(1.-std::sqrt(std::max(0.,1.-d*d))*(1.-arc(y)));
            break;
        }
        case GSE:
            if(s.gse())return odakyu::point(y,z,raise);
            x=.191*lip+.079*y*y+.462*arc(y,1.135)+.282*ease((z-1.782)/1.723)
                +.346*length*ease((z-3.014)/1.582)+.539*arc(y)*ease((z-3.176)/1.239);
            break;
        case LSE:
            if(s.lse())return lse::point(y,z,raise);
            [[fallthrough]];
        case VSE:
            if(s.vse())return vse::point(y,z,raise);
            x=.149*lip+1.098*arc(y)+.598*ease((z-1.326)/2.326)
                +.375*length*ease((z-2.621)/2.157)+.166*cheek*ease((2.-z)/1.11);
            break;
        case Hinotori:
            if(s.hinotori())return hino::point(y,z,raise);
            x=.286*lip+.107*y*y+.735*arc(y,1.179)+.447*length*ease((z-1.546)/2.879)
                +.243*ease((cheek-1.186)/.469)*ease((z-1.446)/2.427);
            break;
        case Shimakaze:
            if(s.shima())return shima::point(y,z,raise);
            // A pair of folded cheeks meet a shallow central bay.
            x=.029*cheek+.649*std::max(0.,cheek-.659)+.095*arc(y,1.491)
                +.093*std::max(z-1.,0.)+.149*length*ease((z-1.631)/2.587)+.116*lip;
            break;
        case Spacia:
            if(s.spacia())return spx::point(y,z,raise);
            x=.026*y*y+.551*arc(y,1.215)+.499*length*ease((z-1.237)/2.948)+.024*lip;
            break;
        case ShikiShima:
            if(s.shiki())return shiki::point(y,z,raise);
            x=.031*y*y+.349*arc(y,1.32)+.104*length*ease((z-1.511)/2.763)
                +.057*lip+.318*ease((z-3.474)/.564);
            break;
        case Mizukaze:
            if(s.mizukaze())return mizu::point(y,z,raise);
            x=.184*lip+.829*arc(y)+.138*ease((z-1.69)/1.076)
                +.413*length*ease((z-2.702)/1.792)+.126*y*y;
            break;
        default:x=.075*y*y+.419*arc(y,1.29)+.061*lip;break;
    }
    // A radiused transition to the horizontal roof, matched to the sixth
    // power cross-section of the saloon rather than a flat top patch.
    x+=.196*round(unit(1.-(roof(y)-z)/.229));
    if(s.scenic() && !s.kansai() && length<3.81)x*=std::lerp(.591,1.,unit((length-2.5)/1.31));
    return {-std::min(x,length-.101)+raise,y,z};
}
V Hull::normal(double y,double z)const{
    if(std::abs(y)>1.6499)return {0.,y>0?1.:-1.,0.};
    const auto r=point(y+.0001,z)-point(y-.0001,z);
    const auto t=point(y,z+.0001)-point(y,z-.0001);
    return r.cross(t).unit();
}
void Hull::sheet(Model& m,Surface mat,double a,double b,double z,double h,double lift)const{
    if(b<a)std::swap(a,b);
    m.smooth(mat,point(a,z,lift),point(b,z,lift),point(b,h,lift),point(a,h,lift),
        normal(a,z),normal(b,z),normal(b,h),normal(a,h));
}
void Hull::oval(Model& m,Surface mat,double y,double z,double w,double h,double exponent,double lift,double pitch,double skew)const{
    if(mat==Light || mat==RedLight)m.lamps.push_back({point(y,z,lift),.5*std::sqrt(w*h),normal(y,z)});
    // A concentric stamp projects a curved escutcheon without the long
    // chords of a single triangle fan crossing back through the body.
    const int count=32;
    const int rings=std::clamp(int(5*std::max(w,h)),1,6);
    auto at=[&](int j,int k){
        double a=j*(2*pi/count),v=bend(std::sin(a),exponent)*k/rings;
        double u=bend(std::cos(a),exponent)*k/rings;
        return point(y+.5*w*u+skew*v,z+.5*h*v+pitch*u,lift);
    };
    for(int i=0;i<count;i++){
        m.triangle(mat,point(y,z,lift),at(i,1),at(i+1,1));
        for(int k=1;k<rings;k++)m.quad(mat,at(i,k),at(i,k+1),at(i+1,k+1),at(i+1,k));
    }
}
void Hull::line(Model& m,Surface mat,double y0,double z0,double y1,double z1,double radius,double lift,int n)const{
    // Sweep one continuous bead. Shared corner normals hold a highlight
    // around the bend and there are no hidden end caps at every joint.
    auto p=[&](double t){return point(std::lerp(y0,y1,t),std::lerp(z0,z1,t),lift);};
    const V cross=V{0.,z1-z0,y0-y1}.unit();
    auto ring=[&](double t){
        V along=p(std::min(1.,t+.001))-p(std::max(0.,t-.001));
        V out=cross.cross(along).unit();
        std::array<V,6> r;
        for(int i=0;i<6;i++)r[i]=cross*std::cos(i*pi/3.)+out*std::sin(i*pi/3.);
        return r;
    };
    auto a=ring(0.);
    V from=p(0.);
    for(int i=1;i<=n;i++){
        double t=double(i)/n;
        auto b=ring(t);
        V to=p(t);
        for(int k=0;k<6;k++){
            int j=(k+1)%6;
            V p0=from+a[k]*radius,p1=to+b[k]*radius,p2=to+b[j]*radius,p3=from+a[j]*radius;
            m.smooth(mat,p0,p1,p2,p3,a[k],b[k],b[j],a[j]);
            if(i==1)m.triangle(mat,from,p0,p3);
            if(i==n)m.triangle(mat,to,p2,p1);
        }
        from=to;
        a=b;
    }
}
void Hull::projector(Model& m,double y,double z,double r,Surface lens,double raise,Surface bezel)const{
    // Nested retaining ring, bevel and inset projector lens.
    if(lens==Light || lens==RedLight)m.lamps.push_back({point(y,z,raise+r*.176),r*.907,normal(y,z)});
    auto ring=[&](int j,double k,double d){
        double a=j*pi/12.;
        const double width=id==Rapit?.618:1.;
        return point(y+width*k*r*std::cos(a),z+k*r*std::sin(a),raise+r*d);
    };
    for(int i=0;i<24;i++){
        auto band=[&](Surface mat,double k,double a,double l,double b){
            m.quad(mat,ring(i,k,a),ring(i+1,k,a),ring(i+1,l,b),ring(i,l,b));
        };
        band(Seal,1.36,-.44,1.31,.17);
        band(bezel,1.31,.17,1.116,.291);
        band(Rubber,1.116,.291,.939,.066);
        band(lens,.939,.066,.72,.115);
        m.triangle(lens,ring(i,.72,.115),ring(i+1,.72,.115),point(y,z,raise+r*.176));
    }
}
void Hull::mask(Model& m,double width,double z,double top,double rise,double throat,Surface color)const{
    auto at=[&](int i,int j){
        double a=i/12.,b=j/16.;
        return point(a*std::lerp(throat,width,b),std::lerp(z+rise*a*a,top,b),color==Seal?.037:.012);
    };
    for(int j=0;j<16;j++)for(int i=-12;i<12;i++){
        auto a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
        auto n=[&](V v){return normal(v.y,v.z);};
        m.smooth(color,a,b,c,d,n(a),n(b),n(c),n(d));
    }
}
void Hull::pilot(Model& m,double gap,Surface color,double sweep,double base,double inset)const{
    for(int k:{-1,1}){
        auto section=[&](double t,double v,double depth){
            double u=std::sin(t*pi/2.);
            double w=(1.641-.103*(1.-v)*(1.-v));
            double y=std::lerp(gap>0.?gap+(1.-v)*.054:0.,w,u);
            const double x=inset+sweep*(1.-std::cos(t*pi/2.))+.162*(1.-v)*(1.-v);
            return V{-x-depth,k*y,std::lerp(base+.081*u*u,.961,v)};
        };
        for(int i=0;i<18;i++){
            auto a=[&](double v,double d=0.){return section(i/18.,v,d);};
            auto b=[&](double v,double d=0.){return section((i+1)/18.,v,d);};
            for(int j=0;j<7;j++){
                double z=j/7.,t=(j+1)/7.;
                m.quad(j==6?Rubber:color,a(z),b(z),b(t),a(t));
            }
            m.quad(Iron,a(0),b(0),b(0,.362),a(0,.362));
            if(i==0 && gap>0.)m.quad(Iron,a(0),a(1),a(1,.342),a(0,.362));
            if(i==17)m.quad(color,b(0),b(1),b(1,.384),b(0,.321));
            if(id==Shimakaze && i>=2 && i<10){
                V d{.009,0,0},e{.024,0,0};
                m.quad(Seal,a(.579)+d,b(.579)+d,b(.842)+d,a(.842)+d);
                if(i>=3 && i<8)m.quad(Carmine,a(.648)+e,b(.648)+e,b(.728)+e,a(.728)+e);
            }
        }
        m.box(Shadow,{-.586,k*.476,.654},{.169,.415,.58});
    }
}

void Hull::shell(Model& m,Window front,Surface skin,Surface roofMat,Window lower)const{
    // Shared stations across adjacent bands keep the glass and metal
    // watertight. The values at the edges cluster around the corner radii.
    std::vector<double> stations;
    for(int i=0;i<=26;i++)stations.push_back(1.65*std::sin(pi*i/52.));
    if(id==Shimakaze)stations.push_back(.659);
    if(s.kansai())for(double u:{.047,.098,.161,1.224,1.239,1.263,1.312,1.373,1.412,1.441})stations.push_back(u);
    for(auto window:{front,lower}){
        if(window.width==0.)continue;
        stations.push_back(window.width);
        for(double knee:{window.lowKnee,window.highKnee})if(knee>0.)stations.push_back(knee);
        if(window.post>0.)stations.push_back(window.post);
        if(window.corner>0.)for(double a:{0.,.472,.793,.949})
            stations.push_back(window.width-window.corner*(1.-a));
    }
    std::sort(stations.begin(),stations.end());
    auto end=std::unique(stations.begin(),stations.end(),[](double a,double b){return b-a<.0001;});
    for(int k:{-1,1}){
        for(auto it=stations.begin()+1;it<end;it++){
            const double a=k*it[-1],b=k*it[0];
            auto band=[&](Surface mat,double lo,double hi,double start,double finish,int n,bool crown=false){
                auto z=[&](double v,double w,int j){
                    double t=double(j)/n;
                    if(crown)t=1.-(1.-t)*(1.-t);
                    return std::lerp(v,w,t);
                };
                auto left=[&](int j){return z(lo,hi,j);};
                auto right=[&](int j){return z(start,finish,j);};
                V p=point(a,lo),q=point(b,start);
                V n0=normal(a,lo),n1=normal(b,start);
                for(int i=1;i<=n;i++){
                    V s0=point(a,left(i)),s1=point(b,right(i));
                    V u=normal(a,left(i)),v=normal(b,right(i));
                    if(k>0)m.smooth(mat,p,q,s1,s0,n0,n1,v,u);
                    else m.smooth(mat,q,p,s0,s1,n1,n0,u,v);
                    p=s0;q=s1;n0=u;n1=v;
                }
            };
            double start=.92,finish=.92;
            for(auto window:{lower,front}){
                if(window.width==0.)continue;
                double low=window.lower(a),high=std::min(window.upper(a),roof(a)-.061);
                double lowB=window.lower(b),highB=std::min(window.upper(b),roof(b)-.061);
                bool quarter=s.kansai() && std::abs(a)>=1.2239 && std::abs(b)<=1.4411;
                if(quarter){
                    auto edge=[](double y){
                        const double t=unit(std::abs(std::abs(y)-1.338)/.114);
                        return .398*std::sqrt(std::max(0.,1.-t*t*t));
                    };
                    low=2.848-edge(a);high=2.848+edge(a);
                    lowB=2.848-edge(b);highB=2.848+edge(b);
                }
                band(skin,start,low,finish,lowB,start<1.?13:8);
                bool glass=quarter || std::abs(b)<=window.width+.0001;
                Surface mat=!glass?skin:std::abs(a)<window.post?Seal:Glazing;
                band(mat,low,high,lowB,highB,12);
                if(glass){
                    for(bool top:{false,true}){
                        V p=point(a,top?high:low),q=point(b,top?highB:lowB);
                        V e{0,0,.029},d{.017,0,0};
                        m.quad(Seal,p-e+d,q-e+d,q+e+d,p+e+d);
                        m.quad(Seal,p-e-d,q-e-d,q+e-d,p+e-d);
                        for(V v:{e,e*(-1.)})m.quad(Seal,p+v-d,q+v-d,q+v+d,p+v+d);
                    }
                    if(std::abs(std::abs(b)-window.width)<.0001)
                        line(m,Seal,b,lowB-.018,b,highB+.018,.034,.003,9);
                }
                start=high;finish=highB;
            }
            Surface cap=id==Shimakaze?Paint:id==ShikiShima?Seal:skin;
            band(cap,start,roof(a),finish,roof(b),9,true);
            V p=point(a,roof(a)),q=point(b,roof(b));
            auto n=[&](double y){
                return V{0,.66*std::pow(y/1.65,5),(roof(y)-height+.36)/.36}.unit();
            };
            if(k<0)std::swap(p,q);
            m.smooth(roofMat,p,q,{-length,q.y,q.z},{-length,p.y,p.z},n(p.y),n(q.y),n(q.y),n(p.y));
            m.quad(Iron,point(q.y,.92),point(p.y,.92),{-length,p.y,.92},{-length,q.y,.92});
        }
        // Continue the cab across the quarter light, tapering the lower
        // edge to meet the passenger compartment without a square step.
        auto side=[&](double t,double z){
            V p=point(1.65*k,z);
            p.x=std::lerp(p.x,-length,t);
            return p;
        };
        auto plate=[&](Surface mat,V a,V b,V c,V d){
            if(k<0)m.quad(mat,a,b,c,d);else m.quad(mat,d,c,b,a);
        };
        auto endGlass=[&](Window w,double colorStart){
            const double z=id==Spacia?2.103:id==Shimakaze?1.984:w.lower(1.65);
            const double h=id==Spacia?3.297:std::min(w.upper(1.65),roof(1.65)-.061);
            double rise=std::min(.23,(h-z)*.38);
            double a=.064,b=.812;
            if(id==E259 || id==Sunrise){a=.043;b=.755;}
            if(s.seto()){a=.078;b=.929;rise=.092;}
            if(s.loft()){a=.026;b=.941;}
            if(id==Spacia){a=.045;b=.911;rise=.018;}
            if(id==Mizukaze || id==ShikiShima){a=.04;b=.901;rise=.042;}
            if(id==Shimakaze){a=.045;b=.866;rise=.019;}
            for(int j=0;j<4;j++){
                double t=j==0?0.:j==1?a:j==2?(a+b)/2:b;
                double u=j==0?a:j==1?(a+b)/2:j==2?b:1.;
                auto sill=[&](double v){return z-rise*unit((v-a)/(b-a));};
                for(int i=0;i<12;i++){
                    double x=std::lerp(colorStart,sill(t),i/12.),y=std::lerp(colorStart,sill(t),(i+1)/12.);
                    double r=std::lerp(colorStart,sill(u),i/12.),s=std::lerp(colorStart,sill(u),(i+1)/12.);
                    plate(skin,side(t,x),side(t,y),side(u,s),side(u,r));
                }
                bool pane=!s.kansai() && (j==1||j==2);
                for(int i=0;i<8;i++){
                    auto q=[&](double v,int step){return side(v,std::lerp(sill(v),h,step/8.));};
                    Surface end=id==Shimakaze?Paint:id==Hinotori?Seal:skin;
                    plate(pane?Glazing:end,q(t,i),q(t,i+1),q(u,i+1),q(u,i));
                    if(j==1 && pane)for(double v:{a,b})m.beam(Seal,q(v,i),q(v,i+1),.035,.054);
                }
                if(pane){
                    m.beam(Seal,side(t,sill(t)),side(u,sill(u)),.038,.052);
                    m.beam(Seal,side(t,h),side(u,h),.035,.046);
                }
            }
            return h;
        };
        double low=lower.width?endGlass(lower,.92):.92;
        low=endGlass(front,low);
        for(int i=0;i<9;i++){
            double a=std::lerp(low,roof(1.65),i/9.),b=std::lerp(low,roof(1.65),(i+1)/9.);
            plate(id==Shimakaze?Paint:id==Hinotori?Seal:skin,side(0,a),side(0,b),side(1,b),side(1,a));
        }
    }
}
void Hull::visor(Model& m,Window wind,Surface lining)const{
    // Fit the cover behind the top edge, leaving a clear line of sight
    // over the dashboard even at the shortest available nose length.
    double width=std::min(wind.width+.035,1.308);
    const double header=std::min(wind.top,roof(width)-.151);
    double x=std::max(-length+.168,point(width,header+.111).x-.24);
    m.box(lining,{x,0,header+.014},{.193,2*width,.21});
    m.box(Seal,{x-.076,0,header-.093},{.085,width*2,.033});
    m.tube(Iron,{x-.113,-width,header-.046},{x-.113,width,header-.046},.027,8);
    double top=roof(width)-.062;
    if(top>header+.11){
        double back=std::max(-length+.133,std::min(x,point(width,top).x-.16));
        m.box(lining,{back,0,(top+header+.11)*.5},{.121,2*width,top-header-.11});
        m.box(lining,{(x+back)*.5,0,header+.114},{x-back+.077,2*width,.048});
    }
    for(int k:{-1,1}){
        m.box(Iron,{x-.061,k*(width-.029),header+.005},{.121,.055,.182});
        m.box(Rubber,{x-.109,k*width*.5,header+.009},{.054,width-.073,.081});
        m.box(Alloy,{x-.141,k*width*.5,header-.028},{.021,.116,.018});
    }
}
}

namespace rail {
WiperSweep expressGlass(const Spec& s){
    switch(s.series){
        case Series::WhiteSonic:return {2.24,3.084,.395,true,.423};
        case Series::E353:if(s.azusa())return {3.267,3.886,.446,true,.519};
                           [[fallthrough]];
        case Series::E259:return s.narita()?WiperSweep{3.176,3.871,.386,true,.483}:WiperSweep{3.146,3.863,.369,true,.466};
        case Series::Sunrise:return s.seto()?WiperSweep{3.027,3.653,.451,true,.622}
                                           :WiperSweep{3.186,3.902,.475,true,.643};
        case Series::Rapit:return s.kansai()?WiperSweep{2.468,3.244,.466,true,.636}
                                               :WiperSweep{2.566,3.384,.449,true,.604};
        case Series::Skyliner:return s.skyliner()?WiperSweep{2.468,3.204,.535,true,.685}:WiperSweep{2.495,3.368,.461,true,.619};
        case Series::Saphir:return s.saphir()?WiperSweep{1.975,3.28,.528,true,.614,true}:WiperSweep{2.482,3.662,.49,true,.632};
        case Series::Laview:return s.laview()?WiperSweep{1.996,2.934,.387,true,.534,true}:WiperSweep{2.161,3.221,.451,true,.627};
        case Series::GSE:return s.gse()?WiperSweep{3.608,3.872,.952,false}
                                             :WiperSweep{3.597,4.194,1.064,false};
        case Series::LSE:if(s.lse())return {3.408,3.786,.867,false};
                         [[fallthrough]];
        case Series::VSE:return s.vse()?WiperSweep{3.491,3.832,.861,false}
                                     :WiperSweep{3.586,4.084,.889,false};
        case Series::Hinotori:return s.hinotori()?WiperSweep{2.069,3.273,.636,false}:WiperSweep{2.312,3.075,.86,false};
        case Series::Shimakaze:return s.shima()?WiperSweep{1.891,3.023,.492,false}:WiperSweep{2.024,3.227,.512,false};
        case Series::Spacia:return s.spacia()?WiperSweep{2.207,3.185,.851,false}:WiperSweep{2.121,3.334,.702,false};
        case Series::ShikiShima:
            if(s.shiki())return {2.105,3.319,.522,true,.604};
            return {2.532,3.442,.432,true,.564};
        case Series::Mizukaze:
            if(s.mizukaze())return {3.467,3.898,.473,true,.531};
            return {3.234,3.938,.988,false};
        default:return {};
    }
}
void expressFront(Model& m,const Spec& s,bool rear){
    express::Hull h(s);
    if(s.series==Series::WhiteSonic)sonic::cab(m,s,rear);
    else if(s.azusa())azusa::cab(m,s,rear);
    else if(s.narita())narita::cab(m,s,rear);
    else if(s.skyliner())ae::cab(m,s,rear);
    else if(s.laview())laview::cab(m,s,rear);
    else if(s.mizukaze())mizu::cab(m,s,rear);
    else if(s.shiki())shiki::cab(m,s,rear);
    else if(s.saphir())izu::cab(m,s,rear);
    else if(s.spacia())spx::cab(m,s,rear);
    else if(s.shima())shima::cab(m,s,rear);
    else if(s.hinotori())hino::cab(m,s,rear);
    else if(s.gse())odakyu::cab(m,s,rear);
    else if(s.lse())lse::cab(m,s,rear);
    else if(s.vse())vse::cab(m,s,rear);
    else if(s.series==Series::Sunrise || s.series==Series::E353 || s.series==Series::E259)express::highCab(m,h,rear);
    else if(s.loft())express::romancecar(m,h,rear);
    else if(s.series==Series::Hinotori || s.series==Series::Shimakaze || s.series==Series::Spacia)
        express::faceted(m,h,rear);
    else if(s.series==Series::Mizukaze || s.series==Series::ShikiShima)express::cruiseTrain(m,h,rear);
    else express::limitedExpress(m,h,rear);
}
}
