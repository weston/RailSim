#include "Kokuden.h"

namespace rail::kokuden {
namespace {
void intake(Model& m,V c){
    m.box(Alloy,c+V{0.,0.,.039},{.463,.591,.101});
    m.box(Iron,c+V{0.,0.,.116},{.41,.499,.098});
    for(int k:{-1,1}){
        m.box(Body,c+V{k*.172,0.,.105},{.049,.614,.129});
        m.box(Alloy,c+V{0.,k*.291,.12},{.453,.054,.118});
        for(int j=-4;j<=4;j++)m.box(Body,c+V{k*.212,j*.05,.112},{.021,.018,.099});
        m.box(Body,c+V{k*.262,0.,.176},{.081,.703,.069});
    }
    m.box(Body,c+V{0.,0.,.204},{.471,.72,.092});
    m.box(Enamel,c+V{0.,0.,.246},{.469,.702,.022});
    m.box(Alloy,c+V{0.,0.,.161},{.627,.725,.026});
}

void blower(Model& m,V c,double ratio){
    m.tube(Seal,c,c+V{0,0,.013},.349,40);
    // Vent blades under the radial grate.
    auto at=[&](double a,double r,double z){return c+V{r*std::cos(a),r*std::sin(a),z};};
    for(int j=0;j<6;j++){
        double a=j*pi/3;
        m.quad(Iron,at(a,.074,.019),at(a+.14,.331,.019),at(a+.742,.331,.017),at(a+.29,.074,.017));
    }
    m.tube(Alloy,c,c+V{0,0,.044},.093,18);
    for(int j=0;j<40;j++){
        double a=j*pi/20,b=(j+1)*pi/20;
        if(j%5==0)m.tube(Alloy,at(a,.069,.029),at(a,.364,.029),.009,6);
        for(int i=0;i<6;i++){
            const double r=.345-i*.048,w=i?.004:.016;
            m.quad(i?Alloy:Body,at(a,r-w,.034),at(a,r+w,.034),at(b,r+w,.034),at(b,r-w,.034));
        }
    }
    for(auto& [key,mesh]:m.meshes)for(auto& v:mesh.vertices){v.y/=ratio;v.ny*=ratio;}
}

void cooler(Model& m,V c,double scale){
    // AU75 family with a wide plinth, two air outlets and stamped side
    // grilles. The frame curves down to meet the roof shoulders.
    m.box(Iron,c+V{0.,0.,.032},{4.876,2.315,.124});
    m.box(Alloy,c+V{0.,0.,.096},{4.897,2.398,.047});
    m.box(Body,c+V{0.,0.,.184},{4.718,2.29,.161});
    m.box(Body,c+V{0.,0.,.279},{4.596,2.098,.132});
    for(int k:{-1,1}){
        m.beam(Body,c+V{0.,k*1.154,.244},c+V{0.,k*1.037,.332},4.594,.038);
        m.beam(Body,c+V{k*2.341,0.,.254},c+V{k*2.317,0.,.329},2.124,.041);
        for(int j=-3;j<=3;j++){
            V grille=c+V{.631*j,k*1.151,.188};
            m.box(Iron,grille,{.559,.018,.131});
            for(int i=-2;i<=2;i++)m.box(Alloy,grille+V{0.,k*.009,.026*i},{.564,.012,.012});
        }
        for(double d:{.721,1.861}){
            V p=c+V{d*k,0.,.345};
            m.box(Alloy,p,{.715,2.013,.022});
            m.box(Body,p+V{0,0,.012},{.683,1.972,.019});
            for(int j:{-1,1})m.box(Iron,p+V{0.,j*.887,.026},{.173,.04,.021});
        }
        V band=c+V{0.,k*.586,.35};
        m.box(Iron,band,{.613,.753,.016});
        for(int j=-6;j<=6;j++)m.box(Alloy,band+V{j*.047,0.,.009},{.027,.748,.011});
        Model grille;
        blower(grille,{},scale);
        m.mount(grille,{c+V{k*1.291,0.,.349}});
    }
}
}

void roof(Model& m,const Spec& s,int car){
    double L=s.length(car),z=3.806;
    bool power=collectorOn(s,car),vented=uncooled(s,car),end=roleOf(s,car)!=Car::Coach;
    if(!vented)cooler(m,{-L*.5,0.,z},s.halfWidth()/1.65);
    if(s.sixDoor(car)){
        // The high-capacity cooling pack above the six-door trailer
        // has deeper end intakes and louvres on the sloping shoulders.
        for(int k:{-1,1}){
            V panel{-L*.5+k*2.509,0,z+.166};
            m.box(Body,panel,{.297,2.021,.285});
            m.box(Alloy,panel+V{0,0,.144},{.315,2.039,.028});
            for(int n:{-1,1}){
                V grille=panel+V{k*.151,n*.479,0};
                m.box(Iron,grille,{.016,.86,.196});
                for(int l=-3;l<=3;l++)m.box(Stripe,grille+V{k*.011,0,l*.027},{.018,.869,.013});
                V strip{-L*.5+1.336*n,1.036*k,z+.317};
                m.box(Iron,strip,{1.69,.194,.043});
                for(int j=-10;j<=10;j++)m.box(Body,strip+V{j*.079,0,.023},{.041,.195,.026});
            }
        }
    }
    for(int j=0;j<10;j++){
        double d=1.153+j*(L-2.306)/9.;
        if(power && (s.t101()?d<3.818:d>L-3.813))continue;
        if(!vented && std::abs(d-L*.5)<3.181)continue;
        if(end && j==0)continue;
        intake(m,{-d,0.,z});
    }
    for(int k:{-1,1}){
        if(end){
            V a{-1.318,k*.538,z};
            m.box(Body,a+V{0.,0.,.041},{.323,.292,.102});
            m.tube(Body,a,a+V{0.,0.,.16},.081,10);
            m.tube(Iron,a+V{0.,0.,.133},a+V{0.,0.,.282},.022,8);
        }
        if(!power)continue;
        double dir=s.t101()?-1.:1.,origin=dir>0?-L:0.;
        for(int j=0;j<3;j++){
            V start{origin+dir*.165,k*(.811+.083*j),z+.063};
            V corner=start+V{dir*(4.662-.138*j),0.,0.};
            m.tube(Iron,start,corner,.024,7);
            m.tube(Iron,corner,corner-V{0.,0.,.093},.029,7);
        }
        for(int j=0;j<=5;j++)
            m.box(Alloy,{origin+dir*(.244+j*.8),k*.893,z+.026},{.061,.326,.107});
        V a{origin+dir*4.989,k*.704,z};
        m.tube(Iron,a,a+V{0.,0.,.278},.052,10);
        for(int j=1;j<=4;j++)m.tube(Linen,a+V{0.,0.,j*.051},a+V{0.,0.,j*.051+.03},.088,10);
        m.tube(Iron,a+V{0.,0.,.273},a+V{-.566*dir,0.,.273},.015,7);
    }
}
}
