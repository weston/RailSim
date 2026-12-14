#include "Geometry.h"

namespace rail {
namespace {
// The ridge follows local X, the frontage faces local -Y. The foundation
// is embedded in the bank so the lot can be placed on a shallow slope.
void pitch(Model& m,Surface roof,V p,double length,double width,double rise){
    double x=length/2.,y=width/2.;
    for(int side:{-1,1}){
        auto a=p+V{-x,side*y,0}, b=p+V{x,side*y,0};
        auto c=p+V{x*.74,0,rise}, d=p+V{-x*.74,0,rise};
        if(side<0)m.quad(roof,a,b,c,d);
        else m.quad(roof,b,a,d,c);
        m.beam(roof,a,b,.18,.24);
        for(auto [e,f]:{std::pair{a,d},std::pair{b,c}})
            m.beam(roof,e,f,.18,.21);
        a=p+V{side*x,-y,0};b=p+V{side*x,y,0};
        // Split ridge ends make a narrow flat cap where the roof tiles meet.
        c=p+V{side*x*.74,.086,rise};d=p+V{side*x*.74,-.086,rise};
        if(side>0)m.quad(roof,a,b,c,d);
        else m.quad(roof,b,a,d,c);
    }
    m.beam(roof,p+V{-x*.76,0,rise},p+V{x*.76,0,rise},.33,.34);
}

void cottage(Model& m,int style){
    const auto roof=style==1?Rust:Roof;
    const double w=style==0?9.4:11.1,h=style==1?3.3:6.23;
    m.box(Pier,{0,0,-1.33},{w+3.,10.9,3.3});
    m.box(style==2?Linen:Plaster,{0,0,h*.5},{w,7.19,h});
    pitch(m,roof,{0,0,h},w+1.31,8.7,2.29);
    if(style==2)m.box(Timber,{0,-3.65,1.51},{w,.22,3.02});
    for(int side:{-1,1}){
        for(int j=-1;j<=1;j++){
            const auto glass=(j+style==1&&side<0)?DeckLamp:MillGlass;
            for(int i=0;i<(style==1?1:2);i++){
                m.box(Seal,{j*2.98,3.63*side,1.84+2.92*i},{2.18,.29,1.85});
                m.box(glass,{j*2.98,3.8*side,1.84+2.92*i},{1.98,.08,1.68});
            }
        }
        m.box(MillGlass,{side*(w*.5),0,h-1.58},{.22,2.7,1.37});
        m.box(Roof,{0,side*3.9,3.02},{w+1.36,1.68,.24});
        if(style!=1){
            m.box(Timber,{0,side*4.58,3.54},{w,.13,.85});
            m.box(Seal,{0,side*4.58,4.07},{w,.09,.08});
        }
    }
    m.box(Roof,{-.23,-3.91,1.5},{1.53,.36,2.49});
    m.box(Linen,{w*.52,-2.49,.91},{.77,1.22,1.09});
    m.box(Catwalk,{w*.52+.41,-2.49,.91},{.11,.86,.88});
}
void shed(Model& m){
    m.box(Pier,{0,0,-1.56},{58,34,4.2});
    m.box(Siding,{0,0,4.52},{51.,25.,8.98});
    for(int side:{-1,1}){
        m.beam(Zinc,{0,side*13.,8.84},{0,0,11.7},52.,.82);
        for(int n=-2;n<=2;n++){
            m.box(MillGlass,{n*9.6,side*12.54,7.47},{9.,.2,1.54});
            m.box(Iron,{n*9.6,side*12.56,3.23},{7.8,.27,5.88});
            m.box(BeamShadow,{n*9.6,side*12.81,3.11},{7.48,.25,5.35});
            m.box(Hoist,{n*9.6,side*13.6,6.21},{8.,2.22,.34});
            m.box(DeckLamp,{n*9.6,side*14.6,6.11},{2.7,.39,.23});
        }
        m.box(BeamShadow,{side*25.49,0,8.83},{.35,17.,1.96});
    }
}
}

Model buildHarbour(int style){
    Model m;
    if(style<3)cottage(m,style);else shed(m);
    return m;
}
}
