#include "Express.h"
#include "NumberPlate.h"

namespace rail::express {
namespace {
void airport(Model& m,const Hull& h,bool rear){
    const Window pane{.982,3.083,4.044,.015,-.112,.123,.0};
    h.shell(m,pane,Body,Body);
    h.visor(m,pane);
    // Black front end, slightly recessed split gangway and an original
    // runway-and-wing motif. The red roof band starts behind the cab.
    h.mask(m,.997,.926,3.088,0.,.881,Stripe);
    h.line(m,Seal,0,.942,0,3.084,.008,.018);
    for(int k:{-1,1}){
        h.line(m,Rubber,k*.86,.951,k*.97,3.103,.016,.014);
        h.line(m,Alloy,k*.883,1.202,k*.993,3.105,.008,.014);
        const double y=k*1.247;
        h.oval(m,Silver,y,2.091,.331,.693,.657,.017,-k*.061,-k*.047);
        h.oval(m,Seal,y,2.091,.305,.659,.662,.032,-k*.061,-k*.047);
        h.projector(m,y-.021*k,2.227,.081,rear?Carmine:Light,.041);
        h.projector(m,y+.018*k,2.002,.105,rear?RedLight:Light,.04);
        h.projector(m,y+.043*k,1.854,.034,rear?RedLight:Carmine,.039,Iron);
        h.line(m,Alloy,k*.914,1.166,k*1.649,1.172,.011,.003,14);
        auto v=[&](double t,double z){return h.point(k*t,z,.031);};
        m.quad(Alloy,v(.025,2.592),v(.724,2.691),v(.816,2.872),v(.512,2.705));
        m.quad(Alloy,v(.025,2.595),v(.423,2.541),v(.353,2.484),v(.017,2.558));
        double x=-h.length*.786;
        m.box(Seal,{x,1.652*k,2.517},{.073,.035,.12});
        m.box(Silver,{x,1.673*k,2.517},{.057,.012,.092});
        m.box(Alloy,{x,1.65*k,1.183},{h.length*.357,.024,.018});
    }
    h.line(m,Shell,0,2.431,0,2.86,.014,.035);
    h.oval(m,Paint,0,2.59,.114,.114,1.,.061);
    numberPlate(m,{.022,0,2.271},{1,0,0},{0,1,0},h.id==Series::E353?"E353":"E259",.181,Shell,Stripe,false);
    for(int i=0;i<6;i++)
        h.sheet(m,Shell,-.012,.012,1.30+.131*i,1.37+.131*i,.026);
    h.pilot(m,.706,Body,.725,.263,.079);
    for(int k:{-1,1})for(int i=0;i<15;i++){
        auto p=[&](int j,double rise){
            double a=j*pi/30.;
            return V{-.183-.73*(1.-std::cos(a)),k*(.717+.912*std::sin(a)),.334+.137*std::sin(a)+rise};
        };
        m.quad(Seal,p(i,0.),p(i+1,0.),p(i+1,.086),p(i,.086));
    }
    drawgear(m,h.s);
}
void sunriseEnd(Model& m,Hull h,bool rear){
    // The quarter window ends just ahead of the inset crew door.
    // Continue the barrel from there in SetoShell.cpp.
    h.length=2.113;
    const Window pane{1.392,2.962,3.817,.038,-.169,.187,.009};
    h.shell(m,pane,Body,Body);
    h.visor(m,pane);
    for(int k:{-1,1}){
        // The centre door is flush. The sloping relief at the corners
        // ends above a pair of round projectors and a red LED strip.
        h.line(m,Alloy,k*.809,1.042,k*.809,2.609,.006,.006);
        h.line(m,Body,k*.837,1.053,k*.837,2.627,.012,.004);
        for(int i=0;i<8;i++){
            auto p=[&](int j){
                const double a=pi*j/16.;
                return h.point(k*(.694+.115*std::sin(a)),2.608+.112*std::cos(a),.008);
            };
            m.beam(Alloy,p(i),p(i+1),.01,.012);
        }
        h.line(m,Alloy,0,2.72,k*.694,2.72,.006,.008);
        for(int j=0;j<2;j++){
            const double y=k*(1.049+j*.263);
            h.projector(m,y,1.421,.097,rear?Iron:Light,.019,j?Iron:Stripe);
        }
        h.oval(m,Iron,k*1.165,1.199,.451,.108,.624,.015);
        h.oval(m,rear?RedLight:Carmine,k*1.165,1.199,.417,.067,.563,.023);
        for(int i=0;i<30;i++){
            auto y=[&](int j){return k*1.65*std::sin(pi*j/60.);};
            h.sheet(m,Paint,y(i),y(i+1),.918,1.039,.004);
        }
        const V p=h.point(k*.324,3.937,.015);
        m.tube(Iron,p,p+V{.03,0,0},.017,10);
    }
    h.line(m,Alloy,0,1.047,0,2.717,.006,.01);
    for(int i=-5;i<=5;i++){
        double w=.411*std::sqrt(1.-i*i/32.),z=2.251+.042*i;
        for(int j=-6;j<6;j++)h.sheet(m,Paint,j*w/6.,(j+1)*w/6.,z-.014,z+.014,.01);
    }
    numberPlate(m,{.009,0,1.886},{1,0,0},{0,1,0},"SUNRISE EXPRESS",.082,Paint,Body,false);
    h.oval(m,Stripe,0,3.954,.284,.095,.733,.023);
    h.oval(m,Seal,0,3.954,.222,.062,.741,.037);
    h.pilot(m,.484,Paint,1.042,.307,.132);
    drawgear(m,h.s);
    // Alloy face plate and two sealed jumper sockets at the bottom.
    m.box(Alloy,{.275,0,.751},{.16,.443,.344});
    m.box(Body,{.294,.036,.752},{.118,.305,.306});
    for(int i=0;i<3;i++)m.beam(Iron,{.373,-.151,.664+.081*i},{.373,.139,.664+.081*i},.017,.013);
}
void sleeper(Model& m,const Hull& h,bool rear){
    if(h.s.seto()){sunriseEnd(m,h,rear);return;}
    const Window pane{1.411,3.133,4.057,-.007,-.223,.139,.029};
    h.shell(m,pane,Body,Body);
    h.visor(m,pane);
    h.line(m,Iron,0,1.06,0,3.022,.009,.008);
    for(int k:{-1,1}){
        h.line(m,Iron,k*.858,1.055,k*.858,2.946,.009,.007);
        h.line(m,Iron,0.,3.022,k*.774,3.022,.009,.007);
        for(int i=0;i<8;i++){
            auto p=[&](int j){
                double a=j*pi/16.;
                return h.point(k*(.774+.084*std::sin(a)),2.946+.076*std::cos(a),.007);
            };
            m.beam(Iron,p(i),p(i+1),.017,.015);
        }
        for(double y:{1.018,1.329})
            h.projector(m,k*y,1.469,.107,rear?Carmine:Light,.039,Stripe);
        h.oval(m,Rubber,k*1.177,1.225,.507,.095,.47,.019);
        h.oval(m,rear?RedLight:Carmine,k*1.177,1.225,.415,.053,.43,.029);
        for(int i=0;i<7;i++){
            double z=2.409+i*.049;
            m.box(Iron,{-h.length+.649,1.652*k,z},{.437,.018,.026});
            m.box(Stripe,{-h.length+.649,1.665*k,z+.017},{.441,.02,.016});
        }
        numberPlate(m,{-h.length+.649,k*1.656,2.214},{0,double(k),0},{-double(k),0,0},"285",.109,Paint,Body,false);
        // Wrap the claret hem around the cheeks into the sill.
        for(int i=0;i<24;i++){
            auto y=[&](int j){return k*1.65*std::sin(pi*j/48.);};
            h.sheet(m,Paint,y(i),y(i+1),.917,1.056,.009);
        }
        const double x0=h.point(k*1.65,.92).x;
        m.box(Paint,{(x0-h.length)*.5,1.649*k,.986},{h.length+x0,.018,.14});
    }
    // Terraced rising sun relief on the centre gangway doors.
    for(int i=-6;i<=6;i++){
        double w=.489*std::sqrt(1.-i*i/47.),z=2.49+.035*i;
        for(int j=-5;j<5;j++)h.sheet(m,Paint,j*w*.2,(j+1)*w*.2,z-.0127,z+.0127,.024);
    }
    numberPlate(m,{.022,0,2.12},{1,0,0},{0,1,0},"SUNRISE",.133,Paint,Body,false);
    h.oval(m,Stripe,0,4.174,.295,.084,.517,.043);
    h.oval(m,Iron,0,4.174,.245,.064,.617,.055);
    h.pilot(m,.551,Paint,.754,.272,.132);
    drawgear(m,h.s);
    // The sleeper has a stowed, light-coloured coupler cover.
    m.box(Alloy,{.165,0,.748},{.121,.412,.326});
    m.box(Shell,{.214,0,.786},{.093,.291,.205});
    m.box(Iron,{.243,0,.69},{.058,.38,.026});
}
}
void highCab(Model& m,const Hull& h,bool rear){
    if(h.id==Series::Sunrise)sleeper(m,h,rear);else airport(m,h,rear);
}
}
