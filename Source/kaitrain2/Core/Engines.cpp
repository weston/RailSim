#include "Engines.h"
#include <algorithm>
namespace rail {
// Axle counts follow the prototypes. Wheelbases are shortened to clear the
// tightly spaced workshop platform and the common-gauge driving trailer.
SteamLayout steamLayout(Series s){
    switch(s){
        case Series::C62:return {2,3,2,.875,1.98,4.78,1.035};
        case Series::C11:return {1,3,2,.69,1.56,3.51,.753};
        case Series::C57:return {2,3,1,.875,1.97,4.39,.824};
        case Series::C58:return {1,3,1,.76,1.72,3.86,.856};
        case Series::Mogul:return {1,3,0,.8,1.83,3.42,.749};
        case Series::Consolidation:return {1,4,0,.625,1.51,3.56,.85};
        default:return {1,4,1,.7,1.59,3.89,.96};
    }
}
std::vector<Mechanism> mechanism(const Spec& s,Car role){
    std::vector<Mechanism> list;
    auto axle=[&](double x,double r=.43){list.push_back({Part::Axle,x,r});};
    if(role!=Car::Lead || !s.locomotive()){
        for(double x:axles(s))axle(x);
    }else if(s.steam()){
        auto g=steamLayout(s.series);
        for(int i=0;i<g.pilot;i++)axle(-1.65-1.32*i,.398);
        for(int i=0;i<g.drivers;i++)list.push_back({Part::Driver,-g.first-i*g.spacing,g.radius});
        for(int i=0;i<g.trailing;i++)axle(-g.first-(g.drivers-1)*g.spacing-1.64-i*1.28,.424);
        if(s.series!=Series::C11)
            for(double x:{-s.nose()-3.55,-s.nose()-4.79,-s.length()+2.26,-s.length()+1.02})axle(x,.415);
        for(int side:{-1,1}){
            double pin=-g.first-g.spacing,link=-pin-3.12;
            list.push_back({Part::CouplingRod,-g.first,g.radius,side,(g.drivers-1)*g.spacing});
            list.push_back({Part::ConnectingRod,pin,g.radius,side,link});
            list.push_back({Part::Piston,pin,g.radius,side,link});
        }
    }else if(s.series==Series::EH500){
        for(double start:{0.,-s.length()/2})for(double x:{-1.54,-3.58,-7.92,-9.96})axle(start+x);
    }else{
        for(double centre:{-2.96,-s.length()/2,-s.length()+2.96})
            for(double x:{-1.09,1.09})axle(centre+x);
    }
    return list;
}
Frame Mechanism::pose(double distance)const{
    auto rotate=[](V o,double angle){
        double c=std::cos(angle),s=std::sin(angle);
        return Frame{o,{c,0,-s},{0,1,0},{s,0,c}};
    };
    double angle=distance/radius;
    if(kind==Part::Axle || kind==Part::Driver)return rotate({x,0,radius},angle);
    // The two cranks are quartered. The piston follows the exact projection
    // of a fixed-length connecting rod onto the horizontal crosshead guide.
    angle+=side<0?pi/2:0.;
    double throwLength=.414*radius;
    V pin{x+throwLength*std::cos(angle),side*(kind==Part::CouplingRod?1.047:1.184),radius-throwLength*std::sin(angle)};
    if(kind==Part::CouplingRod)return {pin};
    double a=std::asin((pin.z-radius)/length);
    if(kind==Part::ConnectingRod)return rotate(pin,a);
    return {{pin.x+length*std::cos(a),pin.y,radius}};
}
Model Mechanism::mesh()const{
    Model m;
    if(kind==Part::Axle){
        m=buildAxle();
        for(auto& pair:m.meshes)for(auto& v:pair.second.vertices){
            v.x*=float(radius/.43);v.z*=float(radius/.43);
        }
    }else if(kind==Part::Driver){
        m.tube(Iron,{0,-.975,0},{0,.975,0},.145,20);
        for(int k:{-1,1}){
            auto pt=[&](double a,double r,double y){return V{r*std::cos(a),k*y,-r*std::sin(a)};};
            for(int i=0;i<64;i++){
                double a=i*pi/32,b=(i+1)*pi/32;
                for(double r:{radius,radius-.092})m.quad(r==radius?Silver:Iron,pt(a,r,.64),pt(b,r,.64),pt(b,r,.86),pt(a,r,.86));
                for(double y:{.64,.86})m.quad(Alloy,pt(a,radius,y),pt(a,radius-.092,y),pt(b,radius-.092,y),pt(b,radius,y));
                if(i%4==0)m.beam(Paint,pt(a,.103,.762),pt(a,radius-.06,.762),.073,.096);
            }
            V p=pt(k<0?pi/2:0.,radius*.414,0);
            m.beam(Iron,{0,k*.891,0},p+V{0,k*.891,0},.171,.145);
            m.tube(Silver,p+V{0,k*.87,0},p+V{0,k*1.126,0},.105,24);
        }
    }else if(kind==Part::Piston){
        m.box(Alloy,{},{.275,.154,.212});
        m.tube(Silver,{0,0,0},{1.212,0,0},.054,18);
    }else{
        double x2=kind==Part::CouplingRod?-length:length;
        m.box(Alloy,{x2*.5,0,0},{length,.084,.122});
        m.box(Iron,{x2*.5,side*.044,0},{length-.32,.013,.042});
        for(double p:{0.,x2}){
            m.tube(Silver,{p,-.062,0},{p,.062,0},.135,20);
            m.tube(Iron,{p,0,0},{p,side*.098,0},.081,12);
        }
    }
    return m;
}
namespace {
void coupler(Model& m,double x){
    m.box(Iron,{x,0,.786},{.79,.36,.295});
    m.box(Alloy,{x,0,.808},{.36,.51,.214});
}
void lamp(Model& m,V p,double r,bool tail=false){
    m.tube(Paint,p,p+V{.162,0,0},r*1.3,32);
    m.tube(Stripe,p+V{.16,0,0},p+V{.214,0,0},r*1.086,32);
    m.tube(tail?RedLight:Light,p+V{.213,0,0},p+V{.223,0,0},r,32);
}
void steps(Model& m,double x,double y){
    for(int i=0;i<4;i++)m.box(Alloy,{x,y,.4+i*.223},{.594,.176,.049});
    for(double dx:{-.273,.273})m.box(Iron,{x+dx,y,.732},{.042,.142,.726});
}
void coal(Model& m,double x,double span,double z){
    for(int i=0;i<104;i++){
        double a=(i*43%107)/106.-.5,b=(i*67%109)/108.-.5;
        V p{x+span*.89*a,b*1.973,z-.653*b*b-.42*a*a};
        m.tube(i%6?Rubber:Iron,p,p+V{.117*std::sin(i),.08,.159},.161+i%4*.032,5);
    }
}
}
Model buildSteam(const Spec& s){
    Model m;
    auto g=steamLayout(s.series);
    double L=s.nose(),length=s.length(),r=g.barrel,h=2.425+r*.25,w=s.halfWidth();
    bool tank=s.series==Series::C11,early=s.series==Series::Mogul||s.series==Series::Consolidation;
    double end=tank?L+3.14:L+2.65;
    m.box(Iron,{-end*.5,0,1.095},{end,1.29,.457});
    m.box(Paint,{-.551,0,1.058},{.484,2.64,.386});
    coupler(m,-.013);coupler(m,-length-.281);
    // Smokebox, lagged barrel, inspection cover, locking dogs and hand wheel.
    auto barrel=[&](Surface mat,double a,double b,double radius){m.tube(mat,{-a,0,h},{-b,0,h},radius,64);};
    barrel(Paint,1.38,L+.13,r);
    barrel(Iron,1.19,1.385,r*1.012);barrel(Paint,1.033,1.21,r*.907);
    barrel(Rubber,1.012,1.034,r*.67);barrel(Paint,.982,1.012,r*.637);
    for(double x=1.57;x<L;x+=1.32)barrel(Iron,x,x+.048,r+.022);
    for(int i=0;i<24;i++){
        double a=i*pi/12;
        V p{-1.037,.806*r*std::cos(a),h+.806*r*std::sin(a)};
        m.tube(Alloy,p,p+V{.053,0,0},.032,6);
        auto hub=[&](double q){return V{-.881,.176*std::cos(q),h+.176*std::sin(q)};};
        m.tube(Iron,hub(a),hub(a+pi/12),.023);
        if(i%6==0)m.tube(Silver,{-.903,0,h},hub(a),.013);
    }
    m.box(Stripe,{-.95,0,h+.355},{.081,.695,.215});
    m.box(Rubber,{-.906,0,h+.355},{.017,.659,.178});
    // Raised identification plate using seven-segment brass numerals.
    int number[]={51,62,11,57,58,8620,9600};
    std::string digits=std::to_string(number[int(s.series)-int(Series::D51)]);
    for(int i=0;i<int(digits.size());i++){
        int masks[]={63,6,91,79,102,109,125,7,127,111};
        double y=(i-(digits.size()-1)*.5)*.117+(early?0:.055);
        for(int j=0;j<7;j++)if(masks[digits[i]-'0'] & (1<<j)){
            bool across=j==0||j==3||j==6;
            double dz=j==6?0:j==0?.064:j==3?-.064:j==1||j==5?.032:-.032;
            m.box(Stripe,{-.892,y+(across?0:j==1||j==2?.039:-.039),h+.355+dz},{.012,across?.087:.012,across?.012:.072});
        }
    }
    if(!early){
        for(double z:{h+.29,h+.42})m.box(Stripe,{-.892,-.141,z},{.012,.082,.014});
        m.box(Stripe,{-.892,-.18,h+.355},{.012,.013,.134});
        if(s.series==Series::D51)m.box(Stripe,{-.892,-.099,h+.355},{.012,.013,.127});
    }
    lamp(m,{-1.13,0,h+r+.129},.145);
    auto stack=[&](Surface mat,double z,double top,double rad){m.tube(mat,{-2.28,0,z},{-2.28,0,top},rad,40);};
    stack(Paint,h+r-.11,3.71,.341);stack(Iron,3.58,3.714,.357);
    stack(Paint,3.693,4.123,early?.227:.264);stack(Paint,4.06,4.214,.304);
    stack(Iron,4.197,4.25,.333);stack(Rubber,4.25,4.253,.245);
    for(int i=0;i<(early?1:2);i++){
        double x=-L*(i?.708:.475),z=h+r-.113;
        double size=(s.series==Series::D51?.52:.413);
        m.tube(Paint,{x,0,z},{x,0,z+.412},size,32);
        for(int j=0;j<7;j++)m.tube(Paint,{x,0,z+.412+j*.025},{x,0,z+.439+j*.025},size*std::sqrt(1-j*j/49.),32);
    }
    if(s.series==Series::C57 || s.series==Series::Mogul)
        for(double x=1.62;x<L;x+=2.64)barrel(Stripe,x,x+.028,r+.027);
    if(s.series==Series::D51)m.box(Paint,{-5.98,0,h+r+.062},{4.571,.812,.37});
    for(double y:{-.13,.13})m.tube(Stripe,{-L+.83,y,h+r-.1},{-L+.83,y,4.028},.066,14);
    for(int k:{-1,1}){
        double y=w*k;
        m.box(Paint,{-L*.5-.195,k*1.073,1.724},{L-.529,.643,.118});
        m.box(Silver,{-L*.5-.241,k*1.398,1.732},{L-.647,.019,.052});
        m.tube(Iron,{-1.35,k*(r+.077),h+.147},{-L,k*(r+.077),h+.147},.03);
        for(double x=1.57;x<L;x+=.66)m.tube(Silver,{-x,k*r,h+.147},{-x,k*(r+.11),h+.147},.018,7);
        for(int j=0;j<3;j++)m.tube(j==2?Stripe:Iron,{-2.17,k*(r+.051),1.95+j*.097},{-L,k*(r+.051),1.95+j*.097},.036);
        for(double x:{-.584,-1.491})m.tube(Alloy,{x,k*1.186,1.161},{x,k*1.186,2.136},.031);
        m.tube(Silver,{-.584,k*1.186,2.136},{-1.491,k*1.186,2.136},.025);
        lamp(m,{-.517,k*.913,1.342},.082,true);
        m.tube(Paint,{-1.476,k*1.184,g.radius},{-2.649,k*1.184,g.radius},.347,28);
        for(double dx:{1.502,1.677,2.449,2.61})
            m.tube(Iron,{-dx,k*1.184,g.radius},{-dx-.051,k*1.184,g.radius},.365,28);
        for(double z:{g.radius+.146,g.radius-.146})m.box(Iron,{-3.24,k*1.17,z},{1.4,.12,.072});
        m.tube(Iron,{-1.376,k*1.147,g.radius+.409},{-2.647,k*1.147,g.radius+.409},.175,18);
        if(!early){
            double ox=k*1.256;
            V a{-1.495,ox,2.017},b{-1.495,ox,3.062},c{-2.131,ox,3.46},d{-3.86,ox,3.46},e{-3.86,ox,2.017};
            if(s.series==Series::C57){a.z=2.49;b.z=3.34;c.z=3.55;d.z=3.55;e.z=2.49;}
            if(s.series==Series::C58){a.x=-1.91;b.x=-1.91;c.x=-2.56;d.x=-3.636;e.x=-3.636;}
            if(tank){d.x=e.x=-3.271;d.z=c.z=3.24;a.z=e.z=2.19;}
            m.quad(Paint,a,b,c,d);m.quad(Paint,a,d,e,e);
            if(s.series==Series::C62){
                for(int j=0;j<4;j++)m.beam(Silver,{-1.711-j*.191,ox+k*.018,2.565+j*.079},
                    {-3.257+j*.105,ox+k*.018,2.405+j*.078},.041,.045);
            }
            for(int j=0;j<8;j++){
                V p=a+(e-a)*((j+.5)/8.);
                m.tube(Alloy,p,p+V{0,k*.034,0},.02,8);
            }
            m.tube(Iron,a,b,.043);m.tube(Iron,b,c,.043);m.tube(Iron,c,d,.043);
        }
        if(tank){
            m.box(Paint,{-L*.691,k*.92,2.228},{L*.577,.827,1.133});
            for(double z:{1.751,2.744})m.tube(Alloy,{-L,k*1.339,z},{-L*.404,k*1.339,z},.021);
            m.tube(Iron,{-L*.67,k*1.056,2.791},{-L*.67,k*1.056,2.877},.151,16);
        }
        // Cab side windows and open threshold.
        m.box(Paint,{-L-.481,y,1.781},{.955,.06,1.06});
        m.box(Paint,{-L-.481,y,3.644},{.955,.06,.75});
        m.box(Glazing,{-L-.478,y,2.787},{.908,.044,.971});
        m.box(Paint,{-L-2.414,y,2.621},{.367,.062,2.821});
        m.box(Paint,{-L-1.597,y,3.663},{1.277,.062,.686});
        if(k<0)m.box(Paint,{-L-1.597,y,2.286},{1.266,.062,2.078});
        for(double dx:{.966,2.229})m.tube(Stripe,{-L-dx,y,1.251},{-L-dx,y,3.415},.027);
        m.box(Paint,{-L,k*.764,2.024},{.09,1.391,1.53});
        m.box(Glazing,{-L,k*1.059,3.232},{.052,.643,.872});
        m.box(Paint,{-L,k*.363,3.326},{.109,.763,1.422});
        m.box(Paint,{-L,k*1.417,3.392},{.103,.114,1.344});
        steps(m,-L-1.6,y*.95);
        m.box(Fabric,{-L-1.12,k*.948,1.815},{.491,.61,.145});
        m.box(Oak,{-L-1.325,k*.948,2.121},{.087,.619,.68});
        // Live instrument and steam controls.
        V dial{-L-.191,k*1.041,2.659};
        m.tube(Stripe,dial,dial+V{.173,0,0},.156,36);
        m.tube(Linen,dial-V{.013,0,0},dial,.135,36);
        for(int j=-8;j<=8;j++){
            V v{0,std::sin(j*.264),std::cos(j*.264)};
            m.beam(Iron,dial+v*.119-V{.017,0,0},dial+v*.099-V{.017,0,0},.006,.008);
        }
        for(int j=0;j<3;j++){
            double yy=k*(.481+j*.153);
            m.tube(Stripe,{-L-.091,yy,1.36},{-L-.091,yy,2.901},.028);
            m.tube(Iron,{-L-.111,yy,2.363},{-L-.484,yy,2.49+j*.087},.025);
        }
    }
    m.box(Oak,{-L-1.338,0,1.219},{2.791,w*2,.102});
    m.box(Alloy,{s.door(),(1.79+w)/2,1.243},{1.251,1.79-w,.048});
    m.box(Paint,{-L-1.25,0,3.846},{2.951,w*2,.395});
    m.box(Paint,{-L-2.599,0,2.561},{.084,w*2,2.671});
    m.box(Iron,{-L-.109,0,1.808},{.212,1.08,.963});
    m.box(RedLight,{-L-.224,0,1.802},{.018,.697,.384});
    for(int i=-4;i<=4;i++)m.box(i%2?Light:Iron,{-L-.244,i*.079,1.755},{.024,.034,.316});
    double start=tank?L+2.61:L+2.908,span=length-start-.166,mid=-start-span*.5;
    m.box(Paint,{mid,0,1.672},{span,2.65,1.489});
    for(int k:{-1,1}){
        m.box(Paint,{mid,1.302*k,2.604},{span,.097,.544});
        m.box(Stripe,{mid,k*1.359,1.89},{span,.018,.036});
        for(double x=.12;x<span;x+=.224)m.tube(Alloy,{-start-x,k*1.318,1.252},{-start-x,k*1.341,1.252},.018,6);
    }
    coal(m,mid,span,2.718);
    steamDetails(m,s);
    return m;
}
}

namespace rail {
namespace {
void hood(Model& m,double start,double end,Surface paint,double high,double half){
    double span=end-start,x=-start-span/2;
    m.box(paint,{x,0,(1.21+high)/2},{span,half*2,high-1.21});
    m.box(Alloy,{x,0,high},{span,half*2+.028,.103});
    for(int k:{-1,1}){
        m.box(Stripe,{x,k*(half+.011),1.622},{span,.016,.088});
        for(double a=start+.81;a<end-.57;a+=1.42){
            m.box(Iron,{-a,k*(half+.016),high-.522},{1.13,.03,.741});
            for(int n=0;n<10;n++)m.box(Alloy,{-a,k*(half+.04),high-.84+n*.068},{1.084,.048,.016});
            m.box(Silver,{-a+.685,k*(half+.018),1.991},{.033,.023,1.405});
        }
    }
}
}
void powerUnit(Model& m,const Spec& s){
    double end=s.length(),L=s.nose();
    bool diesel=s.series==Series::DD51,stars=s.series==Series::SevenStars;
    if(diesel){
        hood(m,.452,L,Paint,2.72,.942);
        for(double k:{-1.,1.}){
            m.box(Stripe,{-.44,k*.547,1.619},{.026,.793,.094});
            lamp(m,{-.449,k*.647,2.346},.117);
            for(double x=.51;x<L;x+=1.013)
                m.tube(Silver,{-x,k*1.312,1.27},{-x,k*1.312,2.204},.029);
            m.tube(Silver,{-.49,k*1.312,2.204},{-L,k*1.312,2.204},.031);
            m.tube(Stripe,{-.49,k*1.312,2.204},{-.49,k*.396,2.204},.031);
            m.tube(Iron,{-L+1.32,k*.477,2.71},{-L+1.32,k*.477,3.313},.14,12);
        }
        steps(m,-.768,1.32);steps(m,-.768,-1.32);
    }
    m.box(Iron,{-end/2,0,1.104},{end-.24,2.768,.301});
    double back=L+2.43;
    if(s.series==Series::M250){
        freightBed(m,s,back,false);
        return;
    }
    if(s.series==Series::EH500){
        hood(m,back,end*.5-.39,Paint,3.671,1.58);
        hood(m,end*.5+.39,end-.32,Paint,3.671,1.58);
        for(int i=-4;i<=4;i++)m.box(Rubber,{-end*.5+i*.092,0,2.336},{.055,2.65+i%2*.076,2.289});
    }else hood(m,back,end-.271,Paint,diesel?2.661:3.627,diesel?.954:1.572);
    for(double k:{-1.,1.}){
        if(stars){
            for(int j=0;j<7;j++)m.tube(Stripe,{-L-3.123-j*.112,k*1.609,2.104},{-L-3.63-j*.112,k*1.609,3.43},.025);
            for(double z:{1.582,3.565})m.tube(Stripe,{-back,k*1.61,z},{-end+.27,k*1.61,z},.027);
        }
        if(diesel){
            for(double x=back;x<end-.16;x+=1.017)m.tube(Alloy,{-x,k*1.362,1.23},{-x,k*1.362,2.231},.022);
            m.tube(Alloy,{-back,k*1.362,2.231},{-end+.23,k*1.362,2.231},.025);
        }
        for(double x=-1.17;x>-end+1.3;x-=1.54)m.box(Iron,{x,k*.917,.811},{1.476,.582,.387});
    }
    if(!diesel)for(double x=back+1.533;x<end-1.14;x+=3.31){
        m.tube(Iron,{-x,0,3.62},{-x,0,3.78},.614,36);
        for(int i=-6;i<7;i++)m.box(Alloy,{-x+i*.087,0,3.783},{.014,.784,.016});
    }
    coupler(m,-end-.216);
}
void freightBed(Model& m,const Spec& s,double start,bool trailer){
    double span=s.length()-start;
    m.box(Iron,{-start-span*.5,0,1.019},{span,2.581,.235});
    m.box(Alloy,{-start-span*.5,0,1.149},{span,2.688,.056});
    if(!trailer)coupler(m,-s.length()-.21);
    int count=s.series==Series::M250?1:int(span/4.);
    double pitch=(span-.426)/count;
    for(int i=0;i<count;i++){
        double cx=-start-.213-(i+.5)*pitch;
        Surface paint=s.series==Series::M250?Blue:i%3==1?Body:i%3==2?Paint:Roof;
        m.box(paint,{cx,0,2.41},{pitch-.114,2.425,2.396});
        for(int k:{-1,1}){
            for(double z:{1.262,3.558})m.box(Alloy,{cx,k*1.238,z},{pitch-.081,.091,.123});
            for(double p=.23;p<pitch-.138;p+=.182)m.box(paint,{cx+pitch*.5-p,k*1.229,2.397},{.077,.045,2.131});
            for(double dx:{-.5,.5})m.box(Alloy,{cx+dx*(pitch-.19),k*1.224,2.41},{.115,.142,2.438});
            for(double dy:{-.951,-.267,.267,.951})m.tube(Silver,{cx+k*(pitch*.5-.04),dy,1.302},{cx+k*(pitch*.5-.04),dy,3.494},.026);
            m.box(Shell,{cx+pitch*.5-.586,k*1.266,3.16},{.574,.019,.341});
            m.box(Yellow,{cx+pitch*.5-.448,k*1.267,2.846},{.188,.024,.176});
            for(int n=0;n<7;n++)m.box(Iron,{cx+pitch*.5-.803+n*.068,k*1.285,3.147},{.024,.013,.169});
            if(s.series==Series::M250)for(int j=0;j<3;j++)
                m.beam(Shell,{cx-j*.46,k*1.276,1.492},{cx+1.35-j*.46,k*1.276,3.39},.112,.169);
        }
    }
}
}
