#include "CoachWindow.h"

namespace rail::heritage {
void inset(Model& m,V c,V right,V n,double w,double h,double r,Surface skin,Surface rim,Surface glass,double recess){
    const double b=w*.5-r,t=h*.5-r;
    const double bead=std::min(.012,r*.125);
    auto p=[&](double x,double z,double offset=0.){return c+right*x+V{0,0,z}+n*offset;};
    auto strip=[&](V a,V d,V v,V u){
        m.quad(rim,a+v*(r+bead),a+v*r+n*.009,d+u*r+n*.009,d+u*(r+bead));
        m.quad(rim,a+v*r+n*.009,a+v*(r-bead),d+u*(r-bead),d+u*r+n*.009);
        m.quad(Seal,a+v*(r-bead),a+v*(r-2*bead)-n*recess,d+u*(r-2*bead)-n*recess,d+u*(r-bead));
    };
    // The pane has the same curved corners as the punched opening.
    V depth=n*recess;
    m.quad(glass,p(-b,-t)-depth,p(-b,t)-depth,p(b,t)-depth,p(b,-t)-depth);
    for(double k:{-1.,1.}){
        const V side=right*k,up={0,0,k};
        const V a=p(b*k,t),d=p(b*k,-t),s=p(b,t*k),e=p(-b,t*k);
        strip(a,d,side,side);
        strip(s,e,up,up);
        m.quad(glass,a-depth,d-depth,d-depth+side*(r-2*bead),a-depth+side*(r-2*bead));
        m.quad(glass,s-depth,e-depth,e-depth+up*(r-2*bead),s-depth+up*(r-2*bead));
        for(double j:{-1.,1.}){
            const V o=p(k*b,j*t),square=p(k*w*.5,j*h*.5);
            const int steps=r>.121?8:5;
            auto u=[&](int i){double angle=i*pi/(steps*2.);return side*std::cos(angle)+V{0,0,j*std::sin(angle)};};
            for(int i=0;i<steps;i++){
                V a1=u(i),d1=u(i+1);
                m.triangle(skin,square,o+a1*r,o+d1*r);
                m.triangle(glass,o-depth,o+a1*(r-2*bead)-depth,o+d1*(r-2*bead)-depth);
                strip(o,o,a1,d1);
            }
        }
    }
}
}
