#include "Seto.h"
#include "CarGlass.h"
#include "NumberPlate.h"
#include "Roof.h"
#include "Gangway.h"

namespace rail::seto {
namespace {
// Profile in the working 3.30 m section. The return below a lower cabin
// curves under the floor. Each upstairs window rolls into the roof.
constexpr double seam=3.73,waist=2.376,pin=2.424;
constexpr double sill=1.271,lintel=3.124;
double square(double t){return t*t;}
double blend(double a){
    double t=std::clamp(a,0.,1.);
    return t*t*(3.-2.*t);
}
struct Skin {
    bool cab;
    int side;
    double length;
    double sweep(double u)const{
        return std::min(cab?blend((u-2.114)/1.989):blend(u/.689),blend((length-u)/.689));
    }
    double tuck(double u,double z)const{
        if(z<.92)return .31*square((.92-z)/.675);
        return .424*square(std::max(0.,z-2.66)/1.07)*sweep(u);
    }
    V p(double u,double z,double gap=0.)const{return {-u,side*(1.65-tuck(u,z)+gap),z};}
    V n(double u,double z)const{
        const double k=double(side);
        return V{(tuck(u-.0001,z)-tuck(u+.0001,z))*5000.,k,
                 (tuck(u,z+.0001)-tuck(u,z-.0001))*5000.}.unit();
    }
    V top(double u,double y)const{
        const double t=sweep(u),a=std::abs(y);
        const double round=.36*std::sqrt(std::max(0.,1.-std::pow(a,6)));
        return {-u,y*(1.65-t*.424),seam+std::lerp(round,.36*(1.-std::pow(a,2.13)),t)};
    }
    V up(double u,double y)const{
        const double a=std::max(-1.,y-.0001),b=std::min(1.,y+.0001);
        return (top(u,b)-top(u,a)).cross(top(u+.0001,y)-top(u-.0001,y)).unit();
    }
    Surface color(double u,double z)const{
        if(cab && u<5.465)return z<1.039?Paint:Body;
        return z<waist?Body:z<pin?Stripe:Paint;
    }
    void fill(Model& m,double a,double b,double low,double high)const{
        if(b-a<.00001 || high-low<.00001)return;
        auto sheet=[&](double x,double next,double z,double top){
            m.smooth(color(.5*(x+next),.5*(z+top)),p(x,z),p(next,z),p(next,top),p(x,top),
                     n(x,z),n(next,z),n(next,top),n(x,top));
            // The lining is continuous around the window return, even
            // over the steps down to the lower single rooms.
            constexpr double trim=-.089;
            if(top>1.04)m.quad(CamphorWood,p(x,z,trim),p(next,z,trim),p(next,top,trim),p(x,top,trim));
        };
        for(double z:{1.039,1.34,waist,pin,2.66,2.819,2.997,3.14,3.26,3.38,3.495,3.61,seam}){
            if(z<=low)continue;
            double end=std::min(z,high);
            if(end-low>.00001)sheet(a,b,low,end);
            low=end;
            if(low>=high)break;
        }
    }
};
struct LightBay {
    double u,w,base,top;
    bool entry=false,crew=false;
    double front()const{return u-.5*w;}
    double back()const{return u+.5*w;}
};
// Only one window per room. The high pane on the folding bunk and the
// single-level corridor on cars 4 and 5 break the double-deck rhythm.
std::vector<LightBay> openings(const std::vector<Room>& rooms,int car,int k){
    std::vector<LightBay> windows;
    auto pane=[&](double u,double w,double bottom,double top){
        windows.push_back({u,w+.126,bottom-.065,top+.065});
    };
    for(const auto& r:rooms){
        if(r.kind==Kind::Lounge){
            for(int j:{-1,1})pane(r.at+j*.598,1.073,1.989,2.994);
            continue;
        }
        if(r.side!=k)continue;
        if(r.kind==Kind::Nobi)pane(r.at,.565,r.upper()?2.877:1.768,r.upper()?3.432:2.31);
        else if(r.kind==Kind::Solo)pane(r.at,1.174,r.upper()?2.846:1.744,r.upper()?3.598:2.366);
        else if(r.kind==Kind::TwinBunk){
            pane(r.at,1.171,1.972,2.546);
            pane(r.at,1.171,2.896,3.594);
        }else if(r.upper())pane(r.at,1.176,2.911,3.625);
        else if(r.floor==lower)pane(r.at,1.179,.993,1.687);
        else pane(r.at,1.186,1.747,2.475);
    }
    if(car==3 && k<0){
        for(int i=0;i<6;i++)pane(4.779+i*widePitch,1.189,1.995,2.761);
    }else if(car==4 && k<0){
        for(int i=0;i<6;i++)pane(6.948+i*pitch,1.157,1.784,2.675);
        for(int i=0;i<5;i++)pane(6.948+i*pitch,1.157,2.895,3.581);
        pane(2.819,.519,2.039,2.526);
    }
    return windows;
}
void reveal(Model& m,const Skin& skin,LightBay bay){
    const double z=(bay.top+bay.base)/2,h=bay.top-bay.base;
    const int k=skin.side;
    Model window;
    glass::window(window,-bay.u,k*1.65,bay.w-.126,z,h-.13,bay.w,Seal,h*.5,.215);
    glass::window(window,-bay.u,k*1.561,bay.w-.126,z,h-.13,bay.w,CamphorWood,h*.5,.215,true);
    // Bend both skins before the width correction. Normals follow the
    // derivative of the roll, so reflected wire and sky stay continuous.
    for(auto& [id,mesh]:window.meshes)for(auto& v:mesh.vertices){
        auto n=skin.n(-v.x,v.z);
        v.y-=float(k*skin.tuck(-v.x,v.z));
        V normal=V{v.nx+k*v.ny*n.x/std::abs(n.y),v.ny,v.nz+k*v.ny*n.z/std::abs(n.y)}.unit();
        v.nx=float(normal.x);v.ny=float(normal.y);v.nz=float(normal.z);
    }
    m.mount(window,{});
    // Deep sill, shade rail and a narrow shadow line at the handle.
    m.box(Timber,skin.p(bay.u,bay.base+.041,-.129),{bay.w,.081,.036});
    m.box(CherryWood,skin.p(bay.u,bay.top-.024,-.119),{bay.w,.079,.041});
    m.box(Alloy,skin.p(bay.u,bay.top-.051,-.138),{.153,.036,.018});
}
void hatch(Model& m,Model& moving,const Skin& skin,LightBay gate){
    const int k=skin.side;
    double w=gate.w,u=gate.u,x=-u,y=k*1.65;
    for(int j:{-1,1}){
        double edge=x+j*w*.5;
        m.box(Seal,{edge,y-.018*k,2.198},{.027,.09,1.867});
        m.box(Silver,{edge,y+.009*k,2.198},{.014,.023,1.862});
        if(gate.crew){
            m.box(Iron,{edge,y+k*.012,1.136},{.044,.098,.205});
            m.tube(Silver,{edge,y+.049*k,1.392},{edge,y+.049*k,2.298},.013,8);
            for(double z:{1.392,2.298})
                m.tube(Alloy,{edge,y,z},{edge,y+.051*k,z},.018,8);
        }else{
            m.box(CamphorWood,{edge,k*1.516,2.197},{.061,.142,1.875});
            m.tube(Silver,{edge,k*1.379,1.875},{edge,k*1.379,2.619},.021,9);
            for(double z:{1.875,2.619})
                m.tube(Alloy,{edge,k*1.379,z},{edge,k*1.46,z},.017,8);
        }
    }
    m.box(Iron,{x,y-k*.044,1.248},{w+.044,.143,.045});
    m.box(gate.crew?Alloy:Yellow,{x,y-k*.037,1.269},{w,.099,.012});
    const double inset=k*skin.tuck(u,lintel);
    m.box(Seal,{x,y-inset,lintel},{w+.048,.021,.041});
    m.box(gate.crew?Alloy:Paint,{x,y-inset+k*.025,lintel+.011},{w+.077,.054,.027});
    if(gate.crew){
        m.box(Alloy,{x,y,1.123},{w+.024,.136,.038});
        m.box(Iron,{x,y+.04*k,1.16},{w-.095,.061,.048});
    }
    Model panel;
    // Build the light and frame as a separate rib. The opening spans the
    // livery break, so cut away the middle of both stamped halves.
    const double rw=gate.crew?.439:.353,rh=gate.crew?.624:.907;
    const double center=gate.crew?2.621:2.467;
    const double bottom=center-.5*(rh+.161),top=center+.5*(rh+.161);
    const double shift=gate.crew?0.:.029;
    auto patch=[&](double a,double b,double low,double high){
        for(double edge:{waist,pin,lintel}){
            if(edge<=low)continue;
            double z=std::min(high,edge);
            if(z>low){
                Surface finish=gate.crew?Body:edge==waist?Body:edge==pin?Stripe:Paint;
                panel.box(finish,{(a+b)*.5,y-k*.021,(low+z)*.5},{b-a,.038,z-low});
            }
            low=z;
            if(z>=high)break;
        }
    };
    const double a=x-.5*w+.008,b=x+.5*w-.008,at=x+shift,d=.5*(rw+.169);
    patch(a,b,sill,bottom);
    patch(a,b,top,lintel);
    patch(a,at-d,bottom,top);
    patch(at+d,b,bottom,top);
    glass::window(panel,at,y-k*.002,rw,center,rh,2*d,Iron,.5*(top-bottom),.181);
    if(gate.crew){
        panel.box(Rubber,{x+.209,y+k*.011,2.029},{.093,.044,.192});
        panel.tube(Silver,{x+.207,y+k*.04,1.965},{x+.207,y+k*.04,2.09},.018,8);
    }else{
        panel.box(CherryWood,{x,k*1.596,(bottom+sill)/2},{w-.033,.019,bottom-sill});
        panel.box(Silver,{x,k*1.669,1.353},{w-.052,.02,.021});
    }
    for(auto& [id,mesh]:panel.meshes)for(auto& v:mesh.vertices)v.y-=float(k*skin.tuck(-v.x,v.z));
    moving.mount(panel,{});
}
void wall(Model& m,const Spec& s,const std::vector<Room>& rooms,int car,int k,Doors* doors){
    const bool cab=!car || car==6;
    Skin skin{cab,k,s.length(car)};
    const double a=cab?2.113:0.,b=skin.length;
    const bool move=doors && k==(car==6?-1:1);
    auto cuts=openings(rooms,car,k);
    cuts.push_back({gate(s,car),opening(car),sill,lintel,true,false});
    if(cab)cuts.push_back({2.677,.72,sill,lintel,true,true});
    // Sweep the outline in vertical strips so unequal rows can interleave
    // with flat-deck and bunk windows without glazing a solid panel.
    std::sort(cuts.begin(),cuts.end(),[](auto p,auto q){return p.base<q.base;});
    std::vector<double> edges{a,b};
    if(cab)edges.push_back(5.465);
    for(int i=1;i<=8;i++){
        edges.push_back(a+(cab?.25:.086)*i);
        edges.push_back(b-.086*i);
    }
    for(auto cut:cuts){
        edges.push_back(cut.front());
        edges.push_back(cut.back());
        if(cut.entry)hatch(m,!cut.crew && move?(*doors)[0]:m,skin,cut);
        else reveal(m,skin,cut);
    }
    std::sort(edges.begin(),edges.end());
    for(size_t j=1;j<edges.size();j++){
        double x=edges[j-1],y=edges[j],mid=(x+y)/2;
        double z=.92;
        for(auto cut:cuts)if(mid>cut.front() && mid<cut.back()){
            skin.fill(m,x,y,z,cut.base);
            z=cut.top;
        }
        skin.fill(m,x,y,z,seam);
    }
    if(cab){
        // Cream cheek between the crew door and the opening of the first
        // passenger room. Two banks of demister slots below the eaves.
        for(int j=0;j<2;j++){
            const double x=-3.467-.881*j;
            for(int i=0;i<6;i++)
                m.box(Iron,{x,skin.p(-x,3.517).y+.009*k,3.407+.024*i},{.783,.047,.012});
        }
        for(int i=-3;i<=3;i++){
            const double z=3.061+.038*i;
            const double w=.338*std::sqrt(1.-i*i/11.);
            m.beam(Paint,skin.p(4.224-w,z,.012),skin.p(4.224+w,z,.012),.022,.023);
        }
        numberPlate(m,skin.p(4.224,2.775,.012),{0.,double(k),0.},{-double(k),0,0},
                    "SUNRISE EXPRESS",.114,Paint,Body,false);
    }
    m.box(Iron,{-(a+b)*.5,k*1.638,.94},{b-a,.036,.038});
    if(!motor(car)){
        const double lo=cab?5.012:4.493,hi=b-4.426;
        for(int j=0;j<6;j++){
            const double t=j/6.,f=(j+1)/6.,base=.92-.629*t,low=.92-.629*f;
            m.smooth(Body,skin.p(lo+.496*t,base),skin.p(hi-.496*t,base),skin.p(hi-.496*f,low),skin.p(lo+.496*f,low),
                     skin.n(lo,base),skin.n(hi,base),skin.n(hi,low),skin.n(lo,low));
            for(bool end:{false,true}){
                double from=end?hi-.496*t:lo+.496*t,to=end?hi-.496*f:lo+.496*f;
                m.quad(Iron,skin.p(from,base),skin.p(to,low),{-to,0,low},{-from,0,base});
            }
        }
        if(k>0)m.box(Iron,{-(lo+hi)*.5,0,.306},{hi-lo-.988,2.722,.037});
    }
}

void canopy(Model& m,const Skin& skin,int car){
    const double a=skin.cab?2.113:0.,b=skin.length;
    std::vector<double> sections{a,b};
    if(skin.cab)sections.push_back(5.465);
    for(int i=1;i<=8;i++){
        sections.push_back(a+(skin.cab?.25:.086)*i);
        sections.push_back(b-.086*i);
    }
    std::sort(sections.begin(),sections.end());
    for(size_t i=1;i<sections.size();i++){
        const double x=sections[i-1],y=sections[i];
        for(int j=0;j<28;j++){
            double t=std::cos(pi*j/28.),u=std::cos(pi*(j+1)/28.);
            m.smooth(skin.color((x+y)*.5,seam),skin.top(x,t),skin.top(x,u),skin.top(y,u),skin.top(y,t),
                     skin.up(x,t),skin.up(x,u),skin.up(y,u),skin.up(y,t));
        }
    }
    if(motor(car))m.box(Iron,{-(a+b)*.5,0,.965},{b-a,3.05,.091});
    else{
        const double front=skin.cab?5.099:4.622;
        m.box(Iron,{-(a+front)*.5,0,.965},{front-a,3.05,.091});
        m.box(Iron,{2.214-b,0,.965},{4.428,3.05,.091});
    }
    if(skin.cab){
        m.box(Carpet,{-1.923,0,1.36},{2.792,3.056,.281});
        m.box(Carpet,{-.387,0,1.36},{.294,2.367,.281});
        m.box(Console,{-3.264,0,2.173},{.103,3.088,1.794});
        m.box(CamphorWood,{-3.26,0,3.379},{.102,2.716,.731});
        m.box(CamphorWood,{-3.26,0,3.871},{.102,1.737,.33});
    }
}
void cooler(Model& m,double at,double span){
    // Two low cassettes are recessed into the roof. The ends carry a
    // pressed cover with louvred sides and a pair of guarded fan wells.
    const double h=4.062;
    m.box(Body,{-at,0,h-.109},{span,1.831,.189});
    for(int k:{-1,1}){
        double y=k*.915;
        m.box(Iron,{-at,y,h-.129},{span-.139,.055,.158});
        for(int i=0;i<4;i++)
            m.box(Silver,{-at,y+.033*k,h-.191+.041*i},{span-.191,.038,.017});
        V c{-at+k*.235*span,0,h+.027};
        m.tube(Alloy,c-V{0,0,.059},c,.435,20);
        m.tube(Seal,c,c+V{0,0,.009},.398,20);
        for(int i=0;i<7;i++){
            double t=i*2*pi/7;
            auto p=[&](double ang,double r){return c+V{r*std::cos(ang),r*std::sin(ang),.012};};
            m.quad(Iron,p(t,.077),p(t+.327,.367),p(t+.728,.332),p(t+.586,.077));
        }
        for(int j=-6;j<=6;j++){
            double x=.058*j;
            m.box(Alloy,c+V{x,0,.019},{.012,2.*std::sqrt(.153-x*x),.011});
        }
        m.tube(Silver,c,c+V{0,0,.031},.095,12);
    }
    m.box(Enamel,{-at,0,h},{span,1.867,.048});
}
}
void sleeper(Model& m,const Spec& s,int car,Seating* seats,Doors* doors,bool exteriorOnly){
    auto rooms=plan(car);
    canopy(m,Skin{car==0 || car==6,1,s.length(car)},car);
    for(int k:{-1,1})wall(m,s,rooms,car,k,doors);
    gangwayEnd(m,s,s.roof(),false,roleOf(s,car),Body);
    if(!exteriorOnly)furniture(m,s,car,rooms,seats);
    else{
        // From the next track the opposite windows should be hidden
        // behind the private cabins. Keep a thin partition in place of
        // the beds, leave the lounge open and step down between bogies.
        const double front=car==0 || car==6?3.43:3.31;
        const double back=car==2?14.96:s.length(car)-.55;
        m.box(CamphorWood,{-(front+back)/2,0,2.42},{back-front,.055,2.64});
        if(!motor(car))m.box(CamphorWood,{-10.56,0,.75},{9.76,.055,.7});
    }
}
void roof(Model& m,const Spec& s,int car){
    const double length=s.length(car);
    if(!car || car==6){
        cooler(m,4.109,2.207);
        V base{-1.735,0,4.074};
        m.box(Body,base,{.294,.107,.043});
        m.tube(Alloy,base,base+V{-.087,0,.155},.021,7);
    }else cooler(m,1.16,2.);
    cooler(m,length-1.496,2.355);
    if(motor(car)){
        for(double base:{3.582,length-3.743}){
            m.box(Alloy,{-base,0,4.065},{2.472,1.312,.078});
            m.box(Iron,{-base,0,4.107},{2.109,1.143,.021});
        }
        for(double d:{-.276,.276})m.box(Alloy,{-length*.5,d,4.102},{length-8.237,.042,.037});
    }
    for(double x:{-6.82,6.82-length}){
        m.box(Body,{x,0,4.082},{.399,.338,.076});
        m.box(Iron,{x,0,4.126},{.334,.311,.026});
    }
}
void collector(Model& m,const Spec& s,int car){
    singleArm(m,{-3.582,0,4.118},-1,false);
    singleArm(m,{3.743-s.length(car),0,4.118},1,true);
}
}
