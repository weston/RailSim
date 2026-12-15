#include "Laview.h"
#include "NumberPlate.h"

namespace rail::laview {
namespace {
// The upholstered side wings flow out of the tall back and down
// into the reclining armrests. Follow the slope with the piping.
void wing(Model& m,int k){
    constexpr double front[]={.281,.313,.314,.281,.202,.059,-.034,-.082,-.109,-.139,-.182};
    constexpr double rear[]={-.143,-.21,-.244,-.262,-.275,-.291,-.305,-.318,-.333,-.345,-.349};
    constexpr double height[]={-.099,-.048,.123,.189,.224,.273,.333,.395,.469,.565,.649};
    auto at=[&](int j,bool nose,bool inner){
        const double x=nose?front[j]:rear[j];
        return V{x,k*(inner?.241:.285),height[j]};
    };
    for(int i=0;i<10;i++){
        m.quad(GoldWeave,at(i,true,true),at(i,true,false),at(i+1,true,false),at(i+1,true,true));
        m.quad(GoldWeave,at(i,false,true),at(i,false,false),at(i+1,false,false),at(i+1,false,true));
        for(bool in:{false,true})
            m.quad(GoldWeave,at(i,true,in),at(i,false,in),at(i+1,false,in),at(i+1,true,in));
        if(i>0 && i<7)m.tube(Yellow,at(i,true,false),at(i+1,true,false),.006,5);
    }
    m.tube(Seal,{.216,k*.235,.16},{.216,k*.252,.16},.016,8);
}
}
Model chair(){
    Model m,back;
    // Two-tone seat pan, small adjustable pillow and rounded shoulders.
    upholster(m,SandWeave,{.058,0,-.052},{.258,.244,.081},{.09,.041,.039});
    m.box(Iron,{.013,0,-.148},{.443,.456,.044});
    upholster(back,GoldWeave,{0,0,.349},{.086,.269,.491},{.043,.132,.134});
    upholster(back,GoldWeave,{.082,0,.212},{.044,.242,.231},{.039,.044,.09},false);
    upholster(back,GoldWeave,{.103,0,.673},{.043,.157,.114},{.031,.055,.052});
    for(int k:{-1,1})wing(m,k);
    // The folded table and its latch sit above a black diamond pocket.
    upholster(back,Yellow,{-.095,0,.427},{.024,.209,.149},{.009,.021,.023},false);
    back.box(Bronze,{-.124,0,.571},{.027,.053,.027});
    for(int j=0;j<2;j++){
        const V p{-.121,0,.478-j*.042};
        back.box(Linen,p,{.005,.311,.025});
        for(int i=-3;i<=3;i++){
            back.box(i==-3?Carmine:CabSlate,p+V{-.004,.039*i,0},{.004,.016,.016});
        }
    }
    for(int k:{-1,1}){
        back.tube(Yellow,{-.106,k*.197,-.057},{-.106,k*.197,.421},.013,8);
        back.tube(Seal,{-.138,k*.165,.003},{-.128,k*.165,.184},.006,5);
    }
    back.quad(CocoaWeave,{-.138,-.165,.003},{-.138,.165,.003},{-.128,.165,.177},{-.128,-.165,.177});
    back.tube(Seal,{-.128,-.165,.177},{-.128,.165,.177},.006,6);
    back.tube(Seal,{-.138,-.165,.003},{-.138,.165,.003},.006,6);
    const double a=.143;
    m.mount(back,{{-.158,0,.008},{std::cos(a),0,std::sin(a)},{0,1,0},{-std::sin(a),0,std::cos(a)}});
    return m;
}
namespace {
void doorwayEnd(Model& m,Plan p,double x,bool forward){
    const double dir=forward?-1.:1.;
    if(forward && p.cab()){
        // The electrically opacified glass occupies the full width
        // between two narrow cream posts, right down to the kick plate.
        m.box(Linen,{x,0,1.258},{.089,3.133,.246});
        m.box(Silver,{x,0,1.387},{.092,3.131,.021});
        m.box(Silver,{x,0,3.066},{.095,3.131,.023});
        for(int k:{-1,1}){
            m.box(Linen,{x,k*1.526,2.221},{.093,.088,1.751});
            m.box(Alloy,{x,k*.442,2.221},{.043,.019,1.701});
        }
        m.quad(Glazing,{x,-1.497,1.39},{x,1.497,1.39},{x,1.497,3.058},{x,-1.497,3.058});
        m.box(Silver,{x-.042,-.397,2.089},{.038,.027,.336});
    }else{
        for(int k:{-1,1}){
            m.box(Linen,{x,k*1.038,2.121},{.069,1.061,2.044});
            m.box(Silver,{x,k*.523,2.106},{.078,.046,1.974});
        }
        m.box(Plaster,{x,0,1.351},{.05,.989,.431});
        m.box(Plaster,{x,0,2.983},{.05,.989,.179});
        m.box(CabMist,{x,0,2.232},{.036,.992,1.341});
        m.box(Enamel,{x,.412,2.141},{.069,.051,1.342});
        m.box(Alloy,{x,-.439,2.151},{.067,.057,1.416});
        m.box(Linen,{x,0,1.618},{.052,.989,.021});
    }
    m.box(Linen,{x,0,3.299},{.093,3.143,.458});
    for(int k:{-1,1}){
        V p0{x+dir*.05,k*.317,3.235};
        m.box(CabMist,p0,{.044,.627,.318});
        m.box(CabSlate,p0+V{dir*.022,0,0},{.006,.562,.284});
        numberPlate(m,p0+V{dir*.029,0.,0.},{dir,0,0},{0,dir,0},
            k<0?"LAVIEW":"001",.082,DeckLamp,CabBlue,false);
    }
    numberPlate(m,{x+.056*dir,.763*dir,3.233},{dir,0,0},{0,dir,0},std::to_string(p.car+1),.126,Iron,Linen,false);
}
void deck(Model& m,Plan p){
    if(!p.car || p.car==4){
        double x=!p.car?-15.088:-4.327;
        m.box(Linen,{x,.936,2.275},{3.034,1.223,2.28});
        m.box(CabMist,{x,.309,2.084},{1.153,.062,1.916});
        m.box(Silver,{x+.468,.255,2.031},{.029,.083,.43});
        m.box(Linen,{x+.535,-1.364,1.54},{1.461,.319,.824});
        m.box(Plaster,{x+.535,-1.307,1.964},{1.491,.502,.043});
        m.tube(Enamel,{x+.535,-1.309,1.978},{x+.535,-1.309,2.027},.212,18);
        m.tube(Zinc,{x+.654,-1.417,1.998},{x+.654,-1.417,2.241},.022,8);
        m.tube(Silver,{x+.654,-1.417,2.241},{x+.623,-1.263,2.241},.022,8);
    }
    if(!p.car){
        m.tube(Silver,{-10.264,-1.327,1.971},{-13.327,-1.327,1.971},.031,9);
        for(double x:{-10.264,-11.841,-13.327})
            m.tube(Silver,{x,-1.327,1.971},{x,-1.369,1.146},.024,8);
    }
    double d=p.car==0?17.232:p.rear()?18.103:laview::doorway;
    for(int k:{-1,1}){
        const V b{-d,k*1.471,3.177};
        m.box(Linen,b,{1.328,.163,.32});
        m.box(StripLamp,b+V{0,-.093*k,-.075},{1.034,.021,.059});
        m.box(Yellow,b+V{0,-.093*k,.036},{.247,.025,.025});
    }
}
}
void interior(Model& m,const Spec& s,Plan p,Seating* seats,bool separate){
    const double start=p.cab()?seam:0.,end=s.length(p.car);
    const double span=p.stop()-p.start(),x=-p.start()-.5*span;
    m.box(Carpet,{-.5*(start+end),0,floor-.068},{end-start,3.011,.136});
    m.box(Linen,{-.5*(start+end),0,3.56},{end-start,2.946,.121});
    doorwayEnd(m,p,p.cab()?-partition:.045-p.start(),true);
    doorwayEnd(m,p,-p.stop()-.044,false);
    deck(m,p);
    for(int k:{-1,1}){
        m.box(Linen,{x,k*1.526,1.306},{span,.079,.342});
        m.box(Silver,{x,k*1.477,1.171},{span,.042,.071});
        m.box(Glazing,{x,k*1.142,2.974},{span,.713,.019});
        m.box(Enamel,{x,k*.794,2.975},{span,.056,.06});
        m.tube(Silver,{x+span*.5,k*.798,3.038},{x-span*.5,k*.798,3.038},.011,9);
        m.box(Seal,{x,k*.591,3.411},{span,.121,.034});
        m.box(StripLamp,{x,k*.657,3.379},{span,.097,.067});
        for(int j=0;j<p.rows;j++){
            if(!p.car && j>=6 && k<0)continue;
            const double u=-p.at(j);
            m.box(Linen,{u,k*.797,2.957},{.104,.088,.02});
            m.box(StripLamp,{u,k*.798,2.942},{.058,.039,.009});
            m.box(Zinc,{u,k*1.119,2.981},{.023,.743,.022});
        }
    }
    for(int j=0;j<24;j++){
        auto q=[&](double u,int i){
            const double y=(i-12)*.129;
            return V{x+u*span*.5,y,3.486-.199*y*y};
        };
        m.quad(j==6 || j==17?StripLamp:Linen,q(-1,j),q(-1,j+1),q(1,j+1),q(1,j));
    }
    for(int j=0;j<p.rows;j++){
        const double d=-p.at(j);
        m.box(Alloy,{d,0,3.469},{.061,.644,.021});
        for(int i=-2;i<=2;i++)m.box(Linen,{d+i*.009,0,3.456},{.006,.66,.012});
    }
    const Model fixed=separate?Model{}:chair();
    const double dir=p.rear()?-1.:1.;
    for(int j=0;j<p.rows;j++)for(int i=0;i<4;i++){
        if(!p.chair(j,i))continue;
        const V seat{-p.at(j),p.y(i),floor+.457};
        m.box(Console,seat+V{0.,0.,-.314},{.301,.312,.286});
        m.box(Iron,seat+V{0.,0.,-.199},{.409,.526,.062});
        if(i==1 || i==2){
            auto q=[&](int n){
                const double angle=pi*n/9.;
                const double sign=i==1?1.:-1.;
                return seat+V{-.261*dir,sign*(.164+.139*std::sin(angle)),.693+.092*std::cos(angle)};
            };
            for(int n=0;n<9;n++)m.tube(Plaster,q(n),q(n+1),.018,6);
        }
        if(seats)seats->push_back({seat,p.rear()?-pi:0.});
        if(!separate)m.mount(fixed,{seat,{dir,0,0},{0,dir,0}});
    }
}
}
