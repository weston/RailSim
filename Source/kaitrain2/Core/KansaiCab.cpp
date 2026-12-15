#include "Express.h"
#include "Kansai.h"

namespace rail::express {
namespace {
struct Wing {
    const Hull& h;
    int k;
    // The fin leaves the side above the lower skirt. At each lamp
    // the front face turns forward so both the side and the light
    // can be seen from a platform near the end of the train.
    V eye(double z)const{
        const double x=1.693+.395*(z-1.84)+.329*ease((2.128-z)/.661)+.113*ease((z-3.002)/.422);
        return {-x,k*(1.533-.117*ease((z-3.256)/.336)),z};
    }
    V normal()const{return {.865,.502*k,0};}
    V across()const{return {-.502,.865*k,0};}
    void fair(Model& m)const{
        auto section=[&](int i,int j){
            double z=1.372+2.183*i/32.;
            double t=ease((z-1.372)/.723)*(1.-ease((z-3.151)/.404));
            V p=eye(z);
            auto edge=p+across()*std::lerp(.037,.138,t);
            switch(j){
                case 0:return h.point(1.419*k,z,-.019);
                case 1:return p-across()*std::lerp(.063,.132,t)-normal()*.03;
                case 2:return p-across()*std::lerp(.036,.113,t);
                case 3:return edge;
                case 4:return edge+V{-.048,.017*k,0};
                case 5:return V{-3.629,k*1.652,z};
                default:return V{-3.731,k*1.644,z};
            }
        };
        for(int j=0;j<6;j++){
            for(int i=0;i<32;i++){
                auto at=[&](int a,int b){return section(i+a,j+b);};
                m.quad(j==1?Body:Paint,at(0,0),at(1,0),at(1,1),at(0,1));
            }
            for(int i:{0,32}){
                const V p=section(i,j),q=section(i,j+1);
                m.quad(Paint,p,q,{q.x,k*1.33,q.z},{p.x,k*1.33,p.z});
            }
        }
    }
    void lamp(Model& m,int level,bool rear)const{
        double z=1.976+.576*level;
        V center=eye(z),n=normal(),right=across(),vertical{0,0,1};
        // A tapered bullet fairing runs aft from each individual
        // bezel. Bend the rim to meet the slope of the cheek.
        auto tail=[&](int i,int j){
            double t=i/12.,a=2*pi*j/24.;
            double r=.127*std::sqrt(1.-t)*(.973-.347*t);
            V p=center+right*(r*std::cos(a))+vertical*(r*std::sin(a));
            p.x+=.014-1.492*t;
            p.y+=k*(.146*ease(t/.285)-.032*ease((t-.421)/.579));
            p.z+=.047*t;
            return p;
        };
        for(int i=0;i<12;i++)for(int j=0;j<24;j++){
            auto radial=[&](int t){
                double a=t*pi/12.;
                return (V{-.074+.24*i/12.,k*std::cos(a),std::sin(a)}).unit();
            };
            V p=tail(i,j),q=tail(i,j+1),r=tail(i+1,j+1),s=tail(i+1,j);
            if(k>0)std::swap(p,s),std::swap(q,r);
            m.smooth(Paint,p,q,r,s,radial(j),radial(j+1),radial(j+1),radial(j));
        }
        auto ring=[&](Surface mat,double a,double b,double radius){
            m.tube(mat,center+n*a,center+n*b,radius,24);
        };
        ring(Body,-.061,.041,.129);
        ring(Silver,.04,.053,.109);
        ring(Seal,.051,.056,.102);
        const bool lit=rear?!level:level==2;
        const Surface lens=level==0?(rear?RedLight:Carmine):level==1?(rear?Bronze:Yellow):rear?Iron:Light;
        ring(lens,.056,.061,.088);
        ring(level==1 && !rear?DeckLamp:lens,.061,.067,.067);
        if(lit || (!rear && level==1))m.lamps.push_back({center+n*.068,level==1?.059:.082,n});
        for(int i=0;i<3;i++){
            double a=2*pi*i/3.;
            V stud=center+n*.055+(right*std::cos(a)+vertical*std::sin(a))*.116;
            m.tube(Alloy,stud,stud+n*.008,.006,6);
        }
    }
    void prow(Model& m)const{
        auto hull=[&](double v,double z){
            const double lip=unit((.925-z)/.773);
            V p=h.point(k*v,.92);
            p.x+=lip*(.056-.322*ease((v-.896)/.754));
            p.z=z;
            return p;
        };
        auto stamp=[&](double v,double z){
            auto p=hull(v,z);
            return p+V{.012,.016*k,0};
        };
        for(int i=0;i<42;i++){
            double a=1.65*std::sin(pi*i/84.),b=1.65*std::sin(pi*(i+1)/84.);
            auto p=hull(a,.152),q=hull(b,.152);
            V n=h.normal(a*k,.92),r=h.normal(b*k,.92);
            if(k>0)m.smooth(Paint,p,q,hull(b,.92),hull(a,.92),n,r,r,n);
            else m.smooth(Paint,q,p,hull(a,.92),hull(b,.92),r,n,n,r);
            m.quad(Iron,p,q,q-V{.283,0,0},p-V{.283,0,0});
            m.beam(Body,p,q,.048,.034);
            m.beam(Body,stamp(a,.931),stamp(b,.931),.014,.013);
        }
        const auto rim=[&](int i){
            const double f=i/15.;
            return V{-2.905-.992*f,k*1.65,.152+.768*ease(f)};
        };
        m.quad(Paint,hull(1.65,.92),hull(1.65,.152),rim(0),{-2.905,k*1.65,.92});
        for(int j=0;j<15;j++){
            auto p=rim(j),q=rim(j+1);
            m.quad(Paint,p,q,{q.x,q.y,.921},{p.x,p.y,.921});
            m.beam(Body,p,q,.04,.027);
        }
        // Externally bolted removable panels. Small polished inserts
        // sit in the painted hexagonal nuts.
        auto nut=[&](V p,V axis){
            m.tube(Body,p-axis*.021,p+axis*.034,.039,12);
            m.tube(Paint,p+axis*.032,p+axis*.045,.034,6);
            m.tube(Alloy,p+axis*.044,p+axis*.048,.013,6);
        };
        for(double y:{.127,.486,.862,1.18,1.455,1.614})nut(stamp(y,.935),h.normal(k*y,.92));
        for(double z:{.259,.579})nut(stamp(.132,z),{1.,0,0});
        for(double z:{1.303,1.751,2.184})nut(h.point(k*.117,z,.016),{1,0,0});
        h.line(m,Body,k*.142,1.027,k*.142,2.338,.009,.006,23);
        V out{0,.016*k,0};
        for(double x:{-2.692,-3.379,-4.046,-4.701}){
            m.beam(Body,{x+.32,k*1.653,.934},{x-.317,k*1.653,.934},.013,.014);
            nut(V{x,k*1.652,.934}+out,{0,double(k),0});
        }
        m.beam(Body,{-2.829,k*1.654,.155},{-2.551,k*1.654,.939},.011,.012);
    }
};
}
void airportFin(Model& m,Hull h,bool rear){
    h.length=kansai::join;
    const Window winds{1.117,2.389,3.326,.021,-.012,.131,.061};
    h.shell(m,winds,Paint,Paint);
    h.visor(m,winds,CabBlue);
    // A painted rolled ridge projects ahead of the two curved panes.
    for(int k:{-1,1}){
        auto arch=[&](int i,double inset){
            double z=std::lerp(2.198,h.height,i/48.);
            double half=.101-.057*ease((z-2.207)/1.152);
            return h.point(k*half*inset,z,(.08-.07*inset*inset)*ease((z-2.198)/.194));
        };
        for(int i=0;i<48;i++){
            for(int j=0;j<6;j++){
                auto point=[&](int a,int b){
                    return arch(a,b/6.);
                };
                auto n=[&](int a,int b){
                    const auto up=point(std::min(48,a+1),b)-point(std::max(0,a-1),b);
                    const auto chord=point(a,b+1)-point(a,b-1);
                    return (chord.cross(up)*double(k)).unit();
                };
                int a=k>0?j:j+1,b=k>0?j+1:j;
                m.smooth(j<5?Paint:Body,point(i,a),point(i,b),point(i+1,b),point(i+1,a),
                         n(i,a),n(i,b),n(i+1,b),n(i+1,a));
            }
        }
        Wing side{h,k};
        side.prow(m);
        side.fair(m);
        for(int i=0;i<3;i++)side.lamp(m,i,rear);
        // Taper the side casing into the flat skin above the axle.
        for(int i=0;i<14;i++){
            double y=k*(1.493+.0041*i),x=-3.622-.077*i;
            double z=h.roof(y);
            m.beam(Iron,{x,y,z+.022},{x-.077,y-.078*k,z+.129},.042,.025);
        }
        for(int i=0;i<5;i++){
            double z=1.051+i*.039;
            m.beam(Paint,{-3.112,k*1.65,z},{-h.length,k*1.65,z},.029,.018);
        }
    }
}
}
