#include "CabDetail.h"

namespace rail {
namespace {
double ease(double x){
    x=std::clamp(x,0.,1.);
    return x*x*(3.-2.*x);
}
double arc(double x){return std::sqrt(std::max(0.,1.-x*x));}

// Dimensions in metres on the nominal front. The shell starts at the
// circular joint of the removable cover. Cross sections open onto the
// plough below it and turn into four flat cab panes above the shoulders.
struct Cab {
    const bool snow;
    const double length,scale,radius,height,rim,foot,head,roof;
    explicit Cab(const Spec& s):snow(s.series==Series::Bullet200),
        length(s.type().noseCm*.01),scale(s.nose()/length),
        radius(snow?.731:.803),height(snow?1.832:1.872),rim(snow?.356:.395),
        foot(snow?3.383:3.089),head(snow?4.076:3.815),roof(s.roof()){}
    double width(double x)const{
        const double run=snow?2.668:2.723;
        return 1.65-(1.65-radius)*std::pow(std::max(0.,1.-(x-rim)/run),snow?2.14:2.319);
    }
    double sill(double x)const{
        return std::lerp(height-radius,1.27,ease((x-1.749)/2.761));
    }
    double crown(double d)const{
        auto hood=[&](double x){
            return height+radius+.171*(1.-std::exp(-4.1*(x-rim)))+
                (snow?.169:.086)*(x-rim)/(foot-rim);
        };
        if(d<=foot)return hood(d);
        const double lip=snow?3.536:3.604;
        if(d<=head)return std::lerp(hood(foot),lip,(d-foot)/(head-foot));
        return lip+(roof-lip)*arc(1.-std::min(1.,(d-head)/1.035));
    }
    double drop(double d)const{
        // Broad, rounded forehead above the lamps. The two shoulders
        // flatten where the leading edge of the front glazing lands.
        return radius+.204*ease((d-rim)/.587)-
               (radius-.145)*ease((d-.869)/(foot-.869))+.011*ease((d-head)/.672);
    }
    double power(double d)const{return 2.+4.*ease((d-rim)/(foot-rim));}
    double sweepBack()const{return snow?.284:.429;}
    V deck(double d,double u)const{
        const double a=std::abs(u);
        const double cab=ease((d-1.414)/(foot-1.414))*(1.-ease((d-head)/(length-head)));
        const double setback=d<head?1.:std::max(0.,(length-d)/(length-head));
        const double corner=sweepBack()*a+(snow?.927:.826)*ease((a-.749)/.251);
        const double x=d+corner*setback*ease((d-1.49)/(foot-1.49));
        const double rounded=1.-std::sqrt(std::max(0.,1.-std::pow(a,power(d))));
        const double form=std::lerp(rounded,.57*a+.43*rounded,cab);
        return {-x*scale,u*width(x),crown(d)-drop(d)*form};
    }
    double base(double x)const{
        return width(x)*arc(1.-std::min(1.,(x-rim)/.931));
    }
    V cheek(V edge,double a)const{
        const double x=-edge.x/scale;
        double y=std::lerp(base(x),std::abs(edge.y),std::sin(a));
        return {edge.x,std::copysign(y,edge.y),std::lerp(edge.z,sill(x),std::cos(a))};
    }
    // Invert the first few hull sections at the sockets. Their vertical
    // ovals wrap back around the cheeks instead of pointing sideways.
    V surface(double y,double z,double gap=0.)const{
        double lo=rim,hi=2.278;
        for(int i=0;i<16;i++){
            const double d=(lo+hi)*.5;
            const double h=crown(d),w=width(d),side=h-drop(d);
            double span;
            if(z>=side)span=w*std::pow(std::max(0.,1.-std::pow((z-side)/(h-side),2)),1./power(d));
            else span=std::lerp(base(d),w,arc((side-z)/(side-sill(d))));
            if(span<std::abs(y))lo=d;else hi=d;
        }
        return {gap-scale*.5*(lo+hi),y,z};
    }
    V screen(double d,double y,double gap)const{
        return deck(d,y/1.65)+V{gap*.742,0,gap*.735};
    }
    V cover(double angle,double u,double gap=0.)const{
        const double sag=rim+.039,r=radius*u;
        const double globe=(radius*radius+sag*sag)/(2.*sag);
        const double x=std::sqrt(globe*globe-r*r)-globe+.039;
        return {x*scale+gap,r*std::cos(angle),height+r*std::sin(angle)};
    }
};

// Keep the same vertex spacing as coachRim at the bulkhead, adding
// two intermediate longitudes for the cab corners.
constexpr int divisions=24;
constexpr double edgeAngle=1.3675;
struct Row {
    V roof[divisions+2],side[11];
};
Row section(const Cab& c,int k,double d){
    Row r;
    for(int j=0;j<=divisions+1;j++){
        double a=j==21?edgeAngle:(j>21?j-1:j)*pi/(2.*divisions);
        r.roof[j]=c.deck(d,k*std::sin(a));
    }
    for(int j=0;j<=10;j++)r.side[j]=c.cheek(r.roof[divisions+1],j*pi/20.);
    return r;
}
void shell(Model& m,const Cab& c,int k){
    for(int patch=0;patch<3;patch++){
        const double from=patch==0?c.rim:patch==1?c.foot:c.head;
        const double to=patch==0?c.foot:patch==1?c.head:c.length;
        const int n=patch==0?38:patch==1?7:16;
        Row last{},previous{};
        for(int i=0;i<=n;i++){
            double t=double(i)/n;
            const double d=std::lerp(from,to,patch==1?t:t*t);
            const Row row=section(c,k,d),front=section(c,k,std::max(from,d-.0001)),
                      back=section(c,k,std::min(to,d+.0001));
            Row normal{};
            auto strip=[&](auto member,int count,bool top){
                for(int j=0;j<=count;j++){
                    V along=(back.*member)[j]-(front.*member)[j];
                    V across=(row.*member)[std::min(count,j+1)]-(row.*member)[std::max(0,j-1)];
                    V perpendicular=across.cross(along).unit()*k*(top?1.:-1.);
                    if(top && !j && patch!=1)perpendicular=V{along.z,0,-along.x}.unit();
                    if(j==count)perpendicular=V{along.y*k,-along.x*k,0}.unit();
                    (normal.*member)[j]=perpendicular;
                    if(!i || !j)continue;
                    int a=j-1,b=j;
                    if(top==(k>0))std::swap(a,b);
                    const Surface finish=top && patch==1 && j<=21?Glazing:Body;
                    m.smooth(finish,(last.*member)[a],(row.*member)[a],(row.*member)[b],(last.*member)[b],
                        (previous.*member)[a],(normal.*member)[a],(normal.*member)[b],(previous.*member)[b]);
                }
            };
            strip(&Row::roof,divisions+1,true);
            strip(&Row::side,10,false);
            previous=normal;
            last=row;
        }
    }
}

// Make the socket, joint and six small lugs follow the dome. The two
// vertical lights in each recess sit at different depths on the face.
void couplingCover(Model& m,const Cab& c,Doors* leaves){
    auto normal=[&](V p){
        const double s=c.rim+.039;
        const double r=(s*s+c.radius*c.radius)/(2.*s);
        return V{(p.x/c.scale+r-.039)/c.scale,p.y,p.z-c.height}.unit();
    };
    auto strip=[&](Surface mat,double a,double b,double r,double s,double f,double g){
        V v=c.cover(a,r,f),w=c.cover(a,s,g),p=c.cover(b,s,g),q=c.cover(b,r,f);
        Model& leaf=leaves?(*leaves)[v.y+w.y+p.y+q.y<0?0:1]:m;
        leaf.smooth(mat,v,w,p,q,normal(v),normal(w),normal(p),normal(q));
    };
    constexpr int segments=96;
    for(int j=0;j<segments;j++){
        double a=2*pi*j/segments,b=2*pi*(j+1)/segments;
        for(int i=0;i<12;i++)
            strip(Body,a,b,.984*i/12.,.984*(i+1)/12.,.005,.005);
        strip(Alloy,a,b,.984,.991,.005,.003);
        strip(Iron,a,b,.991,1.003,.003,.001);
        if(leaves){
            auto port=[&](double t,double f){return c.cover(t,1.)-V{f,0,0};};
            m.quad(Seal,port(a,.005),port(b,.005),port(b,1.37),port(a,1.37));
            m.quad(Iron,c.cover(a,1.022),c.cover(b,1.022),port(b,.005),port(a,.005));
        }
    }
    for(int side:{-1,1}){
        Model& leaf=leaves?(*leaves)[side<0?0:1]:m;
        if(leaves)for(int i=-16;i<16;i++){
            auto edge=[&](int j){return c.cover(pi*.5,j/16.,.006)+V{0,side*.003,0};};
            leaf.beam(Iron,edge(i),edge(i+1),.007,.007);
        }
        for(double t:{-.258,.258}){
            double a=side>0?t:pi-t;
            auto p=c.cover(a,.859,.004),q=c.cover(a,.965,.006);
            leaf.beam(Body,p,q,.068,.049);
            leaf.tube(Body,p,p+normal(p)*.019,.024,10);
        }
        auto p=c.cover(side>0?0.:pi,.946);
        V n=normal(p);
        leaf.tube(Silver,p,p+n*.016,.039,12);
        leaf.tube(Iron,p+n*.016,p+n*.021,.024,10);
    }
}
void headlamps(Model& m,const Cab& c,int k,bool rear){
    const double y=k*(c.snow?1.045:1.054),z=c.height-(c.snow?.102:.029);
    const double width=c.snow?.148:.139,height=c.snow?.233:.224;
    const double gap=.093;
    // Broad metal outer rim, dark rubber joint, deeply set reflectors.
    auto point=[&](double r,double a,double depth){
        return c.surface(y+r*width*std::cos(a),z+r*height*std::sin(a),depth);
    };
    for(int j=0;j<44;j++){
        double a=j*pi/22.,b=(j+1)*pi/22.;
        auto ring=[&](Surface mat,double r,double s,double f,double g){
            m.quad(mat,point(r,a,f),point(r,b,f),point(s,b,g),point(s,a,g));
        };
        ring(Silver,1.079,1.021,.008,.029);
        ring(Iron,1.021,.969,.029,.033);
        ring(Seal,.969,.94,.033,.014);
        for(int i=0;i<4;i++){
            double r=.94*i/4.;
            ring(c.snow?Iron:Rubber,r+.235,r,.014,.014);
        }
    }
    for(int sign:{-1,1}){
        // The reflector sits substantially deeper on the inside edge.
        // Keep its aperture circular in the tilted plane of its socket.
        auto pane=[&](double h,double v,double f){
            return c.surface(y+.756*h,z+gap*sign+v,f+h*k*.247);
        };
        auto face=[&](int i,double radius,double f){
            return pane(radius*std::cos(i*pi/14.),radius*std::sin(i*pi/14.),f);
        };
        V center=face(0,0.,.078);
        V n=(face(0,.04,.078)-face(14,.04,.078)).cross(face(7,.04,.078)-face(21,.04,.078)).unit();
        m.lamps.push_back({center,.078,n});
        for(int i=0;i<28;i++){
            m.quad(i<14?Iron:Silver,face(i,.104,.024),face(i+1,.104,.024),
                   face(i+1,.091,.048),face(i,.091,.048));
            m.quad(rear?Carmine:Bronze,face(i,.091,.048),face(i+1,.091,.048),
                   face(i+1,.069,.057),face(i,.069,.057));
            m.triangle(rear?RedLight:Light,face(i,.069,.057),face(i+1,.069,.057),center);
        }
        for(int flute:{-1,1}){
            const double h=flute*.042,v=std::sqrt(.069*.069-h*h);
            m.beam(rear?Carmine:Bronze,pane(h,-v,.072),pane(h,v,.072),.003,.003);
        }
    }
    if(c.snow){
        for(int column=0;column<2;column++){
            for(int j=0;j<4;j++){
                const double z0=z-.436+.027*j;
                double a=k*(1.19+.102*column);
                m.beam(Alloy,c.surface(a,z0,.016),c.surface(a+k*.09,z0,.016),.023,.011);
            }
        }
    }
}

void windows(Model& m,const Cab& c,int k){
    const double outer=std::sin(edgeAngle);
    // Separate angled windshields meet at the centre post. The early
    // Hikari has an extra divider behind the swept quarter light.
    auto trim=[&](double d,double a,double f=.015){
        return c.deck(d,k*a)+V{f,k*f*a,f};
    };
    for(double d:{c.foot,c.head}){
        const int n=32;
        auto along=[&](double u){return trim(d,std::sin(edgeAngle*u/n));};
        for(int i=0;i<n;i++){
            V a=along(i),b=along(i+1);
            m.beam(Seal,a,b,.058,.042);
            m.beam(Silver,a+V{.014,0,.016},b+V{.014,0,.016},.044,.035);
        }
    }
    auto upright=[&](double a,double b,double width){
        for(int i=0;i<6;i++){
            auto p=[&](int j,double gap){return trim(std::lerp(c.foot,c.head,j/6.),std::lerp(a,b,j/6.),gap);};
            m.beam(Seal,p(i,.006),p(i+1,.006),width+.025,.061);
            m.beam(Alloy,p(i,.028),p(i+1,.028),width,.052);
        }
    };
    if(k>0)upright(0.,0.,.068);
    upright(.753,.712,.043);
    if(!c.snow)upright(.868,.852,.036);
    upright(outer,outer,.068);
    // Access panel following the rolled crown above the coupling.
    auto point=[&](double u,double v){
        return c.deck(c.rim+.208+.843*u+.053*v*v,k*(.452+.038*u)*v)+V{.004,0,.006};
    };
    if(!c.snow){
        for(int j=0;j<18;j++){
            double u=j/18.,v=(j+1)/18.;
            for(double d:{0.,1.})m.beam(Alloy,point(d,u),point(d,v),.009,.008);
            m.beam(Alloy,point(u,1.),point(v,1.),.008,.008);
            if(j%4==1){
                const V p=point(u,.938);
                m.tube(Iron,p,p+V{.001,0,.005},.009,6);
            }
        }
    }
    // The window stripe narrows into a rounded return ahead of the
    // driver's side door. Follow the lower edge of the quarter glass.
    auto livery=[&](double t,bool upper){
        const double lead=c.snow?3.347:3.307;
        const double x=std::lerp(lead,c.length,t*t);
        const double flare=arc(1.-t*t);
        double z=upper?2.338+.177*flare+.805*ease((t*t-.461)/.539):2.338-.30*arc(1.-std::min(t*t*2.6,1.));
        return V{-c.scale*x,k*1.653,z};
    };
    for(int i=0;i<24;i++){
        double a=i/24.,b=(i+1)/24.;
        if(k<0)std::swap(a,b);
        m.quad(Paint,livery(a,false),livery(b,false),livery(b,true),livery(a,true));
    }
    // Glare shield below the two screens. From the driver's eye it
    // closes the space between the analogue desk and the bonnet.
    for(int i=0;i<12;i++){
        auto edge=[&](int j){return trim(c.foot,j*.061,-.014);};
        auto dash=[&](int j){return V{-c.length*c.scale+1.161,k*j*.094,2.742};};
        m.quad(Console,dash(i),dash(i+1),edge(i+1),edge(i));
    }
    // Grab loops above the front panes for windscreen cleaning.
    auto rail=[&](double y){
        return c.deck(c.head+.038,k*y)+V{.022,0,.043};
    };
    for(double a:{.283,.352})m.tube(Silver,c.deck(c.head+.038,k*a),rail(a),.009,8);
    m.tube(Silver,rail(.283),rail(.352),.009,8);
}

// Steel pilot and the snow-country variant. The latter has two separate
// blades, a low rail scraper and a curved wing which carries snow out to
// either side. The skirt returns under the first axle, so the real wheel
// opening can be cut through it in the same pass as the coach.
void plough(Model& m,const Cab& c,int k){
    auto face=[&](double x,double t){
        double y=c.base(x);
        double end=ease((x-c.rim-.743)/2.824);
        double depth=std::lerp(c.snow?.404:.24,.061,end);
        double radius=t*pi*.5;
        double u=std::lerp(t,arc(std::pow(std::cos(radius),3)),end);
        double foot=c.snow?.138:.186;
        double z=c.sill(x)-std::lerp(c.sill(x)-foot,.98,end)*u;
        double nose=c.snow?.243*std::sin(pi*t):0.;
        return V{-x*c.scale-(depth*t-nose)*(1.-end),k*y*std::lerp(1.-.043*t,std::cos(radius),end),z};
    };
    auto normal=[&](double x,double t){
        auto along=face(std::min(c.length,x+.0001),t)-face(std::max(c.rim,x-.0001),t);
        auto down=face(x,std::min(1.,t+.0001))-face(x,std::max(0.,t-.0001));
        return down.cross(along).unit()*k;
    };
    constexpr int slices=18;
    V prev[slices+1]{},norm[slices+1]{};
    for(int i=0;i<=54;i++){
        const double x=std::lerp(c.rim,c.length,i*i/(54.*54.));
        V p{},n{};
        for(int j=0;j<=slices;j++){
            double t=j/double(slices);
            auto u=face(x,t),v=normal(x,t);
            if(i && j){
                Surface mat=j==slices && x<2.43?Iron:Paint;
                if(k>0)m.smooth(mat,prev[j-1],prev[j],u,p,norm[j-1],norm[j],v,n);
                else m.smooth(mat,prev[j-1],p,u,prev[j],norm[j-1],n,v,norm[j]);
            }
            if(i && j==slices){
                V a=prev[j],b=u;
                m.quad(Shadow,a,b,{b.x,0,b.z},{a.x,0,a.z});
            }
            if(i && !j)m.beam(Alloy,prev[0],u,.012,.015);
            if(j){prev[j-1]=p;norm[j-1]=n;}
            p=u;n=v;
        }
        prev[slices]=p;norm[slices]=n;
    }
    auto skin=[&](double x,double t,double gap){
        return face(x,t)+normal(x,t)*gap;
    };
    // Two staggered rows of fasteners above the detachable wear plates.
    for(int j=1;j<=15;j++){
        double x=c.rim+.0063*j*j;
        for(double t:{.064,.197}){
            if(j<7 && (c.snow || t>.1))continue;
            m.tube(Iron,skin(x,t,-.009),skin(x,t,.017),.016,6);
        }
    }
    auto strip=[&](bool upper,int j){
        const double u=j/28.;
        const double x=c.rim+1.26*u*u;
        if(c.snow){
            double t=.487-.152*std::exp(-u*u*29.)+.139*u;
            return skin(x,t+(upper?-.012:.012),upper?.331:.312);
        }
        double t=.533-.504*arc(1.-std::min(1.,u*.824));
        return skin(x,t+(upper?-.027:.027),upper?.053:.061);
    };
    for(int j=0;j<28;j++){
        V a=strip(false,j),b=strip(false,j+1),d=strip(true,j),e=strip(true,j+1);
        m.quad(c.snow?Paint:Alloy,a,b,e,d);
        const V depth=c.snow?V{-.021,0,.21}:V{0,0,.01};
        auto back=[&](int i){
            double u=i/28.;
            return face(c.rim+1.26*u*u,c.snow?.293:.534-.504*arc(1.-u*.824));
        };
        V r=back(j)-depth*.12,q=back(j+1)-depth*.12;
        m.quad(Paint,d,e,q,r);
        m.quad(c.snow?Paint:Iron,a,r,q,b);
        if(j==27)m.quad(Paint,b,q,r,e);
    }
    for(int j=0;j<6;j++){
        const double a=c.rim+.137+.027*j,b=a+.027;
        auto lip=[&](double x,double h){
            V p=skin(x,.864,.064);
            return V{p.x+(h-.12)*.394,p.y,h};
        };
        V p=lip(a,.12),q=lip(b,.12),r=lip(b,.261),v=lip(a,.261);
        m.quad(c.snow?Paint:Alloy,p,q,r,v);
        const V toe{-.116,0,.051};
        m.quad(Iron,p,p+toe,q+toe,q);
        m.quad(Paint,v,r,r+toe,v+toe);
        V n=normal(a,.879),anchor=(p+q+r+v)*.25;
        m.tube(Iron,anchor,anchor+n*.015,.015,7);
    }
    if(!c.snow){
        const auto a=skin(1.406,.451,.008),b=skin(1.687,.452,.008);
        const auto e=skin(1.444,.905,.021),d=skin(1.767,.914,.031);
        const V wing{-.017,k*.109,0.};
        m.quad(Paint,a,a+wing,b+wing,b);
        m.quad(Paint,a+wing,e+wing,d+wing,b+wing);
        m.quad(Paint,a,a+wing,e+wing,e);
        m.quad(Paint,b,b+wing,d+wing,d);
        m.quad(Paint,e,e+wing,d+wing,d);
    }
}
} // namespace

void roundNose(Model& m,const Spec& spec,bool rear,Doors* leaves){
    const Cab c(spec);
    couplingCover(m,c,leaves);
    for(int k:{-1,1}){
        shell(m,c,k);
        windows(m,c,k);
        headlamps(m,c,k,rear);
        plough(m,c,k);
    }
}
WiperSweep roundSweep(const Spec& spec){
    const Cab c(spec);
    return {(c.foot+.013)/c.length,(c.head-.049)/c.length,.546,true,.617,false,
        c.sweepBack()/(1.65*c.length)};
}
void roundBlades(Model& m,const Spec& s,double sweep){
    const Cab c(s);
    const auto w=roundSweep(s);
    const double a=-1.415*std::clamp(sweep,-1.,1.);
    // The arc is elliptical in plan because of the rake of the glass.
    // Measure the radius on the pane. A short arm rides above the blade.
    for(int k:{-1,1}){
        auto p=[&](double r,double gap){
            const double t=std::lerp(w.bottom,w.top,r*std::cos(a));
            const double y=k*(w.offset+r*w.reach*std::sin(a));
            return c.screen(c.length*t,y,gap);
        };
        m.tube(Seal,p(0.,-.029),p(0.,.064),.034,12);
        m.tube(Alloy,p(0.,.064),p(0.,.078),.016,10);
        m.beam(Iron,p(0.,.053),p(.581,.063),.016,.026);
        m.beam(Seal,p(.56,.021),p(.59,.074),.033,.019);
        for(int i=0;i<9;i++){
            double u=.121+.097*i,v=u+.097;
            m.beam(Rubber,p(u,.016),p(v,.016),.013,.021);
            m.beam(Silver,p(u,.03),p(v,.03),.009,.012);
        }
    }
}
}
