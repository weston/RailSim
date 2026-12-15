#include "Roof.h"
#include "Gangway.h"
#include "NumberPlate.h"

namespace rail {
namespace {
// All rooftop parts are built relative to the crown, with +X towards
// car 1. The aft equipment looks the other way on the same casting.
struct Section {
    double depth,z,half;
};
void cover(Model& m,Surface mat,Section a,Section b){
    auto corner=[](Section p,int side,bool high){
        return V{-p.depth,side*(high?p.half:p.half+.069),high?p.z:-.024};
    };
    m.quad(mat,corner(a,-1,true),corner(a,1,true),corner(b,1,true),corner(b,-1,true));
    for(int k:{-1,1})
        m.quad(mat,corner(a,k,false),corner(a,k,true),corner(b,k,true),corner(b,k,false));
}
void fairing(Model& m,double from,double to,double h,double width,Surface mat){
    // Low-profile inspection lids with returned edges.
    const double bevel=std::min(.418,(to-from)*.31);
    Section a{from,-.009,width*.91},b{from+bevel,h,width},c{to-bevel,h,width},d{to,-.009,width*.91};
    cover(m,mat,a,b);
    cover(m,mat,b,c);
    cover(m,mat,c,d);
}

void observation(Model& m){
    // The sloping front has its own dark backing and a laminated pane.
    // A small blade and paired arms sit just clear of the outer glass.
    constexpr Section stations[]={{3.85,-.017,.822},{4.211,.163,.831},{4.486,.246,.736},
        {5.267,.676,.709},{5.506,.69,.703},{6.932,.69,.703},{7.315,.646,.714},
        {8.991,.089,.851},{9.152,-.017,.867}};
    for(size_t i=1;i<std::size(stations);i++)cover(m,Zinc,stations[i-1],stations[i]);
    auto face=[](double u,double v,double stand){
        return V{-4.486-.781*v+.482*stand,u*(.674-.019*v),.246+.43*v+.876*stand};
    };
    auto layer=[&](Surface s,double u,double v,double depth){
        m.quad(s,face(u,.5-v,depth),face(u,.5+v,depth),face(-u,.5+v,depth),face(-u,.5-v,depth));
    };
    layer(Silver,1.,.479,.009);
    layer(Rubber,.971,.439,.017);
    layer(Seal,.926,.385,.021);
    layer(Glazing,.916,.37,.032);
    m.beam(Alloy,face(.343,.105,.049),face(.343,.892,.049),.016,.02);
    for(double y:{.473,.525}){
        m.tube(Iron,face(y,-.039,.038),face(y+.067,.528,.079),.016,8);
        m.tube(Seal,face(y,-.039,.016),face(y,-.039,.067),.03,10);
    }
    m.beam(Seal,face(.515,.101,.081),face(.591,.904,.081),.031,.022);
    for(int k:{-1,1}){
        // Lid seams continue down each cheek behind the aperture.
        for(double d:{5.522,6.916})
            m.beam(Alloy,{-d,k*.705,.689},{-d,k*.772,.021},.019,.012);
        m.beam(Silver,{-4.511,k*.741,.245},{-5.29,k*.709,.679},.019,.017);
    }
}

void shields(Model& m){
    // Two thin baffles shield both pantographs. Leave the centre open
    // to the sky, including the insulators and interlocked spare arm.
    m.box(Iron,{-15.662,0,.025},{9.738,1.663,.069});
    m.box(Alloy,{-15.662,0,.061},{9.633,1.526,.012});
    cover(m,Zinc,{8.981,-.012,.704},{10.25,.33,.829});
    cover(m,Zinc,{10.25,.33,.829},{10.874,.41,.829});
    cover(m,Zinc,{10.874,.41,.829},{10.984,.04,.829});
    cover(m,Zinc,{20.232,.04,.829},{20.377,.436,.829});
    cover(m,Zinc,{20.377,.436,.829},{21.068,.437,.829});
    cover(m,Zinc,{21.068,.437,.829},{23.731,-.014,.742});
    for(int k:{-1,1}){
        const auto skin=[&](double d,double h,double t){
            return V{-d,k*(1.362-.068*h+t),h};
        };
        constexpr double edge[][2]={{10.793,.022},{11.08,.081},{13.39,.881},{13.739,.944},
                                     {19.782,.944},{20.148,.902},{22.957,.073},{23.114,.016}};
        for(int i=1;i<8;i++){
            auto p=[&](int j,bool up,double t=0.){
                return skin(edge[j][0],up?edge[j][1]:-.132,t);
            };
            for(double t:{0.,-.062})
                m.quad(t==0?Zinc:Alloy,p(i-1,false,t),p(i-1,true,t),p(i,true,t),p(i,false,t));
            m.quad(Silver,p(i-1,true),p(i-1,true,-.062),p(i,true,-.062),p(i,true));
        }
        for(int i:{0,7}){
            double d=edge[i][0],h=edge[i][1];
            m.quad(Alloy,skin(d,-.121,0),skin(d,h,0),skin(d,h,-.062),skin(d,-.121,-.062));
        }
        for(double d:{13.744,16.76,19.779}){
            m.beam(Alloy,skin(d,.927,.003),skin(d,-.071,.003),.012,.013);
            for(double sign:{-1.,1.}){
                m.box(Iron,skin(d+sign*.221,.072,.004),{.054,.03,.123});
                m.box(Silver,skin(d+sign*.221,.069,.022),{.031,.011,.059});
            }
        }
        m.tube(Alloy,{-11.04,k*.724,.138},{-20.337,k*.724,.138},.04,8);
        for(int j=0;j<5;j++){
            V p{-14.62-j*.434,k*.468,.155};
            m.box(Iron,p,{.241,.152,.164});
            m.box(Silver,p+V{0,0,.091},{.217,.141,.032});
            m.box(Light,p+V{0,0,.112},{.188,.109,.024});
        }
    }
    singleArm(m,{-18.924,0,.067},-1,true);
}


// The rail measuring assemblies sit outboard of two standard wheelsets.
// Recess the heads between the axle boxes and leave the tyres exposed.
void surveyTruck(Model& m,double x,int side){
    auto p=[&](double dx,double y,double z){return V{x+dx,side*y,z};};
    m.box(Seal,p(0,1.601,.703),{3.826,.08,.684});
    m.box(Alloy,p(0,1.618,.354),{3.811,.124,.124});
    m.box(Silver,p(0,1.674,.421),{3.793,.029,.022});
    m.box(Zinc,p(0,1.66,1.021),{3.852,.091,.123});
    m.box(Iron,p(0,1.684,.644),{.317,.109,.452});
    m.box(Seal,p(0,1.696,.454),{.242,.067,.185});
    m.box(Alloy,p(0,1.721,.598),{.31,.098,.173});
    m.box(Rubber,p(0,1.774,.583),{.166,.019,.089});
    m.box(Iron,p(0,1.615,1.169),{.362,.111,.196});
    m.tube(Silver,p(-.253,1.674,1.11),p(.253,1.674,1.11),.087,12);
    for(int sign:{-1,1}){
        double d=sign*1.229;
        // Telescoping stabilisers, travel marks and fastening collars.
        m.tube(Silver,p(.157*sign,1.698,.761),p(.969*sign,1.698,.761),.047,10);
        m.tube(Alloy,p(.121*sign,1.698,.761),p(.711*sign,1.698,.761),.071,10);
        m.tube(Paint,p(.515*sign,1.698,.761),p(.554*sign,1.698,.761),.075,10);
        m.tube(Iron,p(d,1.497,.439),p(d,1.74,.439),.162,14);
        m.tube(Silver,p(d,1.732,.439),p(d,1.755,.439),.114,14);
        m.tube(Iron,p(d,1.755,.439),p(d,1.78,.439),.092,14);
        for(int end:{-1,1}){
            double a=d+end*.224;
            m.tube(Iron,p(a,1.657,.465),p(a,1.657,.98),.103,10);
            for(int i=0;i<6;i++){
                double b=.545+.062*i;
                m.tube(Alloy,p(a,1.652,b),p(a,1.652,b+.031),.111,10);
            }
            m.beam(Zinc,p(d+end*.117,1.732,.541),p(d+end*.321,1.711,.382),.07,.079);
        }
        m.tube(Iron,p(sign*1.729,1.668,.957),p(sign*1.729,1.679,.414),.082,10);
        m.tube(Silver,p(sign*1.729,1.718,.734),p(sign*1.729,1.718,.562),.047,9);
        for(double a:{.324,.898,1.543,1.862})
            m.tube(Iron,p(a*sign,1.694,.998),p(a*sign,1.72,.998),.019,6);
    }
}

void survey(Model& m,const Spec& s){
    // A white strip follows the same arch as the roof underneath. The
    // narrow cable tray runs down its centre on yellow stand-offs.
    auto top=[&](int i,double x){return coachEdge(s,x,s.roof()+.012,false,true,i);};
    for(int i=10;i<38;i++)
        m.quad(Shell,top(i,-.39),top(i,-s.length()+.39),top(i+1,-s.length()+.39),top(i+1,-.39));
    const double z=s.roof();
    for(int j=1;j<24;j+=2)m.box(Iron,{-double(j),0,z+.066},{.058,.452,.124});
    for(int k:{-1,1}){
        m.tube(Paint,{-.542,k*.147,z+.151},{-s.length()+.542,k*.147,z+.151},.031,8);
        for(double x:{-s.bogieInset(),-s.length()+s.bogieInset()})surveyTruck(m,x,k);
    }
}
}

void inspectionHatches(Model& m,const Spec& s){
    Model roof;
    const double start=std::max(s.nose()+1.227,s.length()-11.411),pitch=(s.length()-.926-start)/3.;
    for(int j=0;j<3;j++){
        double a=start+j*pitch;
        fairing(roof,a,a+pitch*.738,.096,.708,Paint);
        for(int k:{-1,1})roof.box(Alloy,{-a-pitch*.43,k*.758,.019},{pitch*.309,.016,.017});
    }
    m.mount(roof,{{0,0,s.roof()}});
}

void inspectionGear(Model& m,const Spec& s,TrialPanel layout){
    Model roof;
    std::string_view serial;
    switch(layout){
        case TrialPanel::Supply:    shields(roof);serial="923-2";break;
        case TrialPanel::ForwardDome:observation(roof);serial="923-3";break;
        case TrialPanel::Survey:   survey(m,s);serial="923-4";break;
        case TrialPanel::RearDome: observation(roof);serial="923-5";break;
        case TrialPanel::Briefing: shields(roof);serial="923-6";break;
        default:return;
    }
    for(int side:{-1,1}){
        V normal{0,double(side),0},right{-double(side),0,0};
        numberPlate(m,{-s.length()+s.bogieInset(),side*1.65,1.458},normal,right,serial,.097,Iron,Paint,false);
    }
    if(layout==TrialPanel::RearDome || layout==TrialPanel::Briefing)
        m.mount(roof,{{-s.length(),0,s.roof()},{-1,0,0},{0,-1,0}});
    else m.mount(roof,{{0,0,s.roof()}});
}
}
