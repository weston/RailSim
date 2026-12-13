#include "Geometry.h"
#include <algorithm>
namespace rail {
namespace {
// A continuous panel with radiused seal and an actual glazed aperture.
void window(Model& m,double x,double y,double width,double z,double h,double span,Surface surround,double band=.57) {
    constexpr int n=32;
    double side=y>0?1:-1;
    auto edge=[&](int i,double offset,double out) {
        double a=2*pi*i/n;
        return V{x+(width*.5+offset)*std::copysign(std::pow(std::abs(std::cos(a)),.39),std::cos(a)),y+out*side,
                 z+(h*.5+offset)*std::copysign(std::pow(std::abs(std::sin(a)),.39),std::sin(a))};
    };
    auto outside=[&](int i) {
        double a=2*pi*i/n,scale=std::max(std::abs(std::cos(a)),std::abs(std::sin(a)));
        return V{x+span*.5*std::cos(a)/scale,y,z+band*std::sin(a)/scale};
    };
    for(int i=0;i<n;++i){
        m.quad(surround,outside(i+1),outside(i),edge(i,.055,0),edge(i+1,.055,0));
        m.quad(Seal,edge(i+1,.055,0),edge(i,.055,0),edge(i,0,-.026),edge(i+1,0,-.026));
    }
    for(int i=0;i<n/2;i++) {
        m.quad(Glazing,edge(i,0,-.026),edge(i+1,0,-.026),edge(n-i-1,0,-.026),edge(n-i,0,-.026));
    }
}
struct Livery {Surface roof,windows,sill,line,skirt;};
Livery scheme(Series id){
    switch(id){
        case Series::E6:return {Paint,Body,Body,Iron,Body};
        case Series::E7:return {Paint,Body,Body,Stripe,Body};
        case Series::N700S:case Series::Doctor:return {Paint,Paint,Paint,Stripe,Paint};
        case Series::Zero:return {Body,Paint,Body,Body,Paint};
        case Series::Jet500:return {Body,Paint,Body,Stripe,Body};
        case Series::MaxE4:return {Body,Body,Paint,Stripe,Paint};
        case Series::E235:return {Alloy,Body,Body,Body,Body};
        case Series::E233:return {Alloy,Body,Body,Paint,Body};
        case Series::E259:return {Paint,Seal,Body,Body,Body};
        case Series::KiHa40:return {Alloy,Paint,Paint,Paint,Paint};
        case Series::Sunrise:return {Body,Paint,Body,Stripe,Body};
        default:return {Paint,Paint,Body,Stripe,Body};
    }
}
void sidePanel(Model& m,const Spec& spec,double front,double back,int sign,bool windows,bool entry=false) {
    double span=back-front,x=-(front+back)/2,y=sign*1.65;
    if(span<.001)return;
    auto id=spec.series;
    auto l=scheme(id);
    if(entry && id==Series::E235)l={Alloy,Paint,Paint,Paint,Paint};
    auto sheet=[&](Surface s,double bottom,double top){
        if(top>bottom)m.box(s,{x,y-sign*.027,(bottom+top)*.5},{span,.054,top-bottom});
    };
    if(id==Series::N700S || id==Series::Doctor || id==Series::E7){
        sheet(l.sill,1.27,1.612);sheet(id==Series::E7?Paint:Stripe,1.612,1.67);
        sheet(l.sill,1.67,1.76);sheet(Stripe,1.76,id==Series::E7?1.866:2.018);
        sheet(l.sill,id==Series::E7?1.866:2.018,2.07);
    }else if(id==Series::E233){
        sheet(Body,1.27,1.54);sheet(Stripe,1.54,1.599);sheet(Paint,1.599,1.84);sheet(Body,1.84,2.07);
    }else{
        sheet(l.sill,1.27,1.95);sheet(l.line,1.95,2.038);sheet(l.windows,2.038,2.07);
    }
    sheet(l.windows,3.21,3.32);
    if(entry){
        bool paired=spec.commuter();
        int n=paired?2:1;
        for(int k=0;k<n;k++)window(m,-front-(k+.5)*span/n,y,paired?.38:.58,2.64,.8,span/n,l.windows);
        for(double dx:{-.49,.49})m.box(Seal,{x+dx*span,y+sign*.014,2.29},{.022,.021,2.04});
        if(paired)m.box(Rubber,{x,y+sign*.012,2.29},{.019,.015,2.04});
        else m.box(Silver,{x+.496,y+sign*.023,2.13},{.046,.032,.28});
    }else if(windows){
        double interval=spec.commuter()?1.68:id==Series::Doctor?2.34:id==Series::E259?2.03:id==Series::KiHa40?1.12:1.38;
        int n=std::max(1,int(span/interval+.38));
        double size=spec.commuter()?1.67:id==Series::Doctor?.56:id==Series::E259?1.94:id==Series::E7?.78:.99;
        for(int i=0;i<n;i++){
            double cx=-front-(i+.5)*span/n;
            window(m,cx,y,std::min(size,span/n-.186),2.64,spec.conventional()?.957:id==Series::Jet500?.624:.752,span/n,l.windows);
            if(id==Series::KiHa40 || spec.commuter())
                m.box(Alloy,{cx,y,2.673},{std::min(size,span/n-.185),.024,.026});
        }
    }else sheet(l.windows,2.07,3.21);
}
void seat(Model& m,double x,double y) {
    m.box(Iron,{x,y,1.49},{.31,.19,.41});
    m.box(Fabric,{x,y,1.735},{.49,.49,.14});
    m.tube(Fabric,{x+.236,y-.238,1.74},{x+.236,y+.238,1.74},.065,12);
    m.beam(Fabric,{x-.22,y,1.71},{x-.33,y,2.54},.49,.135);
    m.tube(Fabric,{x-.33,y-.195,2.535},{x-.33,y+.195,2.535},.084,12);
    m.box(Linen,{x-.248,y,2.48},{.032,.33,.21});
    for(int side:{-1,1})m.box(Oak,{x,y+side*.25,1.93},{.43,.045,.064});
}
void cockpit(Model& m,const Spec& spec) {
    double L=spec.nose(),rise=spec.cabRise();
    bool vintage=spec.series==Series::Zero || spec.series==Series::KiHa40;
    Surface dash=vintage?Moss:spec.commuter()?Alloy:Console;
    std::map<Surface,size_t> offsets;
    for(auto& entry:m.meshes)offsets[entry.first]=entry.second.vertices.size();
    m.box(Console,{-L+1.56,0,1.965},{.96,2.59,1.53});
    m.box(Iron,{-L+1.51,0,2.74},{.91,2.45,.089});
    m.box(dash,{-L+1.14,0,2.68},{.29,2.33,.382});
    m.box(Rubber,{-L+1.184,0,2.884},{.46,2.39,.031});
    m.box(Alloy,{-L+.93,0,2.455},{.63,2.42,.042});
    const V gauge{-L+.937,.22,2.736};
    m.tube(Silver,gauge+V{.01,0,0},gauge+V{.07,0,0},.142,64);
    m.tube(Rubber,gauge+V{.007,0,0},gauge+V{.012,0,0},.134,64);
    for(int mark=0;mark<=40;mark++){
        double angle=speedAngle(mark*5./3.6);
        V radial{0,std::sin(angle),std::cos(angle)};
        V center=gauge+V{.004,0,0};
        m.beam(mark>33?RedLight:Light,center+radial*(mark%4?.114:.099),center+radial*.126,.003,.003);
    }
    for(double y:{-.785,-.267,.715}){
        double dx=-L+.973;
        if(vintage){
            for(double offset:{-.108,.108}){
                V dial{dx,y+offset,2.724};
                m.tube(Iron,dial+V{-.034,0,0},dial+V{.049,0,0},.102,32);
                m.tube(Linen,dial+V{-.042,0,0},dial+V{-.036,0,0},.089,32);
                for(int n=-8;n<=8;n++){
                    V unit{0,std::sin(n*.246),std::cos(n*.246)};
                    V c=dial+V{-.045,0,0};
                    m.beam(Rubber,c+unit*.073,c+unit*.086,.005,.005);
                }
                m.beam(Rubber,dial+V{-.05,0,0},dial+V{-.05,.064*std::sin(y*6+offset),.052},.005,.006);
            }
            m.box(Oak,{dx-.037,y,2.547},{.434,.421,.04});
            continue;
        }
        m.box(Rubber,{dx,y,2.708},{.042,.461,.287});
        m.box(Blue,{dx-.022,y,2.708},{.005,.414,.233});
        for(int j=0;j<14;j++){
            double value=.046+.05*(.5+.5*std::sin(y*9+j*.57));
            m.box(j>11?Yellow:Display,{dx-.027,y+.162-.025*j,2.645+value*.5},{.005,.013,value});
        }
        m.box(Linen,{dx-.028,y,2.78},{.005,.35,.009});
        for(int j=0;j<5;j++){
            V key{-L+.853,y+.08*j-.147,2.478};
            m.tube(Rubber,key,key+V{0,0,.016},.029);
            m.tube(j==3?RedLight:Silver,key+V{0,0,.016},key+V{0,0,.022},.019);
        }
    }
    for(int k:{-1,1}){
        m.box(Seal,{-L+.8,k*1.042,2.502},{.32,.19,.08});
        m.tube(Iron,{-L+.8,k*1.042,2.53},{-L+.66,k*1.042,2.813},.023);
        m.tube(Rubber,{-L+.66,k*1.042-.102,2.813},{-L+.66,k*1.042+.102,2.813},.038);
    }
    seat(m,-L+.29,0);
    if(rise>0)for(auto& pair:m.meshes){
        auto& vertices=pair.second.vertices;
        for(size_t i=offsets[pair.first];i<vertices.size();i++)vertices[i].z+=float(rise);
    }
}
void pantograph(Model& m,double roof){
    for(int i:{-1,1}){
        double y=.46*i;
        m.tube(Linen,{-13,y,roof-.03},{-13,y,roof+.24},.07);
        m.tube(Iron,{-13,y,roof+.24},{-10.68,y,4.65+(roof-3.81)*.41},.043);
        m.tube(Iron,{-10.68,y,4.65+(roof-3.81)*.41},{-12.78,y,5.24},.035);
        m.tube(Alloy,{-12.8,y,roof+.24},{-10.72,y,4.54+(roof-3.81)*.41},.022);
        m.tube(Iron,{-12.8,.79*i,5.255},{-12.8,1.02*i,5.14},.024);
    }
    m.box(Alloy,{-13,0,roof+.22},{.68,1.22,.105});
    m.tube(Iron,{-12.8,-.8,5.26},{-12.8,.8,5.26},.04);
}
void sizeBody(Model& m,const Spec& spec){
    double scale=spec.halfWidth()/1.65;
    if(scale==1)return;
    for(auto& pair:m.meshes)for(auto& v:pair.second.vertices){
        v.y*=float(scale);
        V n=V{v.nx,v.ny/scale,v.nz}.unit();
        v.nx=float(n.x);v.ny=float(n.y);v.nz=float(n.z);
    }
}
}
Model buildDoor(Spec spec){
    Model m;
    sidePanel(m,spec,-.625,.625,1,false,true);
    sizeBody(m,spec);
    return m;
}
Model buildPointer(){
    Model m;
    m.box(RedLight,{0,0,.044},{.003,.008,.129});
    m.tube(Silver,{-.007,0,0},{.004,0,0},.014,18);
    return m;
}
Model buildAxle(){
    Model m;
    m.tube(Iron,{0,-1.04,0},{0,1.04,0},.106,18);
    for(double s:{-1.,1.}){
        m.tube(Alloy,{0,s*.652,0},{0,s*.796,0},.43,48);
        m.tube(Iron,{0,s*.64,0},{0,s*.66,0},.452,48);
        m.tube(Iron,{0,s*.798,0},{0,s*.831,0},.349,36);
        for(int k=0;k<8;++k) {
            V p{.24*std::sin(pi*k/4),s*.83,.24*std::cos(pi*k/4)};
            m.tube(Silver,p,p+V{0,.03*s,0},.024,7);
        }
    }
    return m;
}
namespace {
void bench(Model& m,double x,double span,int sign){
    double y=1.276*sign;
    m.box(Iron,{x,y,1.461},{span,.564,.36});
    int count=std::max(2,int(span/.504));
    for(int i=0;i<count;i++){
        double p=x-span*.5+(i+.5)*span/count;
        m.box(Fabric,{p,y,1.698},{span/count-.01,.598,.16});
        m.beam(Fabric,{p,sign*1.54,1.73},{p,sign*1.58,2.131},span/count-.01,.111);
        m.tube(Fabric,{p-.48*span/count,sign*.99,1.69},{p+.48*span/count,sign*.99,1.69},.073,10);
        m.tube(Iron,{p,sign*.84,3.083},{p,sign*.84,2.792},.016,6);
        auto ring=[&](int k){return V{p+.096*std::sin(k*pi/7),sign*.84,2.692+.096*std::cos(k*pi/7)};};
        for(int k=0;k<14;++k)m.tube(Linen,ring(k),ring(k+1),.015,5);
    }
    m.tube(Silver,{x-span*.5,sign*.84,3.083},{x+span*.5,sign*.84,3.083},.024);
    for(int k:{-1,1}){
        double a=x+k*(span*.5-.049);
        m.tube(Silver,{a,sign*.917,1.29},{a,sign*.917,3.38},.024);
        m.box(Linen,{a,sign*1.266,1.772},{.044,.635,.947});
    }
}
void splitCoach(Model& m,const Spec& spec,int sign,double height){
    bool sleeper=spec.series==Series::Sunrise;
    double span=spec.length()-4.6,y=sign*1.65,x=-spec.length()*.5;
    auto panel=[&](Surface mat,double bot,double top){
        m.box(mat,{x,y-sign*.025,(bot+top)/2},{span,.05,top-bot});
    };
    Surface top=sleeper?Paint:Body,bottom=sleeper?Body:Paint;
    panel(bottom,.905,1.07);panel(bottom,2.07,2.43);panel(Stripe,2.43,2.518);
    panel(top,2.518,2.774);panel(top,3.774,height-.36);
    int n=int(span/(sleeper?1.74:1.35));
    for(int i=0;i<n;++i){
        double cx=-2.3-(i+.5)*span/n;
        window(m,cx,y,sleeper?.78:1.04,1.57,.711,span/n,bottom,.50);
        window(m,cx,y,sleeper?.86:1.04,3.274,.758,span/n,top,.5);
        if(sleeper){
            m.box(Oak,{cx-span/n*.48,sign*.985,2.48},{.052,1.17,3.16});
            for(double z:{1.24,2.944}){
                m.box(Linen,{cx,sign*1.12,z},{span/n-.128,.812,.126});
                m.box(Fabric,{cx,sign*1.12,z+.079},{.789,.812,.086});
            }
        }else for(double z:{1.154,2.875}){
            m.box(Fabric,{cx,sign*1.022,z},{.49,1.055,.163});
            m.box(Fabric,{cx-.26,sign*1.022,z+.291},{.107,1.055,.663});
            m.box(Linen,{cx-.201,sign*1.022,z+.526},{.018,.95,.18});
        }
    }
}
void airUnit(Model& m,double x,double z,double len){
    m.box(Alloy,{x,0,z+.123},{len,1.63,.31});
    m.box(Zinc,{x,0,z+.282},{len-.085,1.57,.045});
    for(int side:{-1,1}){
        for(int i=0;i<12;i++)m.box(Iron,{x-len*.4+i*len*.073,side*.817,z+.163},{len*.04,.022,.14});
        double cx=x+side*len*.234;
        m.tube(Iron,{cx,0,z+.305},{cx,0,z+.318},.426,32);
        for(int k=-5;k<=5;k++)m.box(Silver,{cx+k*.07,0,z+.322},{.011,.76,.009});
    }
}
void roofEquipment(Model& m,const Spec& s,Car role,double h){
    double length=s.length();
    if(s.series==Series::KiHa40){
        for(int k=0;k<6;k++){
            double x=-4.-k*2.67;
            m.box(Iron,{x,0,h+.068},{.68,.58,.15});
            m.box(Alloy,{x,0,h+.154},{.84,.741,.074});
        }
        m.tube(Iron,{-3.2,.58,h-.08},{-3.2,.58,h+.41},.087);
        return;
    }
    if(s.series==Series::Doctor){
        for(double x:{-13.,-18.}){
            m.box(Paint,{x,0,h+.166},{2.56,1.42,.415});
            m.box(Seal,{x+.967,0,h+.228},{.672,1.457,.177});
            for(int k:{-1,1})m.tube(Seal,{x,k*.453,h+.392},{x,k*.453,h+.575},.115,12);
        }
    }else if(s.conventional()){
        airUnit(m,-6.23,h,2.77);
        if(role!=Car::Coach)airUnit(m,-length+.214*length,h,2.77);
    }else if(s.series==Series::Zero){
        for(int k=0;k<4;++k)airUnit(m,-9-k*3.58,h,2.71);
    }
    if(role==Car::Coach || (role==Car::Lead && s.cars==2)){
        // Keep the collector over a full-height roof on short formations.
        Model rig;pantograph(rig,h);
        double dx=s.series==Series::Doctor?4.4:role==Car::Lead?-6.5:0.;
        for(auto& pair:rig.meshes){
            auto& dest=m.meshes[pair.first];
            uint32_t base=uint32_t(dest.vertices.size());
            for(auto v:pair.second.vertices){v.x+=float(dx);dest.vertices.push_back(v);}
            for(auto i:pair.second.indices)dest.indices.push_back(i+base);
        }
    }
}
void bodyProfile(Model& m,const Spec& s,double L,double h,bool split){
    auto f=scheme(s.series);
    double span=s.length()-L;
    auto edge=[&](int j,bool top){
        double a=j*pi/48;
        double y=1.65*std::cos(a);
        double z=std::sqrt(std::max(0.,1.-std::pow(y/1.65,6)));
        double rim=top?h-.36:split?.905:1.27;
        return V{-L,y,rim+(top?.36:s.conventional()?-.337:split?-.31:-.98)*z};
    };
    for(bool top:{false,true})for(int i=0;i<48;++i){
        V a=edge(i,top),b=edge(i+1,top),d{-span,0,0};
        if(!top)std::swap(a,b);
        m.quad(top?f.roof:f.skirt,a,a+d,b+d,b);
    }
    if(!split){
        for(int k:{-1,1}) {
            double gap=h-.36-3.32;
            m.box(f.roof,{-L-span/2,k*1.623,3.32+gap*.5},{span,.054,gap});
            if(s.conventional())m.box(f.skirt,{-L-span/2,k*1.621,1.095},{span,.056,.35});
        }
    }
}
void bogies(Model& m,const Spec& s){
    double offset=s.conventional()?3.15:4.7;
    for(int k:{-1,1}){
        for(double cx:{-offset,-s.length()+offset}){
            m.box(Iron,{cx,k*.99,.59},{3.08,.18,.24});
            for(double dx:{-1.15,1.15}){
                m.tube(Alloy,{cx+dx,k*.96,.43},{cx+dx,k*1.136,.43},.166,20);
                for(int j=0;j<5;j++)m.tube(Rubber,{cx+.58*dx,double(k),.62+.067*j},{cx+.58*dx,double(k),.669+.067*j},.14);
            }
        }
        for(double pos=offset+2.8;pos<s.length()-offset-1.9;pos+=1.55){
            double y=s.conventional()?1.06:1.52;
            m.box(Alloy,{-pos,k*y,.896},{1.52,.025,.49});
            for(int j=0;j<6;j++)m.box(Iron,{-pos,k*(y+.018),.807+j*.045},{1.12,.014,.016});
        }
    }
    if(s.conventional()){
        for(double p=5.52;p<s.length()-4.41;p+=1.63)
            m.box(Iron,{-p,0,.678},{1.5,2.048,.598});
    }
}
}
Model buildCar(Spec spec,Car role){
    Model m;
    double L=role==Car::Coach?0.:spec.nose(),length=spec.length();
    double span=length-L,x=-L-span/2;
    bool split=spec.splitLevel() && role==Car::Coach;
    double h=spec.series==Series::MaxE4?4.37:spec.series==Series::Sunrise?4.35:
             spec.series==Series::E259?4.17:3.81;
    if(L)buildNose(m,spec,role==Car::Tail);
    bodyProfile(m,spec,L,h,split);
    if(split){
        for(double z:{.869,2.504})m.box(Carpet,{x,0,z},{span,3.24,.084});
    }else m.box(Carpet,{x,0,1.219},{span,3.25,.102});
    m.box(Linen,{x,0,h-.38},{span,2.78,.059});
    for(int k:{-1,1}){
        bool active=role==Car::Lead && k==1;
        auto panel=[&](double a,double b,bool glazed,bool entry=false){
            sidePanel(m,spec,a,b,k,glazed,entry);
        };
        if(split){
            splitCoach(m,spec,k,h);
            for(double d:{0.,length-2.3}){
                panel(d,d+.49,false);panel(d+.49,d+1.81,false,true);panel(d+1.81,d+2.3,false);
                m.box(Body,{-d-1.15,k*1.624,1.0875},{2.3,.052,.365});
                m.box(Body,{-d-1.15,k*1.624,3.32+(h-3.68)/2},{2.3,.052,h-3.68});
            }
        }else{
            panel(L,L+.97,false);
            if(!active)panel(L+.97,L+2.23,false,true);
            if(spec.commuter()){
                double start=L+2.23,interval=(length-1.62-(L+1.6))/3.;
                for(int j=1;j<=3;j++){
                    double center=L+1.6+j*interval;
                    panel(start,center-.66,true);
                    bench(m,-(start+center-.66)/2,center-.66-start-.128,k);
                    panel(center-.66,center+.66,false,true);
                    start=center+.66;
                }
                panel(start,length,false);
            }else{
                double back=spec.conventional()?length-2.1:length-.2;
                panel(L+2.23,back,true);
                if(spec.conventional())panel(back,back+1.24,false,true);
                panel(spec.conventional()?back+1.24:back,length,false);
                for(double offset=L+3.25;offset<back-.48;offset+=spec.series==Series::E259?1.39:1.19){
                    seat(m,-offset,k*.68);seat(m,-offset,k*1.235);
                }
            }
            m.box(Oak,{x,k*1.31,3.16},{span,.46,.033});
            m.box(Silver,{x,k*1.09,3.2},{span,.024,.07});
        }
        m.box(Light,{x,k*.65,h-.42},{span,.076,.023});
    }
    if(L)cockpit(m,spec);
    roofEquipment(m,spec,role,h);
    m.box(Linen,{-length+.05,0,2.27},{.08,3.12,2.37});
    m.box(Console,{-length+.1,0,2.27},{.04,1.02,2.03});
    if(!L)m.box(Linen,{-.06,0,2.27},{.08,3.12,2.37});
    if(role!=Car::Tail){
        m.box(Iron,{-length-.28,0,.79},{.7,.45,.33});
        for(int i=0;i<9;++i)m.box(Rubber,{-length-.028-.062*i,0,2.33},{.051,2.43+(i%2)*.16,2.62});
    }
    if(role==Car::Lead){
        double reach=1.793*1.65/spec.halfWidth();
        m.box(Alloy,{spec.door(),(reach+1.44)*.5,1.245},{1.25,reach-1.44,.045});
        m.box(Yellow,{spec.door(),reach-.03,1.269},{1.22,.043,.005});
    }
    sizeBody(m,spec);
    bogies(m,spec);
    if(role==Car::Tail)for(auto& pair:m.meshes)for(auto& v:pair.second.vertices){
        v.x=-float(length)-v.x;v.y=-v.y;v.nx=-v.nx;v.ny=-v.ny;
    }
    return m;
}
}
