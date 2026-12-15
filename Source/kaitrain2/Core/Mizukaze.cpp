#include "MizuProfile.h"
#include "CoachPanes.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail::mizu {
namespace {
using panes::Field;
void sash(Model& m,Plan p,int k,double d){
    const double a=d-p.gate()*.5,b=d+p.gate()*.5;
    Field f;
    f.light(d,2.469,.153,1.178,.081);
    f.build(m,k,Paint,CherryWood,width,a+.013,b-.013,floor,3.182,bends(),.089,-.007,.023);
    for(double x:{a+.011,b-.011}){
        for(int i=0;i<4;i++){
            double z=floor+i*.204,h=z+.204;
            m.tube(Seal,{-x,k*(width(z)-.017),z},{-x,k*(width(h)-.017),h},.019,6);
        }
        m.box(Seal,{-x,k*1.638,2.555},{.031,.032,1.243});
    }
    m.box(Alloy,{-d,k*1.526,floor+.029},{p.gate()-.031,.04,.048});
    m.box(Seal,{-d,k*1.642,3.158},{p.gate()-.027,.022,.032});
}
void threshold(Model& m,Plan p,int k,double d){
    m.box(Silver,{-d,k*1.453,floor-.023},{p.gate()+.102,.327,.039});
    m.box(Stripe,{-d,k*1.282,floor+.003},{p.gate()+.015,.055,.008});
    m.box(DeckLamp,{-d,k*1.421,3.189},{p.gate()-.047,.044,.024});
    for(int j:{-1,1}){
        const double x=-d+j*(p.gate()*.5+.027);
        m.box(Body,{x,k*1.507,2.13},{.051,.051,2.023});
    }
}
// A pair of cast wings over the spaced name. The stops, mounting bolts
// and class digits have relief, so the sun can trace them at a glancing angle.
void badge(Model& m,int k,double d,double z,double scale){
    V c{-d,k*1.656,z};
    V right{-double(k),0.,0.};
    for(int n:{-1,1}){
        auto q=[&](double x,double h){return c+V{x*n*scale,0.,h*scale};};
        for(int i=0;i<3;i++){
            m.beam(Stripe,q(-.038,.264-.116*i),q(.41-.072*i,-.16),.016,.026*scale);
            m.beam(Stripe,q(.24-.026*i,.011-i*.037),q(.635-.076*i,.011-.037*i),.016,.023*scale);
        }
    }
    numberPlate(m,c+V{0.,0.,-.286*scale},{0.,double(k),0.},right,"MIZUKAZE",.087*scale,Stripe,Paint,false);
}
void band(Model& m,int k,double a,double b,double z=1.846){
    if(a>=b)return;
    m.box(Stripe,{-(a+b)*.5,k*(width(z)+.003),z},{b-a,.011,.071});
    m.box(Body,{-(a+b)*.5,k*(width(z)+.001),z-.043},{b-a,.008,.013});
}
void royal(Field& f,Plan p,int k){
    if(k>0){
        if(p.mixed()){
            f.light(1.09,2.432,.841,.906);
            for(double d:{4.465,6.614,10.914,13.374})f.light(d,2.598,1.908,1.208);
        }else{
            for(double d:{4.573,7.413,13.523,16.411})f.light(d,2.545,2.343,1.134,.111);
        }
    }else if(p.mixed()){
        f.light(1.12,2.528,.82,.813);
        for(double d:{3.399,7.639}){
            f.light(d,2.581,1.326,1.198,.104);
            f.light(d+1.393,2.722,.336,.811,.077);
        }
        f.light(12.719,2.552,2.013,1.247,.101);
        f.light(15.306,2.567,.444,.876,.096);
    }else{
        for(int i=0;i<3;i++){
            double d=p.sleeper(i),sign=i==2?-1.:1.;
            f.light(d,2.541,2.157,1.195,.108);
            f.light(d+1.501*sign,2.702,.551,.884,.071);
            f.light(d+2.796*sign,2.535,.455,.792,.079,SandWeave);
        }
    }
}
void ballroom(Field& f,Plan p,int k){
    if(p.dining()){
        for(int i=0;i<4;i++)f.light(1.719+2.405*i,2.595,2.163,1.287,.102);
        if(k<0){
            for(int i=0;i<5;i++)f.light(10.446+1.243*i,2.252,.76,1.948,.09);
        }else f.light(13.477,2.912,2.745,.437,.065);
    }else{
        if(k<0){
            for(int i=0;i<4;i++)f.light(4.028+1.889*i,2.563,1.731,1.231,.101);
        }else{
            f.light(5.056,2.595,3.43,1.263,.121);
            f.light(8.071,2.595,2.158,1.263,.121);
            f.light(10.353,2.559,1.551,1.222,.101);
        }
    }
}
void privateCar(Field& f,int k){
    f.light(3.819,2.583,1.373,1.247,.094);
    if(k>0){
        for(int i=0;i<4;i++){
            const double x=6.243+i*1.686;
            f.light(x,2.864,1.506,.789,.088);
            f.light(x,3.644,1.506,.607,.065);
        }
        f.light(15.923,2.549,2.607,.664,.125);
        f.light(15.923,3.728,2.607,.481,.075);
    }else{
        f.light(6.571,2.964,.344,.542);
        for(double d:{9.806,11.779})f.light(d,3.031,1.538,.472,.086);
        f.light(15.912,2.994,2.47,.397,.101);
    }
}
void coach(Model& m,const Spec& s,Plan p,int k,Doors* doors){
    const double d=-entryCenter(s,Car::Coach,0,p.car);
    Field f,empty;
    if(p.suite())privateCar(f,k);
    else if(p.mixed() || p.royal())royal(f,p,k);
    else ballroom(f,p,k);
    // A window behind the wide door on car 4 belongs to the crew area.
    Field back;
    if(p.mixed())back.light(19.754,2.612,.591,.724,.059);
    const bool far=aftOnly(s,p.car);
    const double a=d-.5*p.gate(),b=d+.5*p.gate(),low=p.suite()?.961:floor;
    const auto lining=p.suite()?CamphorWood:CherryWood;
    (far?f:empty).build(m,k,Paint,lining,width,0.,a,low,spring,bends());
    (far?back:f).build(m,k,Paint,lining,width,b,p.end(),low,spring,bends());
    empty.build(m,k,Paint,lining,width,a,b,3.182,spring,bends());
    sash((doors && k>0)?(*doors)[0]:m,p,k,d);
    threshold(m,p,k,d);
    if(p.suite())empty.build(m,k,Paint,CherryWood,width,a,b,low,floor,bends());
    band(m,k,.251,a-.087);band(m,k,b+.087,p.end()-.251);
    const double offset=p.lounge()?12.886:p.suite()?6.182:10.571;
    if(k>0 && p.royal())badge(m,k,offset,2.63,1.696);
    if(p.lounge())badge(m,k,offset,2.565,1.838);
    if(p.suite() && k<0)badge(m,k,5.83,2.446,1.218);
    if(p.suite())for(int j=0;j<2;j++){
        V at{-7.517-2.958*j,k*1.56,1.353};
        m.box(Body,at,{.646,.017,.36});
        for(int n=-6;n<=6;n++)m.box(Paint,at+V{.046*n,k*.013,0.},{.029,.015,.366});
    }
}

void lookout(Model& m,Plan p,int k){
    Field windows;
    windows.cut({{4.455,1.927},{4.626,1.927},{4.626,3.061},{4.455,3.006}},.08);
    for(int i=0;i<4;i++){
        const double x=p.gallery(i);
        windows.light(x,2.806,1.27,.486,.11);
        if(i)windows.light(x,3.588,1.276,.709,.101);
        else windows.cut({{x-.604,3.256},{x+.632,3.256},{x+.632,3.886},{x+.394,3.886},{x-.604,3.431}},.153,5);
        // Locators for removable generator access panels below the high floor.
        for(int n:{-1,1}){
            const double d=x+n*.635;
            for(int j=0;j<4;j++){
                auto at=[&](double u){return V{-d,k*(width(u)+.004),u};};
                m.beam(Body,at(1.18+.246*j),at(1.426+.246*j),.011,.011);
            }
            double z=1.672+n*.492;
            m.box(Body,{-x,k*(width(z)+.006),z},{1.262,.011,.013});
            m.box(Seal,{-x+n*.384,k*1.648,1.739},{.29,.018,.026});
        }
    }
    windows.light(13.363,2.856,1.54,.366,.093);
    windows.build(m,k,Paint,Seal,width,join,p.end(),floor,spring,bends());
    // Tapered crew hatch follows the line of the rails above it.
    Field hatch;
    hatch.cut({{4.469,1.946},{4.611,1.946},{4.611,3.044},{4.469,2.986}},.067);
    hatch.build(m,k,Paint,Seal,width,4.27,4.991,floor,3.063,bends(),.089,.012,.003);
    for(int n:{-1,1}){
        const double d=4.629+n*.359;
        double cap=3.193+n*.123;
        m.tube(Seal,{-d,1.626*k,1.17},{-d,1.665*k,cap},.017,7);
        m.tube(Silver,{-d,1.669*k,1.577},{-d,1.669*k,2.796},.011,7);
    }
    m.tube(Seal,{-4.27,1.662*k,3.07},{-4.985,1.664*k,3.317},.026,7);
    m.box(Alloy,{-4.628,1.586*k,1.129},{.673,.092,.047});
    for(int j=0;j<3;j++)m.box(Silver,{-4.651,k*1.41,1.044-.161*j},{.413,.166,.03});
    for(double z:{1.666,2.144}){
        m.box(Seal,{-4.354,k*1.665,z},{.147,.036,.091});
        m.box(Silver,{-4.361,k*1.693,z+.022},{.128,.023,.028});
    }
    band(m,k,5.183,20.265);
    badge(m,k,3.706,2.528,.574);
    numberPlate(m,{-16.57,k*1.664,2.357},{0.,double(k),0.},{-double(k),0.,0.},"MIZUKAZE",.174,Stripe,Paint,false);
    for(int j=0;j<7;j++)
        m.box(Body,{-18.65-.121*j,k*1.658,2.336},{.034,.023,.665});
}
void equipment(Model& m,Plan p){
    const double last=p.end(),a=p.cab()?1.94:0.;
    // The waist curls under the sill. The high floor of the observation
    // cars leaves more room for air intakes and battery maintenance.
    for(int k:{-1,1}){
        double b=p.cab()?join:0.;
        if(!p.suite())m.quad(Paint,{-b,k*width(.961),.961},{-last,k*width(.961),.961},
            {-last,k*width(floor),floor},{-b,k*width(floor),floor});
        if(!p.suite())m.box(Body,{-(a+last)*.5,k*1.461,.965},{last-a,.161,.069});
        if(p.suite()){
            m.box(Paint,{-10.15,k*1.509,.691},{10.942,.097,.562});
            m.box(Body,{-10.15,k*1.455,.285},{10.84,.12,.259});
            m.box(Iron,{-10.15,k*1.39,.138},{10.837,.285,.067});
            continue;
        }
        for(int i=0;i<6;i++){
            double x=-5.984-i*1.681-(p.cab()?.385:0.);
            const bool fan=p.motor() && (i==0 || i==1 || i==4 || i==5);
            const double w=i==3?1.383:1.62;
            m.box(Iron,{x,k*.841,.632},{w,1.171,.662});
            m.box(fan?Alloy:Zinc,{x,k*1.445,.63},{w-.058,.058,.584});
            for(int n:{-1,1}){
                m.box(Iron,{x+n*(.5*w-.071),k*1.48,.64},{.035,.024,.62});
                for(double z:{.39,.867})
                    m.tube(Silver,{x+n*(.5*w-.071),k*1.473,z},{x+n*(.5*w-.071),k*1.501,z},.017,7);
            }
            if(fan){
                m.box(Iron,{x,k*1.491,.614},{1.336,.023,.427});
                for(int n=-6;n<=6;n++)
                    m.box(Zinc,{x,k*1.515,.615+n*.031},{1.333,.032,.013});
            }else{
                m.box(Iron,{x+.247,k*1.487,.871},{.331,.069,.082});
                m.box(Enamel,{x+.247,k*1.524,.876},{.176,.013,.033});
                for(int n:{-1,1})
                    m.box(Alloy,{x-.161+n*.063,k*1.49,.61},{.042,.027,.077});
            }
        }
    }
    if(p.suite()){
        // Leave a well under the private saloon for the through passage.
        for(int j:{-1,1})m.box(Iron,{-10.15+j*7.796,0.,.984},{4.708,2.902,.181});
        m.box(Iron,{-10.15,-.556,.73},{10.89,1.782,.561});
        return;
    }
    m.box(Iron,{-(a+last)*.5,0,.978},{last-a,2.895,.111});
    m.box(Body,{-(a+last)*.5,0,1.056},{last-a,3.042,.048});
    if(p.motor())for(int n:{-1,1}){
        double x=-10.13+n*2.567;
        m.tube(Iron,{x-1.271,0.,.592},{x+1.271,0.,.592},.349,11);
        m.tube(Alloy,{x-.466,0.,.592},{x-.372,0.,.592},.366,11);
        m.tube(Iron,{x,0.,.438},{x,0.,.23},.16,9);
    }
}
void cooler(Model& m,double d,double length,double span,bool small){
    // Angled edges on the air-conditioners, perforated grilles on the
    // fan housings and a separate pair of recessed side intake slots.
    V c{-d,0.,3.863};
    m.box(Seal,c,{length,span,.169});
    m.box(Zinc,c+V{0.,0.,.098},{length-.074,span-.071,.047});
    m.box(Alloy,c+V{0.,0.,.133},{length-.161,span-.154,.038});
    for(int k:{-1,1}){
        for(int n=0;n<9;n++)
            m.box(Body,c+V{length*(n-4)*.096,k*(span*.5-.032),.045},{length*.046,.047,.082});
        if(k<0 && small)continue;
        V x=c+V{(small?0.:k*.237*length),0.,.155};
        const double r=small?.282:.41;
        m.tube(Body,x,x+V{0.,0.,.021},r,22);
        for(int i=-6;i<=6;i++){
            double a=i*.143;
            m.box(Alloy,x+V{r*a,0.,.026},{.017,2*r*std::sqrt(1.-a*a),.018});
        }
    }
}
void roofSkin(Model& m,Plan p){
    const double a=p.cab()?join:0.,b=p.end(),start=p.cab()?11.793:p.suite()?12.44:.172;
    for(int k:{-1,1}){
        auto lid=[&](double x,double z){return V{-x,k*capRun,z};};
        for(int n=0;n<9;n++){
            auto pt=[&](double x,int i){
                double y=k*capRun*i/9.;
                return V{-x,y,top(y)};
            };
            auto normal=[&](int j){return V{0.,k*.225*j/9.,1.}.unit();};
            int u=k>0?n:n+1,v=k>0?n+1:n;
            m.smooth(Paint,pt(a,u),pt(a,v),pt(start,v),pt(start,u),normal(u),normal(v),normal(v),normal(u));
        }
        m.quad(Iron,lid(start,3.86),lid(start,spring),lid(b,spring),lid(b,3.86));
        m.tube(Body,lid(start,3.938),lid(b,3.938),.022,7);
    }
    m.box(Iron,{-(start+b)*.5,0.,3.828},{b-start,capRun*2,.085});
    m.box(Body,{-start,0.,3.91},{.041,1.452,.212});
    m.box(Paint,{.042-b,0.,3.937},{.079,1.463,.122});
}
}
void body(Model& m,const Spec& s,int car,Doors* doors,Seating* seats,bool separate){
    Plan p{car};
    for(int k:{-1,1}){
        if(p.cab())lookout(m,p,k);
        else coach(m,s,p,k,doors);
    }
    roofSkin(m,p);
    equipment(m,p);
    gangwayEnd(m,s,crown,false,roleOf(s,car),Paint);
    if(p.cab() && !(separate && car==9))m.mount(balconyDoor(false),{});
    interior(m,p,seats);
}
void roof(Model& m,int car){
    Plan p{car};
    if(p.suite()){
        for(double d:{14.431,18.123})cooler(m,d,3.183,1.337,false);
        return;
    }
    if(p.motor()){
        for(int k:{-1,1}){
            const double d=p.cab()?16.086+k*2.209:10.15+k*6.698;
            cooler(m,d,3.642,1.396,false);
            if(!p.cab())for(int j=0;j<2;j++){
                double x=10.15+k*(.934+2.062*j);
                m.box(Zinc,{-x,0.,3.89},{1.929,1.321,.101});
                m.box(Iron,{-x,0.,3.949},{1.738,1.118,.04});
                for(int n=-8;n<=8;n++)
                    m.box(Alloy,{-x+n*.095,0.,3.98},{.054,1.107,.022});
            }
        }
    }else for(int i=0;i<5;i++){
        cooler(m,1.382+i*4.39,1.459,1.224,true);
        if(i<4)m.box(Body,{-3.58-i*4.391,0.,3.929},{2.717,1.325,.126});
    }
}
}
