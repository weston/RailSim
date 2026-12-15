#include "Coupler.h"

namespace rail {
namespace {
// Sweep a rounded rectangle into a circular, chamfered socket. The pin
// enters 67 mm at contact and leaves clearance against the back wall.
void couplerFace(Model& m,double height){
    auto outline=[&](double t){
        const double c=std::cos(t),s=std::sin(t);
        auto power=[](double x){return std::copysign(std::pow(std::abs(x),.269),x);};
        auto edge=[&](double x,double y,double z){return V{x,y*power(c),height+z*power(s)};};
        auto circle=[&](double x,double r){return V{x,r*c-.089,height+r*s};};
        return std::array<V,9>{edge(-.108,.198,.145),edge(-.092,.223,.159),
            edge(-.021,.223,.159),edge(-.009,.206,.145),circle(-.009,.079),
            circle(0,.073),circle(0,.058),circle(-.014,.048),circle(-.102,.048)};
    };
    const Surface trim[]={Iron,Iron,Alloy,Alloy,Iron,Silver,Alloy,Iron};
    auto a=outline(0);
    for(int i=1;i<=40;i++){
        auto b=outline(2*pi*i/40);
        for(int j=0;j<8;j++)m.quad(trim[j],a[j],b[j],b[j+1],a[j+1]);
        m.triangle(Seal,{-.102,-.089,height},a.back(),b.back());
        m.triangle(Iron,{-.108,0,height},b[0],a[0]);
        a=b;
    }
}
}
void tightCoupler(Model& m,double h){
    couplerFace(m,h);
    m.tube(Seal,{-.016,.089,h},{-.002,.089,h},.074,20);
    m.tube(Silver,{-.004,.089,h},{0,.089,h},.054,20);
    m.tube(Iron,{-.023,.089,h},{.062,.089,h},.039,18);
    m.tube(Alloy,{.061,.089,h},{.067,.089,h},.032,14);
    for(int k:{-1,1}){
        for(int side:{-1,1}){
            const V p{0,k*.149,h+.098*side};
            m.tube(Iron,p-V{.016,0,0},p-V{.004,0,0},.022,18);
            m.tube(Silver,p-V{.01,0,0},p-V{.002,0,0},.013,6);
        }
    }
}
}
