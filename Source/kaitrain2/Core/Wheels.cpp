#include "Geometry.h"

namespace rail {
Model buildAxle(WheelCentre centre){
    Model m;
    bool spokes=centre==WheelCentre::Spokes;
    double bearing=spokes?.857:1.04;
    m.tube(Iron,{0,-bearing,0},{0,bearing,0},spokes?.091:.106,18);
    for(double s:{-1.,1.}){
        // Turned tread, flange and dished wheel centre. Radial sections
        // avoid stacking solid end caps over the brake rotor.
        auto radial=[](int n) {return V{std::sin(pi*n/24),0,std::cos(pi*n/24)};};
        auto rim=[&](Surface metal,double y,double r,double end,double radius){
            auto pt=[&](int k,double j,double a){return radial(k)*a+V{0,s*j,0};};
            auto normal=[&](int k){return (radial(k)*(end-y)+V{0,s*(r-radius),0}).unit();};
            for(int k=0;k<48;k++){
                auto a=pt(k,y,r),b=pt(k+1,y,r),c=pt(k+1,end,radius),d=pt(k,end,radius);
                auto p=normal(k),q=normal(k+1);
                if(s>0)m.smooth(metal,a,b,c,d,p,q,q,p);
                else m.smooth(metal,d,c,b,a,p,q,q,p);
            }
        };
        rim(Iron,.635,spokes?.346:.1,.635,.449);
        rim(Alloy,.635,.449,.655,.452);
        rim(Silver,.655,.452,.671,.432);
        rim(Silver,.671,.432,.788,.428);
        rim(Alloy,.788,.428,.797,.418);
        rim(Alloy,.797,.418,.797,.374);
        rim(Iron,.797,.374,.764,.33);
        if(spokes){
            rim(Iron,.764,.33,.635,.346);
            m.tube(Iron,{0,s*.634,0},{0,s*.85,0},.143,20);
            for(int i=0;i<10;i++){
                V v{std::cos(pi*i/5),0,-std::sin(pi*i/5)},o{0,s*.712,0};
                m.beam(Iron,o+v*.12,o+v*.362,.05,.088);
            }
            continue;
        }
        rim(Iron,.764,.33,.799,.114);
        if(centre==WheelCentre::Plain){
            m.tube(Iron,{0,s*.791,0},{0,s*.85,0},.155,20);
            // Shallow bosses on the pressed wheel give a rotation cue.
            for(double a:{.16,pi+.16}){
                V p{.245*std::cos(a),s*.78,.245*std::sin(a)};
                m.tube(Alloy,p,p+V{0,s*.009,0},.033,10);
                m.tube(Seal,p+V{0,s*.009,0},p+V{0,s*.014,0},.024,10);
            }
            continue;
        }
        m.tube(Alloy,{0,s*.783,0},{0,s*.814,0},.318,36);
        m.tube(Iron,{0,s*.815,0},{0,s*.844,0},.199,24);
        // A swept brake face, paired cooling slots and an asymmetric
        // witness mark. All three follow the wheel, never the axle box.
        auto point=[&](double a,double r,double y){return V{std::sin(a)*r,s*y,std::cos(a)*r};};
        auto annulus=[&](Surface mat,double a,double b,double inner,double outer,double y){
            V p=point(a,inner,y),q=point(b,inner,y),r=point(b,outer,y),t=point(a,outer,y);
            if(s<0)m.quad(mat,p,q,r,t);
            else m.quad(mat,t,r,q,p);
        };
        for(int j=0;j<48;j++){
            double a=pi*j/24.;
            annulus(Silver,a,a+pi/24.,.249,.316,.816);
            if(j%4<2)annulus(Iron,a,a+.038,.256,.289,.818);
            if(j==5 || j==6)annulus(Silver,a,a+.115,.375,.412,.8);
        }
        for(int k=0;k<10;++k) {
            V p{.23*std::sin(pi*k/5),s*.813,.23*std::cos(pi*k/5)};
            m.tube(Silver,p,p+V{0,.017*s,0},.018,6);
        }
    }
    return m;
}

namespace {
// Work in a frame that turns with the wheel. Angle zero is the crank pin,
// so the counterweight and both faces of each opening remain quartered.
struct Driver {
    Model& m;
    double radius;
    int k;
    double pitch;
    V at(double a,double r,double y)const{
        a+=k<0?pi*.5:0.;
        return {std::cos(a)*r,k*y,-std::sin(a)*r};
    }
    void face(Surface mat,V a,V b,V c,V d)const{
        if(k>0)m.quad(mat,a,b,c,d);
        else m.quad(mat,d,c,b,a);
    }
    void corner(Surface mat,V a,V b,V c)const{
        if(k>0)m.triangle(mat,a,b,c);
        else m.triangle(mat,c,b,a);
    }
    void turned(Surface mat,double from,double r,double to,double end)const{
        auto normal=[&](double a){return at(a,to-from,r-end).unit();};
        for(int i=0;i<72;i++){
            double a=i*pi/36,b=(i+1)*pi/36;
            auto p=at(a,r,from),q=at(b,r,from),u=at(b,end,to),v=at(a,end,to);
            auto n=normal(a),l=normal(b);
            if(k>0)m.smooth(mat,p,q,u,v,n,l,l,n);
            else m.smooth(mat,v,u,q,p,n,l,l,n);
        }
    }
    // Fill a sector between the hub and tyre, except for a tapered hole.
    // One loop follows the perimeter of the sector and the other follows
    // the opening. Bridge them on both faces, rolling the lip into the bore.
    void opening(double low,double high,double pitch,double reach,double height)const{
        constexpr int steps=6,N=steps*4;
        auto edge=[&](int j,double y){
            double t=double(j%steps)/steps;
            double u=j<steps?t:j<2*steps?1.:j<3*steps?1.-t:0.;
            double v=j<steps?0.:j<2*steps?t:j<3*steps?1.:1.-t;
            return at(std::lerp(low,high,u)*pi/180,radius*std::lerp(.18,.913,v),y);
        };
        auto hole=[&](int j,double y,double bevel=0.){
            double a=j*2*pi/N-.75*pi;
            double angle=(low+high)*pi/360+(reach+bevel)*std::cos(a);
            double r=radius*(pitch+(height+bevel*.61)*std::sin(a));
            return at(angle,r,y);
        };
        for(int i=0;i<N;i++){
            int j=(i+1)%N;
            auto a=hole(i,.841,.024),b=hole(j,.841,.024);
            auto c=hole(i,.826),d=hole(j,.826);
            auto e=hole(i,.67),f=hole(j,.67);
            face(Seal,edge(i,.841),a,b,edge(j,.841));
            face(Iron,a,c,d,b);
            face(Paint,c,e,f,d);
            face(Iron,e,edge(i,.67),edge(j,.67),f);
        }
    }
    void casting()const{
        for(int sign:{-1,1}){
            auto bore=[&](int lo,int hi,double pitch,double reach,double height){
                opening(sign<0?-hi:lo,sign<0?-lo:hi,pitch,reach,height);
            };
            bore(0,30,.703,.084,.071);
            bore(30,75,.569,.31,.197);
            bore(75,105,.631,.082,.055);
            bore(105,165,.555,.359,.2);
        }
        opening(165,195,.342,.132,.06);
    }
    void spokes()const{
        int count=radius>.75?17:radius>.66?16:14;
        for(int j=0;j<count;j++){
            double a=2*pi*j/count;
            // Wider roots at the hub and a cast flare at the tyre.
            auto blade=[&](double r,double tip,double w,double next){
                auto ring=[&](double gap,double distance){
                    auto d=at(a+pi*.5,gap,0);
                    auto p=at(a,distance,.681),q=at(a,distance,.827);
                    return std::array<V,4>{p-d,p+d,q+d,q-d};
                };
                auto u=ring(w,r),v=ring(next,tip);
                for(int i=0;i<4;i++){
                    int h=(i+1)%4;
                    face(i==2?Iron:Seal,u[h],v[h],v[i],u[i]);
                }
            };
            blade(.158,radius*.777,.047,.027);
            blade(radius*.777,radius*.917,.027,.073);
        }
    }
    void balance(bool main)const{
        // A chord closes the segment on the side opposite the crank.
        double sweep=main?1.091:.817;
        double r=radius*.906;
        auto inner=[&](double t){return r*std::cos(sweep)/std::cos(t);};
        for(int j=0;j<24;j++){
            double a=sweep*(j-12)/12.,b=sweep*(j-11)/12.;
            double i=inner(a),n=inner(b);
            a+=pi;b+=pi;
            auto p=at(a,r,.862),q=at(b,r,.862);
            auto t=at(a,i,.862),u=at(b,n,.862);
            if(j==0)corner(Iron,p,q,u);
            else if(j==23)corner(Iron,p,q,t);
            else face(Iron,p,q,u,t);
            face(Paint,t,u,at(b,n,.669),at(a,i,.669));
            face(Seal,p,at(a,r,.669),at(b,r,.669),q);
            if(j==0)corner(Iron,at(a,r,.669),at(b,n,.669),at(b,r,.669));
            else if(j==23)corner(Iron,at(a,i,.669),at(b,r,.669),at(a,r,.669));
            else face(Iron,at(a,i,.669),at(b,n,.669),at(b,r,.669),at(a,r,.669));
        }
    }
    void assemble(WheelCentre style)const{
        // The flange runs just inside the rail head.
        turned(Iron,.635,.888*radius,.635,radius+.016);
        turned(Alloy,.635,radius+.016,.652,radius+.022);
        turned(Silver,.652,radius+.022,.674,radius+.002);
        turned(Silver,.674,radius+.002,.816,radius-.002);
        turned(Alloy,.816,radius-.002,.853,radius-.012);
        turned(Alloy,.853,radius-.012,.853,radius*.926);
        turned(Silver,.853,radius*.926,.862,radius*.918);
        turned(Iron,.862,radius*.918,.848,radius*.888);
        turned(Iron,.848,radius*.888,.635,radius*.888);
        if(style==WheelCentre::Box || style==WheelCentre::MainBox)casting();
        else spokes();
        balance(style==WheelCentre::MainBox || style==WheelCentre::MainSpokes);
        m.tube(Paint,{0,k*.629,0},{0,k*.913,0},.202,28);
        m.tube(Iron,{0,k*.913,0},{0,k*.939,0},.164,24);
        m.tube(Alloy,{0,k*.939,0},{0,k*.964,0},.106,16);
        // Pin bore and raised boss. Both rods rotate around this exact pin.
        m.beam(Seal,at(0,0,.864),at(0,pitch,.864),.139,.314);
        m.tube(Paint,at(0,pitch,.64),at(0,pitch,.924),.15,24);
        m.tube(Iron,at(0,pitch,.924),at(0,pitch,.957),.13,20);
        m.tube(Silver,at(0,pitch,.957),at(0,pitch,1.126),.099,20);
    }
};
}

Model buildDrivers(WheelCentre centre,double radius,double crank){
    Model m;
    m.tube(Iron,{0,-.931,0},{0,.931,0},.145,24);
    for(int k:{-1,1})Driver{m,radius,k,crank}.assemble(centre);
    return m;
}
}
