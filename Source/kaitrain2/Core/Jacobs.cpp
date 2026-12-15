#include "Vse.h"

namespace rail::vse {
namespace {
V local(Frame body,V d){
    auto dot=[&](V axis){return d.x*axis.x+d.y*axis.y+d.z*axis.z;};
    return {dot(body.forward),dot(body.left),dot(body.up)};
}
V rotate(Frame body,V d){
    return body.forward*d.x+body.left*d.y+body.up*d.z;
}
}
Frame suspension(const Spec& s,int car,int pair,double distance,Frame parent,const Corridor* route,bool reverse){
    const double x=pivot(s,car,pair);
    const double sign=reverse?-1:1;
    auto rail=track(distance-sign*(s.carOffset(car)-x),route);
    return {{x,0,0},local(parent,rail.forward*sign),local(parent,rail.left*sign),local(parent,rail.up)};
}
Frame bearing(Frame f,double x,Frame wheel){
    return {f.point(wheel.origin-V{x,0,0}),rotate(f,wheel.forward),rotate(f,wheel.left),rotate(f,wheel.up)};
}

// A pair of raised spring seats carries the two adjacent bodies. The
// air springs at the ends of the train sit down behind the nose fairing.
Model chassis(Stand type){
    const bool joint=type!=Stand::Leading;
    const double h=joint?.43:.381;
    Model m;
    for(int k:{-1,1}){
        const double y=k*.975;
        auto surface=[&](double s){return k*(1.104+s);};
        m.box(Iron,{0,y,h+.156},{1.56,.224,.236});
        m.box(Alloy,{0,y,h+.024},{.955,.264,.052});
        for(int d:{-1,1}){
            V pin{d*1.1,y,h};
            m.beam(Iron,{d*.462,y,h+.159},pin+V{0,0,.243},.216,.174);
            m.box(Iron,pin+V{0,0,.26},{.574,.196,.147});
            m.box(Alloy,pin+V{0,0,.352},{.288,.211,.031});
            m.box(Iron,pin+V{0,0,.046},{.326,.228,.315});
            for(int i=0;i<3;i++)
                m.tube(Rubber,pin+V{0,0,.157+i*.041},pin+V{0,0,.19+i*.041},.124,10);
            auto cover=[&](Surface mat,double a,double b,double r){
                m.tube(mat,{pin.x,surface(a),h},{pin.x,surface(b),h},r,16);
            };
            cover(Iron,-.253,.052,.153);
            cover(Alloy,.052,.078,.126);
            cover(Iron,.078,.093,.083);
            for(int i=0;i<6;i++){
                const auto a=i*pi/3.;
                V p=V{pin.x+.103*std::cos(a),surface(.074),h+.103*std::sin(a)};
                m.tube(Silver,p,p+V{0,k*.019,0},.012,6);
            }
            const V a{d*.411,surface(.018),h+.146},b{d*.981,surface(.018),h-.043};
            m.beam(Iron,a,b,.093,.073);
            m.tube(Alloy,{a.x,surface(-.17),a.z},a+V{0,k*.017,0},.061,10);
            // A short vertical damper beside each bearing box.
            V damper{d*.804,k*1.083,h-.054};
            m.tube(Alloy,damper,damper+V{.036*d,0,.228},.039,8);
            m.tube(Iron,damper+V{.029*d,0,.187},damper+V{.051*d,0,.321},.053,9);
            if(k>0)m.box(Iron,{d*.388,0,h+.163},{.184,1.854,.227});
        }
        const double z=joint?1.376:.786;
        // Tapered gussets support the high air spring column.
        m.tube(Iron,{0,y,h+.266},{0,y,z},joint?.156:.21,14);
        if(joint){
            for(int d:{-1,1})m.beam(Iron,{d*.224,y,.647},{d*.113,y,1.204},.142,.071);
            m.tube(Alloy,{0,y,1.247},{0,y,z},.194,14);
            m.tube(Iron,{0,y,.181},{0,y,.396},.104,10);
            m.box(Alloy,{0,y,.344},{.442,.192,.078});
            m.box(Iron,{0,y,.626},{.416,.31,.119});
            for(int d:{-1,1}){
                V a{d*.178,y,.705},b{d*.313,y,.912};
                m.tube(Alloy,a,b,.043,9);
                m.tube(Iron,b,b+V{d*.04,0,.061},.059,10);
            }
        }
        m.tube(Iron,{0,y,z-.024},{0,y,z+.023},.264,14);
        for(int i=0;i<2;i++)
            m.tube(Rubber,{0,y,z+.023+.081*i},{0,y,z+.091+.081*i},.264+i*.016,18);
        m.tube(Alloy,{0,y,z+.183},{0,y,z+.215},.312,18);
        if(type==Stand::Motor){
            const double x=k*.731;
            m.tube(Iron,{x,-.537,.484},{x,.537,.484},.242,16);
            m.tube(Alloy,{x,-.274,.484},{x,.274,.484},.251,16);
            m.box(Iron,{x,k*.526,.514},{.41,.152,.384});
            m.box(Alloy,{x,k*.533,.694},{.367,.129,.068});
        }
    }
    m.tube(Iron,{0,0,.353},{0,0,.914},.209,16);
    return m;
}
}
