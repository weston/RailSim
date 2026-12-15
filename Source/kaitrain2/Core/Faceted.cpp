#include "Express.h"

namespace rail::express {
namespace {
// Recessed matrix of individual lenses, following the rake of the cab.
// The markers occupy just the two outer banks when the train reverses.
void ledArray(Model& m,const Hull& h,double z,double spacing,int half,int rows,bool rear){
    const bool bird=h.id==Series::Hinotori;
    for(int i=-half;i<half;i++)for(int j=0;j<rows;j++){
        const double y=(i+.5+(bird?0.:.236*(j%2)))*spacing;
        const double height=z+.057*(j-(rows-1)*.5);
        const bool marker=std::abs(y)>(half-2)*spacing;
        auto lens=rear?(marker?RedLight:Iron):(marker?Carmine:Light);
        const double radius=bird?.021:.022;
        const auto center=h.point(y,height,.081);
        if(j==rows/2 && marker==rear)m.lamps.push_back({center,.034,h.normal(y,height)});
        auto p=[&](int q,double r,double d){
            double a=q*pi/4.;
            return h.point(y+r*std::cos(a),height+r*std::sin(a),d);
        };
        for(int k=0;k<8;k++){
            m.quad(Iron,p(k,.029,.049),p(k+1,.029,.049),p(k+1,radius,.079),p(k,radius,.079));
            m.triangle(lens,p(k,radius,.079),p(k+1,radius,.079),center);
        }
    }
}
void hinotori(Model& m,const Hull& h,bool rear){
    const Window w{1.202,1.978,3.962,.085,-.083,.109};
    h.shell(m,w,Paint,Seal);
    h.visor(m,w);
    h.mask(m,1.211,1.484,2.037,.083,1.007,Seal);
    h.oval(m,Rubber,0,1.692,1.963,.267,.407,.036);
    ledArray(m,h,1.696,.083,11,2,rear);
    h.line(m,Seal,-1.202,3.197,1.202,3.197,.026,.009,23);
    for(int k:{-1,1}){
        h.line(m,Alloy,k*.964,2.697,k*1.019,3.137,.034,.041,7);
        h.line(m,rear?Iron:Light,k*.969,2.726,k*1.018,3.109,.019,.087,6);
        const double y=k*1.65;
        V b=h.point(y,1.746);
        m.beam(Stripe,b,{-h.length,y,1.747},.025,.062);
        h.line(m,Stripe,1.592*k,1.747,1.65*k,1.747,.025,.022,8);
        // The dark side belt turns into the rising outline of the glass.
        for(int i=0;i<16;i++){
            auto p=[&](int j,double v){
                double z=std::lerp(2.009,3.449,j/16.);
                return h.point(k*std::lerp(1.219,1.257,v),z,.026);
            };
            m.quad(Seal,p(i,0),p(i,1),p(i+1,1),p(i+1,0));
        }
        for(int j=0;j<3;j++){
            V p{-h.length+.321,k*1.668,1.268+.058*j};
            m.box(Body,p,{.289,.017,.029});
        }
        // Inset grey side pocket and the two red cowl sections below it.
        h.line(m,Iron,0,1.009,k*1.638,1.009,.018,.009,20);
    }
    h.oval(m,Rubber,0.,1.054,1.186,.235,.321,.018);
    h.pilot(m,.627,Paint,1.018,.247,.163);
    m.box(Paint,{-.341,0,.357},{.369,1.347,.158});
    m.box(Iron,{-.418,0,.248},{.316,1.536,.053});
    drawgear(m,h.s);
}
void shimakaze(Model& m,const Hull& h,bool rear){
    // The small facet below each side pane houses a pair of lamps. A
    // Y-shaped mullion separates the raised central windscreen from
    // the outer observation windows, right up into the glazed crown.
    const Window w{1.576,1.691,4.013,.0,-.357,.083,0.,0.,.316};
    h.shell(m,w,Body,Paint);
    h.visor(m,w);
    auto trim=[&](double y,double z,double ty,double tz){
        h.line(m,Seal,y,z,ty,tz,.047,.004,11);
        h.line(m,Silver,y,z,ty,tz,.014,.053,11);
    };
    for(int k:{-1,1}){
        // The sill and bezel share the exact break in the folded cheek.
        // A horizontal mask would leave a wedge of white under the glass.
        for(int i=0;i<22;i++){
            auto p=[&](int j,double v){
                double y=j<10?.659*j/10.:.659+.912*(j-10)/12.;
                return h.point(k*y,std::lerp(1.203+.294*y,w.lower(y)+.013,v),.022);
            };
            for(int j=0;j<6;j++){
                double a=j/6.,b=(j+1)/6.;
                m.quad(Seal,p(i,a),p(i+1,a),p(i+1,b),p(i,b));
            }
        }
        trim(.679*k,1.439,.633*k,3.044);
        trim(.633*k,3.044,.738*k,3.329);
        trim(.738*k,3.329,1.134*k,3.746);
        trim(0.,3.326,k*.741,3.326);
        trim(k*.741,3.326,k*1.581,3.183);
        trim(0.,1.197,k*.657,1.398);
        trim(k*.657,1.398,k*1.562,1.67);
        h.line(m,Alloy,0.,1.716,k*.682,1.922,.013,.039,8);
        h.line(m,Alloy,k*.663,.954,k*.679,1.421,.009,.014,4);
        h.oval(m,Iron,k*1.103,1.789,.703,.226,.261,.045,k*.112,.061*k);
        for(double y:{.946,1.229})
            h.projector(m,k*y,1.734+.337*(y-.946),.057,rear?Iron:Light,.056);
        h.line(m,Silver,k*.912,1.913,k*1.469,2.094,.017,.062,8);
        h.line(m,Paint,1.369*k,3.807,1.597*k,3.602,.021,.033,9);
        h.line(m,Stripe,k*1.549,1.825,k*1.65,1.878,.019,.026,8);
        V p=h.point(1.65*k,1.879);
        m.beam(Stripe,p,{-h.length,k*1.65,1.879},.025,.051);
    }
    h.pilot(m,.72,Body,.833,.285,.147);
    m.box(Body,{-.426,0,.328},{.338,1.72,.166});
    for(int k:{-1,1}){
        // Red marker above the exposed coupler, beside the gangway seam.
        h.oval(m,rear?RedLight:Carmine,k*1.161,1.609,.201,.039,.42,.079,.031*k);
    }
    drawgear(m,h.s);
}

void spacia(Model& m,const Hull& h,bool rear){
    // Six sides, including a flat top and a taper toward the number board.
    const Window w{1.326,2.031,3.628,0.,0.,.024,0.,.731,2.047,.418,-.247};
    h.shell(m,w,Paint,Paint);
    h.visor(m,w);
    h.mask(m,.781,1.443,2.054,.034,.519,Seal);
    for(int k:{-1,1}){
        for(int i=0;i<12;i++){
            double a=i/12.,b=(i+1)/12.;
            auto p=[&](double t,double v){
                return h.point(k*(.501+.127*v)*t,1.512+.242*v,.047);
            };
            m.quad(Iron,p(a,0.),p(b,0.),p(b,1.),p(a,1.));
        }
        h.line(m,Seal,0.,1.852,k*.641,1.881,.027,.037,10);
        h.line(m,Iron,0.,1.804,k*.653,1.822,.007,.051,10);
        for(int i=0;i<12;i++){
            auto tip=[&](int q,double a){
                double t=q/12.;
                return h.point(k*(.912+t*.547),3.626-.092*t-.121*a*t,.024);
            };
            m.quad(Seal,tip(i,0),tip(i+1,0),tip(i+1,1),tip(i,1));
        }
        h.line(m,Silver,k*1.087,3.586,1.421*k,3.469,.013,.038,9);
        // The two side panes meet along an inclined white pillar.
        m.beam(Paint,{-h.length+.893,k*1.65,2.042},{-h.length+.727,k*1.65,3.324},.104,.108);
        for(int i=0;i<3;i++){
            V p{-h.length+.194,k*1.656,3.332+i*.039};
            m.box(Alloy,p,{.207,.023,.019});
        }
    }
    ledArray(m,h,1.636,.071,7,3,rear);
    h.pilot(m,.794,Paint,.659,.238,.243);
    m.box(Paint,{-.463,0,.297},{.351,1.742,.119});
    drawgear(m,h.s);
}
}
void faceted(Model& m,const Hull& h,bool rear){
    if(h.id==Series::Hinotori)hinotori(m,h,rear);
    else if(h.id==Series::Shimakaze)shimakaze(m,h,rear);
    else spacia(m,h,rear);
}
}
