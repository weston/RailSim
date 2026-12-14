#include "CabDetail.h"

namespace rail::desk {
Frame plane(V center,double yaw,double rake){
    V normal{std::cos(yaw),-std::sin(yaw),0};
    return {center,normal*std::cos(rake)-V{0,0,std::sin(rake)},
            {std::sin(yaw),std::cos(yaw),0},V{0,0,std::cos(rake)}+normal*std::sin(rake)};
}

void masterStand(Model& m,V base,Surface paint){
    m.box(paint,base,{.264,.365,.049});
    m.box(Seal,base+V{0,0,.015},{.235,.183,.041});
    m.box(Rubber,base+V{0,0,.036},{.189,.068,.015});
    for(int i=-5;i<=5;i++)m.box(i==0?Yellow:Shell,base+V{.019*i,.132,.025},{.004,.026,.003});
}

void keys(Model& m,V center,int n,bool dark){
    m.box(Seal,center,{.09,.069*n+.012,.017});
    for(int i=0;i<n;i++){
        const V at=center+V{0,.069*(i-.5*(n-1)),.011};
        m.box(Iron,at,{.074,.061,.018});
        m.box(dark?Rubber:Alloy,at+V{0,0,.012},{.057,.05,.017});
        m.box(i==1?Display:i==0?Yellow:Silver,at+V{.008,0,.021},{.01,.033,.003});
    }
}

void indicator(Model& m,V p,Surface color){
    m.tube(Rubber,p+V{.008,0,0},p-V{.006,0,0},.026,12);
    m.tube(Silver,p-V{.006,0,0},p-V{.011,0,0},.023,12);
    m.tube(color,p-V{.011,0,0},p-V{.018,0,0},.019,12);
}

// A monitor with inset glazing, removable side rails, screen keys and
// a row of engraved legends. +Y faces left when seated at the controls.
void screen(Model& parent,const Frame& plane,int n,double width,bool narrow,bool covered){
    double w=std::min(width*.5-.011,narrow?.213:.246);
    const double h=narrow?.108:.125;
    Model unit;
    unit.box(Seal,{-.003,0,0},{.027,2*w,2*h+.064});
    unit.box(Iron,{-.016,0,0},{.009,2*w-.014,2*h+.047});
    unit.box(Rubber,{-.022,0,.012},{.008,2*w-.045,2*h+.013});
    const double u=.25*n;
    auto lcd=[&](double top,double bottom,double d,double x,double a,double b){
        unit.decal(Panel,{x,d,top},{x,d,bottom},{x,-d,bottom},{x,-d,top},
                   u+.001,a/512.,u+.249,b/512.);
    };
    lcd(.009+h,.022-h,w-.032,-.0265,1,144);
    lcd(-h+.011,-h-.024,w-.049,-.0215,148,172);
    for(int k:{-1,1}){
        const double y=k*(w-.016);
        unit.box(Seal,{-.023,y,0},{.012,.023,2*h+.034});
        for(double dz:{h+.012,-h-.012}){
            V v{-.032,y,dz};
            unit.tube(Silver,v,v+V{.005,0,0},.0044,6);
            unit.box(Iron,v,{.001,.006,.001});
        }
        for(int j=-3;j<=3;j++){
            V key{-.03,y,.026*j};
            unit.box(covered?Rubber:Iron,key,{.011,.016,.018});
            unit.box(j==-3 && k==1?Display:Silver,key-V{.006,0,0},{.002,.01,.002});
        }
        // Padded eyebrow on both sides of the most recessed monitors.
        if(covered)unit.box(Console,{-.052,y,0},{.047,.016,2*h+.045});
    }
    unit.box(Rubber,{-.031,0,h+.024},{covered?.118:.062,w*2,.023});
    parent.mount(unit,plane);
}

void callSet(Model& m,V anchor,bool light){
    // Train radio handset. Keep the flex on the side console so it never
    // spans the speedometer or the driver's view through the windscreen.
    Surface finish=light?Enamel:Seal;
    m.box(Iron,anchor+V{.018,0,.017},{.261,.105,.044});
    for(int k:{-1,1}){
        V mid=anchor+V{k*.086,0,.058};
        m.tube(Rubber,mid-V{0,0,.019},mid,.041,12);
        m.tube(finish,mid,mid+V{0,0,.023},.046,12);
        m.tube(finish,mid+V{0,0,.023},mid+V{0,0,.033},.038,12);
    }
    m.box(finish,anchor+V{0,0,.079},{.19,.053,.029});
    m.box(Alloy,anchor+V{0,-.027,.073},{.109,.002,.004});
    V end=anchor+V{-.099,0,.065};
    for(int i=1;i<=18;++i){
        const double t=i/18.;
        V p=anchor+V{-.099-.219*std::sin(t*pi),.074*t,.065-.109*t-.176*std::sin(t*pi*t)};
        m.tube(Cable,end,p,.007,5);
        end=p;
    }
}
}
