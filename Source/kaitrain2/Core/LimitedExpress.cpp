#include "Express.h"

namespace rail::express {
namespace {
void rapit(Model& m,const Hull& h,bool rear){
    if(h.s.kansai()){airportFin(m,h,rear);return;}
    const Window w{1.218,2.402,3.556,.024,-.012,.118,.059};
    h.shell(m,w,Paint,Paint);
    h.visor(m,w);
    // The polished ridge runs over the dome. Continue the blade below
    // the drawbar instead of using the exposed coupling of a local train.
    for(int i=0;i<38;i++){
        double z=1.981+i*(h.height-1.981)/38.,t=1.981+(i+1)*(h.height-1.981)/38.;
        double a=.067-.038*ease((z-2.524)/1.363),b=.067-.038*ease((t-2.524)/1.363);
        for(int k:{-1,1})
            m.quad(Silver,h.point(0,z,.084),h.point(k*a,z,.029),h.point(k*b,t,.029),h.point(0,t,.084));
    }
    for(int k:{-1,1}){
        for(int i=0;i<28;i++){
            double a=k*1.65*std::sin(pi*i/56.),b=k*1.65*std::sin(pi*(i+1)/56.);
            auto pt=[&](double v,double z){
                V p=h.point(v,.92);
                p.x-=.342*ease((std::abs(v)-.891)/.75)*unit((.92-z)/.68);
                p.z=z;
                return p;
            };
            m.quad(Paint,pt(a,.185),pt(b,.185),pt(b,.921),pt(a,.921));
            m.quad(Iron,pt(a,.185),pt(b,.185),pt(b,.185)-V{.419,0,0},pt(a,.185)-V{.419,0,0});
            m.beam(Iron,pt(a,.185),pt(b,.185),.047,.054);
        }
        m.quad(Paint,h.point(k*1.65,.92),h.point(k*1.65,.92)-V{.342,0,.735},
            {-3.084,k*1.633,.185},{-3.423,k*1.64,.92});
        // A recessed, riveted channel holds three individual lights.
        h.oval(m,Seal,k*1.328,2.747,.206,1.445,.595,.037,.0,.008*k);
        h.oval(m,Blue,k*1.329,2.747,.179,1.405,.576,.058,.0,.008*k);
        for(int i=0;i<3;i++){
            const double z=2.238+.482*i;
            h.projector(m,k*1.329,z,.081,i?rear?Carmine:Light:rear?RedLight:Carmine,.091);
            h.line(m,Paint,1.396*k,z,1.649*k,z+.045,.033,.091,15);
        }
        h.line(m,Iron,k*.067,.929,k*1.639,.929,.013,.023,27);
        for(int j=0;j<8;j++){
            double y=k*(.215+j*.163);
            V a=h.point(y,.93,.021);
            m.tube(Seal,a,a+V{.047,0,0},.031,7);
            m.tube(Alloy,a+V{.047,0,0},a+V{.059,0,0},.017,6);
        }
        h.line(m,Seal,k*.118,1.002,k*.118,2.315,.016,.016,12);
        for(int i=0;i<6;i++){
            V p=h.point(k*.115,1.137+i*.194,.031);
            m.tube(Alloy,p,p+V{.024,0,0},.019,7);
        }
        // Stamped ribs flow aft into the motor car.
        for(int i=0;i<5;i++){
            const double z=1.152+i*.034;
            V p=h.point(1.65*k,z);
            m.beam(Paint,p,{-h.length,p.y,z},.023,.012);
        }
    }
}
void skyliner(Model& m,const Hull& h,bool rear){
    const Window w{1.243,2.323,3.526,.161,.044,.055,.03};
    h.shell(m,w,Body,Paint);
    h.visor(m,w);
    // Navy arrowhead, folded down from the roof and around the lamps.
    for(int k:{-1,1}){
        auto edge=[&](int j){
            double b=j/26.;
            return 1.04+.367*ease(b)-.427*(1.-ease(b/.774));
        };
        auto stripe=[&](int i,int j){
            double a=i/18.,b=j/26.;
            double y=k*a*edge(j);
            double top=w.lower(y)+.012;
            V p=h.point(y,std::lerp(1.014,top,b),.015);
            return p;
        };
        for(int i=0;i<18;i++)for(int j=0;j<26;j++){
            V a=stripe(i,j),b=stripe(i+1,j),c=stripe(i+1,j+1),d=stripe(i,j+1);
            if(k<0){std::swap(a,b);std::swap(c,d);}
            auto n=[&](V p){return h.normal(p.y,p.z);};
            m.smooth(Paint,a,b,c,d,n(a),n(b),n(c),n(d));
            if(i==17)m.beam(Stripe,stripe(18,j),stripe(18,j+1),.02,.022);
        }
        for(int i=0;i<16;i++){
            double a=k*i*1.414/16.,b=k*(i+1)*1.414/16.;
            // Cover the cheeks between window frame and outer edge.
            if(i>=14)for(int j=0;j<12;j++){
                auto p=[&](double y,int q){
                    return h.point(y,std::lerp(w.lower(y),w.upper(y),q/12.),.014);
                };
                m.quad(Paint,p(a,j),p(b,j),p(b,j+1),p(a,j+1));
            }
            for(int j=0;j<8;j++){
                auto p=[&](double y,int q){
                    return h.point(y,std::lerp(w.upper(y),h.roof(y),q/8.),.019);
                };
                m.quad(Paint,p(a,j),p(b,j),p(b,j+1),p(a,j+1));
            }
        }
        h.oval(m,Seal,.178*k,2.003,.305,.651,.219,.038,k*.037,.034*k);
        for(double z:{1.872,2.125})
            h.projector(m,k*(z<2.?.16:.193),z,.091,rear?RedLight:Light,.061);
        h.line(m,Stripe,k*.217,1.125,k*1.179,1.125,.011,.026);
        h.line(m,Seal,k*1.239,2.506,k*1.239,3.541,.041,.012,12);
        for(int i=0;i<7;i++){
            double z=1.185+i*.037;
            m.box(Seal,{-h.length+.712,k*1.653,z},{.672,.017,.018});
        }
    }
    h.pilot(m,0.,Body,1.096,.345,.019);
    h.line(m,Silver,0.,1.766,0.,2.356,.013,.052,8);
    h.line(m,Iron,0.,1.081,0.,1.749,.011,.026);
    for(int i=0;i<7;i++){
        double z=1.25+i*.049;
        h.sheet(m,Alloy,-.018,.018,z,z+.023,.031);
    }
}

void saphir(Model& m,const Hull& h,bool rear){
    const Window w{1.346,2.314,3.845,.065,-.024,.191,.0};
    h.shell(m,w,Paint,Body);
    h.visor(m,w);
    // The white surround tapers inwards below a dark glass brow and
    // divides around the exposed coupler. Keep the rail-level lamps blue.
    h.mask(m,1.281,.949,2.179,.461,.601,Body);
    h.mask(m,1.338,2.016,2.337,.098,1.184,Seal);
    for(int k:{-1,1}){
        for(int i=0;i<16;i++){
            auto pt=[&](int j,double out){
                double t=j/16.;
                return h.point(k*(1.172+.187*ease(t*3.7)+out),1.954+1.907*t,.025);
            };
            m.quad(Body,pt(i,0.),pt(i,.089),pt(i+1,.089),pt(i+1,0.));
        }
        for(int j=0;j<9;j++){
            auto pt=[&](int q,double t){
                double y=q*.16*k;
                return h.point(y,std::lerp(w.upper(y),h.roof(y),t),.016);
            };
            for(int i=0;i<8;i++)m.quad(Body,pt(j,i/8.),pt(j+1,i/8.),pt(j+1,(i+1)/8.),pt(j,(i+1)/8.));
        }
        const double center=k*1.235;
        h.oval(m,Silver,center,1.408,.581,.279,.57,.016,k*.093,.029*k);
        h.oval(m,Seal,center,1.408,.561,.25,.569,.034,k*.093,.029*k);
        for(int i=0;i<4;i++)
            h.projector(m,k*(1.068+i*.106),1.361+.032*i,.038,rear?RedLight:Light,.048,Iron);
        h.line(m,Seal,.0,1.058,.452*k,1.058,.069,.074);
        h.line(m,Alloy,.246*k,2.196,.757*k,2.208,.016,.019);
        h.line(m,Body,1.425*k,3.714,1.65*k,3.748,.049,.032,17);
        V v=h.point(1.65*k,3.748);
        m.beam(Body,v,{-h.length,k*1.65,3.748},.024,.103);
        // Rhombus set in the bright handrail beside the first side door.
        V p{-h.length+.314,k*1.672,2.237};
        m.quad(Shell,p+V{0,0,.138},p+V{.127,0,0},p-V{0,0,.138},p-V{.127,0,0});
        m.beam(Silver,p-V{0,0,.992},p+V{0,0,1.035},.016,.027);
    }
    h.pilot(m,.493,Paint,.876,.338,.154);
    m.box(Body,{-.322,0,.388},{.351,1.204,.172});
    drawgear(m,h.s);
}
void laview(Model& m,const Hull& h,bool rear){
    const Window w{1.462,1.992,3.528,.211,-.172,.291,.032};
    h.shell(m,w,Paint,Paint);
    h.visor(m,w);
    // Three panes with continuous uprights, upper inset projectors and
    // the maintenance handle following the curve below the windscreen.
    for(int k:{-1,1}){
        h.line(m,Seal,k*.943,w.lower(.943),k*.927,w.upper(.927),.031,.011,16);
        h.line(m,Alloy,k*.943,w.lower(.943),k*.927,w.upper(.927),.011,.039,16);
        h.line(m,Iron,k*.941,w.lower(.941),k*.927,1.227,.008,.011,15);
        h.line(m,Iron,0,1.227,k*.927,1.227,.008,.014,11);
        h.line(m,Alloy,0,1.882,k*.631,1.882,.018,.067,10);
        h.line(m,Silver,0,1.926,k*.631,1.926,.009,.047,10);
        for(int j=0;j<3;j++){
            V v=h.point(k*(.101+j*.214),1.882);
            m.tube(Iron,v,v+V{.066,0,0},.018,7);
        }
        h.projector(m,k*.632,3.358,.075,rear?Seal:Light,.028,Iron);
        h.oval(m,Seal,k*.632,3.358,.237,.228,1.,-.049);
        h.oval(m,Iron,k*.632,3.358,.188,.169,1.,-.064);
        h.line(m,Seal,k*.632,3.361,k*.632,3.481,.086,-.152,4);
        h.line(m,Iron,k*.56,3.373,k*.56,3.47,.013,-.212,4);
        h.line(m,Iron,k*.702,3.373,k*.702,3.47,.013,-.212,4);
        V p{-.309,k*1.031,.912};
        m.box(Rubber,p,{.246,.342,.074});
        m.box(rear?RedLight:Carmine,p+V{.121,0,0},{.032,.281,.041});
        if(rear)m.lamps.push_back({p+V{.137,0,0},.059});
        // Locking points at each side of the snow guard.
        for(double z:{.495,.627,.759}){
            V v{-.461,k*1.135,z};
            m.tube(Silver,v,v+V{.117,.038*k,0},.026,8);
        }
    }
    h.line(m,Iron,0.,1.235,0.,1.996,.011,.016);
    h.pilot(m,.647,Paint,.997,.218,.241);
    m.box(Iron,{-.997,0,.973},{.394,2.229,.173});
    m.box(Paint,{-.534,0,.318},{.368,1.481,.216});
    drawgear(m,h.s);
}
}

void limitedExpress(Model& m,const Hull& h,bool rear){
    switch(h.id){
        case Series::Rapit:rapit(m,h,rear);break;
        case Series::Skyliner:skyliner(m,h,rear);break;
        case Series::Saphir:saphir(m,h,rear);break;
        case Series::Laview:laview(m,h,rear);break;
        default:break;
    }
}
}
