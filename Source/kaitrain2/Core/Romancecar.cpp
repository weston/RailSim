#include "Express.h"
#include "NumberPlate.h"

namespace rail::express {
namespace {
// The inner half of each bolster is buried in the upholstery. Keep the
// curved face and end caps only, with normals tangent to the flat trim.
void bolster(Model& m,V a,V b,V out,double radius,int steps){
    V across=(b-a).unit().cross(out);
    auto normal=[&](int i){
        double angle=pi*(double(i)/steps-.5);
        return out*std::cos(angle)+across*std::sin(angle);
    };
    for(int i=0;i<steps;i++){
        V u=normal(i),v=normal(i+1),p=u*radius,q=v*radius;
        m.smooth(Fabric,a+p,a+q,b+q,b+p,u,v,v,u);
        m.triangle(Fabric,a,a+q,a+p);
        m.triangle(Fabric,b,b+p,b+q);
    }
}
void observationLounge(Model& m,const Hull& h,bool red){
    const double len=h.length;
    // The leading row is tucked inside the curved observation window. The
    // deck above it supports the separate, raised driving controls.
    const double first=std::min(1.48,len*.54),last=len-.512;
    const double deck=red?3.172:3.19;
    const double back=std::min(2.856,len*.61),stop=1.214;
    // A stepped ceiling closes the underside of the driver's footwell.
    m.box(Linen,{-len+stop*.5,0,2.945},{stop,2.945,.06});
    m.box(Console,{-len+stop-.033,0,(deck+2.945)/2},{.065,2.942,deck-2.945+.061});
    m.box(Carpet,{-(len+.982)/2,0,1.166},{len-.982,3.026,.105});
    m.box(Console,{-len+(back+stop)*.5,0,deck+.017},{back-stop,2.963,.109});
    m.box(Linen,{-len+(back+stop)*.5,0,deck-.041},{back-stop,2.961,.023});
    // The leading part of the deck curves under the sill. This keeps
    // the two cabin views separate when looking down from the controls.
    for(int i=-18;i<18;i++){
        auto p=[&](int j,bool aft){
            double y=1.623*j/18.;
            return aft?V{-len+stop,y,deck+.064}:h.point(y,red?3.371:3.342,-.126);
        };
        m.quad(Console,p(i,0),p(i+1,0),p(i+1,1),p(i,1));
        m.beam(Rubber,p(i,0),p(i+1,0),.116,.043);
    }
    // Low air outlets on the coaming and a closed top for the side
    // shelves. Fit short workshop noses without pushing through the brow.
    for(int k:{-1,1}){
        if(len>3.951){
            V vent{-len+2.471,k*.829,deck+.169};
            m.box(Rubber,vent,{.319,.651,.057});
            for(int i=-3;i<=3;i++)
                m.box(Iron,vent+V{i*.039,0,.038},{.021,.627,.021});
        }
        m.box(Console,{-len+1.317,k*1.393,deck-.093},{.391,.381,.301});
        m.box(Iron,{-len+1.315,k*1.393,deck+.065},{.397,.392,.023});
    }
    m.box(Oak,{-len+.019,0,2.202},{.058,2.964,1.946});
    for(int k:{-1,1}){
        m.box(Seal,{-len+.064,k*.427,2.22},{.054,.019,1.868});
        m.box(Iron,{-len+back*.5,k*1.352,deck-.074},{back,.117,.034});
        for(int i=0;i<2;i++){
            double y=k*(.535+i*.596);
            for(double x=first;x<=last;x+=1.084){
                if(x<1.451 && i>0)continue;
                // Upholstered bolsters, fabric cushion, linen headrest
                // and wood arm caps. No window textures or flat people.
                m.box(Iron,{-x,y,1.391},{.287,.332,.382});
                m.box(Fabric,{-x,y,1.583},{.549,.523,.146});
                bolster(m,{-x+.274,y-.261,1.583},{-x+.274,y+.261,1.583},{1,0,0},.073,6);
                V base{-x-.177,y,1.604},top{-x-.347,y,2.607};
                m.beam(Fabric,base,top,.486,.139);
                bolster(m,top-V{0,.243,0},top+V{0,.243,0},(top-base).unit(),.0695,6);
                m.beam(Linen,top+V{.088,0,-.206},top+V{.073,0,.027},.371,.039);
                // Recessed folding table with a catch at the top. Leave
                // clearance at the back of the last row for the divider.
                if(x+1.084<=last){
                    const V edge=base+V{-.122,0,.225},lip=edge+V{-.059,0,.343};
                    m.beam(Seal,edge,lip,.401,.023);
                    m.beam(red?Console:Oak,edge+V{-.012,0,.011},lip-V{.008,0,.015},.379,.019);
                    m.box(Silver,lip-V{.027,0,.021},{.017,.078,.049});
                }
                for(int j:{-1,1}){
                    V v{0,j*.242,.0};
                    bolster(m,base+v,top+v,{0,double(j),0},.054,5);
                    m.box(Iron,{-x-.012,j*.249+y,1.711},{.34,.039,.226});
                    m.box(Oak,{-x,j*.249+y,1.842},{.49,.057,.057});
                }
            }
        }
        // The forward grab rail follows the observation glass.
        for(int i=0;i<18;i++){
            auto p=[&](int j,double z){return h.point(k*1.425*j/18.,z,-.088);};
            m.beam(Console,p(i,1.838),p(i+1,1.838),.079,.064);
            m.beam(Silver,p(i,1.866),p(i+1,1.866),.034,.014);
        }
        // The operator's access into the space above the lounge.
        for(int i=0;i<7;i++){
            V v{-len+.61,k*1.189,2.87+.031*i};
            m.box(Console,v,{.341,.036,.017});
        }
    }
}
void gse(Model& m,const Hull& h,bool rear){
    const Window front{1.401,3.487,4.452,-.043,-.274,.123};
    const Window view{1.557,1.811,3.17,.005,-.007,.07};
    h.shell(m,front,Paint,Paint,view);
    h.visor(m,front);
    observationLounge(m,h,true);
    // Split the vermilion light bar from the lounge glass with a
    // continuous brushed rim. The red marker lamps sit by the coupler.
    for(int k:{-1,1}){
        h.oval(m,Iron,1.171*k,3.322,.31,.194,.345,.028);
        h.projector(m,1.169*k,3.324,.074,rear?Seal:Light,.043);
        h.projector(m,k*.957,1.106,.044,rear?RedLight:Carmine,.013,Iron);
        h.line(m,Silver,0.,1.788,1.597*k,1.799,.019,.021,19);
        h.line(m,Alloy,1.582*k,1.792,1.568*k,3.118,.038,.021,11);
        h.line(m,Silver,1.558*k,1.826,1.552*k,3.078,.018,.032,11);
        h.line(m,Body,.981*k,1.279,1.524*k,1.79,.014,.015);
        h.line(m,Body,0.,1.279,.981*k,1.279,.013,.014);
        h.line(m,Stripe,1.571*k,1.795,1.648*k,1.794,.017,.018);
        m.box(Stripe,{-h.length*.572,k*1.661,1.775},{h.length*.854,.018,.026});
    }
    // The low exposed coupling sits in a rectangular pocket.
    h.oval(m,Seal,0.,1.077,1.093,.348,.317,.015);
    numberPlate(m,{-.008,.664,1.603},{1,0,0},{0,1,0},"70000",.093,Shell,Paint,false);
    h.pilot(m,.516,Alloy,.582,.346,.196);
    m.box(Iron,{-.458,0,.442},{.29,1.226,.141});
    drawgear(m,h.s);
}
void vse(Model& m,const Hull& h,bool rear){
    const Window front{1.184,3.521,4.386,-.109,-.198,.087};
    const Window view{1.473,1.949,3.081,.026,-.081,.231};
    h.shell(m,front,Paint,Paint,view);
    h.visor(m,front);
    observationLounge(m,h,false);
    // The VSE has its four projectors down in the removable nose cover.
    for(int k:{-1,1}){
        auto p=[&](double y,double z){return h.point(y*k,z,.024);};
        for(int i=0;i<8;i++){
            double a=i/8.,b=(i+1)/8.;
            m.quad(Seal,p(.529*a,1.188),p(.529*b,1.188),p(.445*b,1.364),p(.445*a,1.364));
        }
        for(double y:{.101,.296})h.projector(m,k*y,1.271,.049,rear?RedLight:Light,.032);
        h.line(m,Alloy,k*.496,1.396,k*.826,.921,.011,.014);
        h.line(m,Alloy,0,1.396,k*.496,1.396,.011,.013);
        h.line(m,Body,k*.496,1.396,k*1.526,2.054,.017,.009,14);
        h.line(m,Stripe,k*1.531,1.957,k*1.65,1.983,.03,.018,12);
        V v=h.point(1.65*k,1.983);
        m.beam(Stripe,v,{-h.length,k*1.65,1.983},.023,.074);
        h.projector(m,1.458*k,3.356,.049,Shell,.037);
    }
    h.pilot(m,0.,Paint,1.197,.546,.128);
    h.line(m,Alloy,-1.009,1.8,1.009,1.8,.011,.014);
}
}
void romancecar(Model& m,const Hull& h,bool rear){
    if(h.id==Series::GSE)gse(m,h,rear);else vse(m,h,rear);
}
}
