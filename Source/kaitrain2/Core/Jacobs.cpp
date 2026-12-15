#include "Jacobs.h"

namespace rail::jacobs {
namespace {
V local(Frame body,V d){
    auto dot=[&](V axis){return d.x*axis.x+d.y*axis.y+d.z*axis.z;};
    return {dot(body.forward),dot(body.left),dot(body.up)};
}
V rotate(Frame body,V d){
    return body.forward*d.x+body.left*d.y+body.up*d.z;
}
// Alstom links hold each axle box against a low, underslung beam.
// The 7000 has a motor bogie under the cab as well as at six joints.
Model sumitomo(Stand type){
    Model m;
    const bool shared=type!=Stand::FS508B;
    m.tube(Iron,{0,0,.247},{0,0,.936},.176,14);
    for(int k:{-1,1}){
        const double s=double(k),y=.983*s;
        m.box(Iron,{0,y,.292},{1.216,.237,.164});
        m.box(Alloy,{0,y,.209},{.962,.247,.029});
        m.box(Iron,{0,.477*s,.294},{.410,1.077,.111});
        m.tube(Iron,{0,y,.327},{0,y,.513},.226,16);
        for(int n=0;n<3;n++){
            const V base{0,y,.509+n*.067};
            m.tube(Rubber,base,base+V{0,0,.064},.267+.007*n,16);
        }
        m.tube(Alloy,{0,y,.703},{0,y,.739},.293,18);
        m.box(Iron,{0,y,.794},{.724,.336,.117});
        if(shared)m.tube(Iron,{0,y,.835},{0,y,.989},.217,16);
        else m.box(Iron,{0,y,.911},{.462,.278,.161});
        for(int d:{-1,1}){
            const V hub{d*1.1,y,.43};
            m.beam(Iron,{d*.492,y,.299},hub+V{-.262*d,0,.234},.192,.174);
            m.box(Iron,hub+V{0,0,.236},{.636,.216,.099});
            m.box(Alloy,hub+V{0,0,.293},{.545,.24,.021});
            for(int z=0;z<3;z++){
                const auto a=hub+V{0,0,.284+.039*z};
                m.tube(Rubber,a,a+V{0,0,.034},.128,10);
            }
            m.box(Iron,hub+V{0,0,-.01},{.318,.254,.316});
            m.tube(Iron,hub,hub+V{0,s*.181,0},.139,16);
            m.tube(Alloy,hub+V{0,s*.181,0},hub+V{0,s*.192,0},.112,16);
            m.tube(Iron,hub+V{0,s*.192,0},hub+V{0,s*.219,0},.078,12);
            for(int n=0;n<4;n++){
                const auto angle=n*pi*.5+pi*.25;
                auto p=hub+V{.128*std::cos(angle),s*.123,.128*std::sin(angle)};
                m.tube(Alloy,p,p+V{0,s*.017,0},.019,6);
            }
            for(int h:{-1,1}){
                auto p=hub+V{-.087*d,.127*s,.102*h};
                V end{.591*d,1.11*s,.389+h*.096};
                m.beam(Iron,p,end,.068,.049);
                for(auto q:{p,end})m.tube(Alloy,q,q+V{0,s*.034,0},.04,9);
            }
            auto base=V{d*.417,1.123*s,.29};
            m.tube(Alloy,base,base+V{-.067*d,0,.269},.033,9);
            m.tube(Iron,base+V{-.059*d,0,.241},base+V{-.112*d,0,.459},.05,10);
            m.box(Iron,{d*1.462,s*.835,.443},{.082,.22,.223});
        }
        if(type!=Stand::FS008){
            const double x=.681*s;
            m.tube(Iron,{x,-.52,.468},{x,.52,.468},.238,16);
            m.box(Iron,{x,s*.527,.492},{.348,.195,.401});
            m.tube(Alloy,{x,.088*s,.468},{x,.133*s,.468},.247,16);
        }
    }
    return m;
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
    if(type==Stand::FS508B || type==Stand::FS508A || type==Stand::FS008)return sumitomo(type);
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
