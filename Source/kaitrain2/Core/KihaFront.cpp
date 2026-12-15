#include "Kiha.h"
#include "CabDetail.h"
#include "CoachPanes.h"
#include "NumberPlate.h"

namespace rail::kiha {
namespace {
constexpr double corner=.247,flat=1.65-corner;
void bonnet(Model& m,double x){
    // The round shoulder and the curved end sheet meet at a compound
    // corner, just outside the headlight. Trace both edges to the eave.
    auto cap=[&](double t){
        double a=std::clamp((std::abs(t)-flat)/corner,0.,1.);
        return V{face-corner*(1.-std::sqrt(std::max(0.,1.-a*a))),t,crown(t)};
    };
    double y=-1.65;
    for(int i=1;i<=40;i++){
        double b=i==7?-flat:i==33?flat:1.65*std::sin(pi*(i/40.-.5));
        V p=cap(y),q=cap(b);
        V a={p.x,y,shoulder},c={q.x,b,shoulder};
        if(i==1)m.triangle(Paint,a,c,q);
        else if(i==40)m.triangle(Paint,a,c,p);
        else m.quad(Paint,a,c,q,p);
        if(p.x<face || q.x<face){
            V r={p.x,y,lip},s={q.x,b,lip};
            auto norm=[](V v){return V{v.x-face+corner,v.y-std::clamp(v.y,-flat,flat),0}.unit();};
            auto n=norm(p),w=norm(q);
            m.smooth(Paint,r,s,c,a,n,w,w,n);
            m.smooth(CabGreen,s-w*.059,r-n*.059,a-n*.059,c-w*.059,w*-1,n*-1,n*-1,w*-1);
        }
        m.quad(Paint,p,q,{-x,b,q.z},{-x,y,p.z});
        y=b;
    }
}

void frontWalls(Model& m,bool coupled){
    Model wall;
    panes::Field glass;
    for(int k:{-1,1})glass.light(.945*k,2.797,.879,.791,.106);
    if(coupled){
        for(int k:{-1,1}){
            panes::Field side;
            side.light(.945*k,2.797,.879,.791,.106);
            side.build(wall,1,Paint,CabGreen,[](double){return face;},k<0?-flat:.368,k<0?-.368:flat,
                       lip,shoulder,{},.067,0.,.008);
        }
        m.box(Iron,{face-.019,0,3.214},{.073,.742,.072});
    }else{
        glass.light(0,2.678,.53,.941,.098);
        glass.build(wall,1,Paint,CabGreen,[](double){return face;},-flat,flat,lip,shoulder,{},.067,0.,.008);
    }
    m.mount(wall,{{},{0,-1,0},{1,0,0},{0,0,1}});
    if(coupled)return;
    // The escape door sits inside the bellows. Rubber seals terminate
    // under the hinges. Two foot plates fold upright in the recess.
    for(double z:{1.397,1.936,2.908})
        m.tube(Silver,{face+.035,.339,z},{face+.035,.339,z+.072},.014,8);
    for(double z:{1.184,3.197})m.box(Seal,{face+.004,0,z},{.011,.687,.012});
    for(int k:{-1,1}){
        m.box(Seal,{face+.004,k*.341,2.19},{.015,.011,2.016});
        m.box(Paint,{face+.014,k*.369,2.19},{.023,.041,2.041});
        m.box(Paint,{face+.041,k*.278,1.317},{.031,.038,.274});
    }
    m.box(Silver,{face+.032,-.235,2.038},{.033,.142,.021});
    m.box(Iron,{face+.026,-.292,2.016},{.011,.037,.098});
    m.box(Alloy,{face+.031,0,1.139},{.136,.759,.043});
}

void diaphragm(Model& m,bool coupled){
    // Stack independent folds with a rounded top and cast end flange.
    auto point=[](int j,double r){
        const int corner=j/5;
        double a=(corner-2.)*.5*pi+(j%5)*.125*pi;
        return V{face,(corner==0||corner==3?-.302:.302)+r*std::cos(a),
            (corner<2?1.28:3.108)+r*std::sin(a)};
    };
    auto p=[&](int i,double r,double inset){return point(i%20,r)+V{inset,0.,0.};};
    const double travel=coupled?.24:.163;
    for(int i=0;i<20;i++){
        m.quad(Rubber,p(i,.082,0),p(i,.082,travel),p(i+1,.082,travel),p(i+1,.082,0));
        m.quad(Shadow,p(i,.133,0),p(i+1,.133,0),p(i+1,.133,travel),p(i,.133,travel));
        for(int j=0;j<5;j++){
            double v=(j+.5)*travel/5;
            m.tube(j?Iron:Rubber,p(i,.138,v),p(i+1,.138,v),.014,6);
        }
        m.quad(Rubber,p(i,.145,travel),p(i,.077,travel),p(i+1,.077,travel),p(i+1,.145,travel));
        m.tube(Alloy,p(i,.145,travel),p(i+1,.145,travel),.011,7);
    }
    for(int k:{-1,1}){
        m.box(Seal,{face+travel,.389*k,2.306},{.028,.085,.095});
        for(double z:{1.484,2.217,2.901})m.box(Iron,{face+.011,.462*k,z},{.049,.068,.043});
    }
    m.box(Rubber,{face+travel,0,3.192},{.047,.347,.072});
    m.box(Iron,{face+travel,0,1.18},{.051,.771,.056});
}

void marker(Model& m,int k,bool rear,bool coupled){
    for(bool red:{false,true}){
        V o={face,k*(red?1.097:1.113),red?1.706:3.455};
        double scale=red?.74:1.;
        auto barrel=[&](Surface mat,double from,double to,double r){
            m.tube(mat,o+V{from,0,0},o+V{to,0,0},r*scale,24);
        };
        barrel(Paint,-.062,.052,.169);
        barrel(Iron,.048,.079,.151);
        barrel(Alloy,.076,.093,.141);
        barrel(Seal,.092,.101,.119);
        barrel(Silver,.099,.114,.106);
        const bool on=!coupled && rear==red;
        Surface shade=red?(on?RedLight:Carmine):(on?Light:Alloy);
        barrel(shade,.112,.119,.098);
        if(on)m.lamps.push_back({o+V{.119,0,0},.095*scale});
        if(!red){
            for(int j=-3;j<=3;j++){
                const double w=std::sqrt(.093*.093-j*j*.025*.025);
                m.box(on?Linen:Silver,o+V{.119,j*.025,0},{.002,.0018,w*2});
            }
            for(int j=0;j<6;j++){
                double a=pi*j/3.;
                m.tube(Iron,o+V{.092,.133*std::cos(a),.133*std::sin(a)},
                    o+V{.096,.133*std::cos(a),.133*std::sin(a)},.007,6);
            }
        }
    }
    // Handrail, train-line receptacle and retaining chain.
    for(double z:{1.993,2.167}){
        if(z<2 && k<0)continue;
        for(double y:{.569,1.264})
            m.tube(Paint,{face,y*k,z},{face+.05,y*k,z},.012,7);
        m.tube(Paint,{face+.05,.569*k,z},{face+.05,1.264*k,z},.014,8);
    }
    V cap={face,1.096*k,1.418};
    m.tube(Iron,cap,cap+V{.029,0,0},.106,16);
    m.tube(Paint,cap+V{.021,0,0},cap+V{.077,0,0},.087,16);
    m.tube(Iron,cap+V{.075,0,0},cap+V{.084,0,0},.064,16);
    for(double dy:{-.076,.076})m.box(Alloy,cap+V{.074,dy,.061},{.032,.025,.049});
    auto chain=[&](int i){double t=i/12.;return cap+V{.032+.067*std::sin(t*pi),.107*t,-t*.245};};
    for(int i=0;i<12;i++)m.tube(Iron,chain(i),chain(i+1),.008,5);
    m.box(Alloy,{face+.018,1.205*k,1.166},{.043,.039,.06});
}

void trainline(Model& m,const Spec& s,bool coupled){
    Model coupler;
    drawgear(coupler,s);
    m.mount(coupler,{{face-.219,0,0}});
    for(int k:{-1,1}){
        // Rolled corners on the steel skirt. The bottom return is silver.
        auto pt=[&](int i,double z){
            double x=i==0?face-.046:i==1?face-.137:i==2?face-.346:face-.776;
            double y=i==0?.522:i==1?1.19:i==2?1.38:1.463;
            return V{x+.032*(z-.44),k*y,z};
        };
        for(int j=0;j<3;j++){
            auto p=pt(j,.418),q=pt(j+1,.418),r=pt(j+1,1.045),t=pt(j,1.045);
            m.quad(Zinc,p,q,r,t);
            m.beam(Alloy,p,q,.032,.035);
        }
        for(double y:{.58,.862,1.096})
            m.tube(Alloy,{face-.19,k*y,.948},{face-.026,k*y,.948},.013,6);
        // One end has a double jumper, returned to the gear under the cab.
        for(int j=0;j<(k==1?2:1);j++){
            auto pt=[&](int i){
                double t=i/18.;
                return V{face+.088+(.116+j*.025)*std::sin(t*pi)-.154*t*t,
                         k*(.549+.155*j+.083*std::sin(t*pi)+.377*(.5-.5*std::cos(t*pi))),
                         1.184-.444*std::sin(pi*t)-.397*t-.033*j};
            };
            m.box(Paint,{face+.031,k*(.549+.155*j),1.182},{.065,.134,.15});
            m.tube(Iron,{face+.022,k*(.549+.155*j),1.182},pt(0),.061,10);
            for(int i=0;i<18;i++)m.tube(i==1||i==16?Alloy:Rubber,pt(i),pt(i+1),i==1||i==16?.036:.027,8);
        }
    }
    if(coupled){
        m.box(Iron,{-.086,0,.766},{.171,.261,.189});
        m.box(Zinc,{-.155,0,1.212},{.309,.746,.051});
    }
}
}

void front(Model& m,const Spec& s,bool rear,bool coupled){
    bonnet(m,s.nose());
    frontWalls(m,coupled);
    diaphragm(m,coupled);
    trainline(m,s,coupled);
    const auto b=headboard(s);
    m.box(Paint,b.center-V{.054,0,0},{.104,b.width+.108,b.height+.094});
    m.box(Iron,b.center-V{.021,0,0},{.031,b.width+.049,b.height+.042});
    m.box(Seal,b.center-V{.011,0,0},{.016,b.width+.012,b.height+.012});
    if(!coupled)destination(m,"LOCAL",b.center.x-.029,b.center.z,.024);
    else m.box(Linen,b.center-V{.006,0,0},{.01,b.width-.035,b.height-.038});
    m.box(Paint,b.run-V{.046,0,0},{.067,b.runWidth+.074,b.runHeight+.066});
    if(!coupled)numberPlate(m,b.run-V{.009,0,0},{1,0,0},{0,1,0},"452",.086,Shell,Seal,false);
    m.box(Carpet,{-(s.nose()+.365)*.5,0,1.17},{s.nose()-.365,3.099,.133});
    m.box(Seal,{-(s.nose()+.365)*.5,0,1.069},{s.nose()-.365,3.112,.136});
    m.box(Shell,{-(s.nose()+.334)*.5,0,3.31},{s.nose()-.334,3.029,.073});
    for(int k:{-1,1}){
        marker(m,k,rear,coupled);
        const double y=k*1.65;
        panes::Field side;
        side.light(.785,2.806,.309,.785,.134);
        side.light(1.49,2.575,.426,.969,.079);
        side.build(m,k,Paint,CabGreen,[](double){return 1.65;},.497,s.nose(),lip,shoulder,{},.094);
        m.box(Paint,{-1.49,y,3.211},{.872,.068,.037});
        for(int dx:{-1,1}){
            m.box(Seal,{-1.49+dx*.322,y,2.173},{.016,.021,1.923});
            m.box(Seal,{-1.49,y,2.173+dx*.962},{.656,.021,.016});
            m.tube(Paint,{-1.49+dx*.381,y,1.32},{-1.49+dx*.381,y+.062*k,1.32},.014,7);
            m.tube(Paint,{-1.49+dx*.381,y,2.11},{-1.49+dx*.381,y+.062*k,2.11},.014,7);
            m.tube(Paint,{-1.49+dx*.381,y+.062*k,1.32},{-1.49+dx*.381,y+.062*k,2.11},.014,7);
            m.tube(Zinc,{-1.49+dx*.166,y-.124*k,.489},{-1.49+dx*.166,y-.124*k,1.084},.015,7);
        }
        m.box(Alloy,{-1.293,y+.026*k,1.973},{.155,.043,.021});
        m.box(Iron,{-1.244,y+.01*k,1.921},{.052,.018,.137});
        for(double z:{.493,.812,1.199})
            m.box(Alloy,{-1.49,y-.111*k,z},{z>1?.603:.364,.114,.031});
        m.box(Seal,{-1.121,1.043*k,3.248},{1.161,.866,.021});
        m.box(CabGreen,{-.659,.784*k,3.254},{.692,1.435,.066});
        m.tube(Alloy,{-.412,.549*k,3.179},{-.412,1.395*k,3.179},.019,9);
    }
    // Separate passenger saloon from the cab, with glazing across
    // the door and small fanlight, plus a wide observation pane.
    Model wall;
    panes::Field partition;
    partition.light(-.97,2.662,.869,.713,.057);
    partition.light(-.09,2.547,.572,.792,.061);
    partition.light(.926,2.773,.413,.385,.018);
    auto plane=[&](double){return -s.nose()+.065;};
    if(coupled){
        for(int k:{-1,1}){
            panes::Field panel;
            panel.light(.966*k,2.719,.597,.514,.061);
            panel.build(wall,1,CabGreen,Shell,plane,k<0?-1.559:.409,k<0?-.409:1.559,floor,3.304,{},.065);
            m.box(CabGreen,{-s.nose()+.042,.423*k,2.228},{.086,.032,1.975});
        }
        m.box(Shell,{-s.nose()+.039,0,3.236},{.076,.841,.119});
    }else partition.build(wall,1,CabGreen,Shell,plane,-1.559,1.559,floor,3.304,{},.065);
    m.mount(wall,{{},{0,-1,0},{1,0,0},{0,0,1}});
    if(!coupled)for(double side:{-.45,.272}){
        m.box(CabGreen,{-s.nose(),side,2.235},{.026,.034,1.991});
        m.box(Alloy,{-s.nose(),-.09,2.234+(side>0?.99:-.989)},{.031,.754,.032});
    }
    if(!coupled)m.box(Silver,{.037-s.nose(),-.408,2.028},{.186,.029,.134});
    if(coupled){
        // A stowed driver's seat and unpowered gauge faces. No raycast
        // handles, extra gauge atlas or glow at either inner end.
        m.box(CabGreen,{-.805,.968,1.907},{.787,1.091,1.369});
        m.box(Rubber,{-1.082,.968,2.534},{.333,1.081,.286});
        m.box(CabGreen,{-1.082,.968,2.681},{.356,1.108,.047});
        for(int i=0;i<4;i++){
            V p={-1.218,.565+.258*i,2.532};
            m.tube(Iron,p,p-V{.074,0,0},.111,16);
            m.tube(Shell,p-V{.074,0,0},p-V{.076,0,0},.089,16);
            m.beam(Iron,p-V{.077,0,0},p-V{.077,.052,.057},.007,.007);
        }
        m.tube(Iron,{-1.682,.819,1.229},{-1.682,.819,1.689},.092,12);
        m.box(IndigoWeave,{-1.682,.819,1.715},{.426,.548,.131});
        m.box(IndigoWeave,{-1.918,.819,2.018},{.141,.548,.524});
    }
}
}
