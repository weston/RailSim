#include "Tsubame.h"
#include "NumberPlate.h"
#include <cmath>

namespace rail {
namespace {
struct FinishPair { Surface cloth,wood; };
FinishPair trim(int car){
    if(car==0 || car==3)return {MossFabric,CherryWood};
    if(car==1 || car==5)return {VioletFabric,PersimmonWood};
    return {RedFabric,CamphorWood};
}
constexpr double top=1.758;
}

Frame turntable(int row,double fraction){
    // Turn one group of seat pairs at a time so the widest diagonal
    // passes the front of the adjacent row while that row is stationary.
    double t=std::isfinite(fraction)?std::clamp(fraction*2-(row&1),0.,1.):0.;
    double angle=t*t*(3.-2.*t)*pi;
    double c=std::cos(angle),s=std::sin(angle);
    return {{},{c,s,0},{-s,c,0},{0,0,1}};
}

Model tsubameSeat(int car,double pitch){
    // Local origin is on the cushion, with +X pointing toward the knees.
    Model m;
    auto [cloth,wood]=trim(car);
    m.box(Console,{0,0,-.14},{.308,.35,.06});
    upholster(m,cloth,{.053,0,-.063},{.214,.232,.066},{.066,.049,.047},false);
    // A shallow curved ply shell with plywood rails and a grab knob.
    auto x=[](double z){return -.16-.119*z;};
    auto panel=[&](double z,double dx){return V{x(z)+dx,0,z};};
    m.beam(wood,panel(-.115,0),panel(.742,0),.483,.028);
    for(int j=0;j<3;++j){
        const double h=.092+.215*j;
        upholster(m,cloth,panel(h,.071),{.068,.227,.107},{.047,.039,.021},false);
    }
    upholster(m,cloth,panel(.694,.087),{.084,.236,.12},{.054,.052,.049},false);
    // Woven head cloth wraps over the headrest and behind the timber.
    constexpr V wrap[]={{-.054,0,.591},{-.066,0,.769},{-.083,0,.804},{-.122,0,.819},
                        {-.189,0,.819},{-.229,0,.806},{-.245,0,.771},{-.246,0,.741}};
    for(size_t i=1;i<std::size(wrap);i++)m.beam(Plaster,wrap[i-1],wrap[i],.248,.009);
    m.beam(Oak,{-.046,0,.597},{-.047,0,.604},.244,.003);
    upholster(m,wood,{-.244,.168,.758},{.022,.022,.077},{.017,.017,.022},false);
    // Leather map pocket, two folded timetables and the brass slot
    // above it. Nothing is attached to the wall during a turn.
    m.beam(Console,panel(-.047,-.036),panel(.134,-.055),.346,.044);
    m.beam(Rubber,panel(.129,-.079),panel(.141,-.079),.347,.009);
    m.box(Linen,panel(.155,-.046)+V{0,.065,0},{.006,.081,.116});
    m.box(Blue,panel(.183,-.051)+V{0,.065,0},{.004,.082,.023});
    m.box(Shell,panel(.168,-.044)+V{0,-.05,0},{.007,.118,.093});
    m.box(Oak,panel(.207,-.049)+V{0,-.05,0},{.004,.118,.012});
    for(int i=0;i<4;i++)m.box(Iron,panel(.151+.012*i,-.051)+V{0,-.052,0},{.002,.084,.003});
    m.box(Bronze,panel(.536,-.015)+V{0,-.178,0},{.009,.044,.097});
    m.box(Iron,panel(.536,-.023)+V{0,-.178,0},{.007,.022,.078});
    for(int k:{-1,1}){
        double y=k*.249;
        m.beam(wood,{-.158,y,-.095},{.176,y,.142},.036,.062);
        m.box(wood,{-.05,y,.076},{.264,.031,.193});
        m.box(Console,{.091,y,.108},{.207,.038,.058});
        upholster(m,wood,{.018,y,.159},{.206,.021,.023},{.042,.013,.014},false);
        m.box(Seal,{.214,y,.127},{.059,.041,.024});
        m.tube(Alloy,{.163,y-.018,.093},{.163,y+.018,.093},.016,8);
    }
    // Only compressed end saloons need a shorter pan. The shell,
    // turntable and upholstery move as a rigid assembly.
    double scale=std::min(1.,pitch*.988);
    if(scale<1.)for(auto& [surface,batch]:m.meshes)for(auto& v:batch.vertices){
        v.x*=scale;
        V n=V{v.nx/scale,v.ny,v.nz}.unit();
        v.nx=n.x;v.ny=n.y;v.nz=n.z;
    }
    return m;
}

void tsubameSaloon(Model& m,const RowPlan& layout,int car,Seating* seats,bool drawSeats){
    const auto wood=trim(car).wood;
    const double front=-layout.start+.196,back=-layout.back()-.196;
    const double mid=(front+back)/2,length=front-back;
    const bool rear=car==5;
    const auto chair=drawSeats?tsubameSeat(car,layout.pitch):Model{};
    for(int side:{-1,1}){
        // Door jambs in pale timber. Keep an open path to the gangway.
        const double x=side>0?front:back;
        for(double k:{-1.,1.}){
            m.box(wood,{x,k*1.016,2.216},{.052,1.135,1.88});
            m.box(Alloy,{x,k*.447,2.212},{.073,.021,1.886});
            m.box(Iron,{x-side*.03,k*1.012,1.334},{.019,1.101,.079});
            for(int j=0;j<13;++j)
                m.box(wood,{x-side*.033,k*(.498+.085*j),2.246},{.017,.074,1.739});
        }
        m.box(wood,{x,0,3.224},{.074,3.132,.194});
        m.box(Silver,{x,0,3.123},{.081,.916,.022});
        const char label=char('1'+car);
        numberPlate(m,{x-side*.043,0,3.219},{-double(side),0,0},{0,-double(side),0},
                    std::string_view(&label,1),.105,Light,Console);
        // Continuous warm ceiling coves, open racks and reading lights.
        m.box(Linen,{mid,side*.718,3.314},{length,.841,.058});
        m.box(Light,{mid,side*.523,3.269},{length,.188,.041});
        m.box(Plaster,{mid,side*1.308,3.112},{length,.571,.052});
        m.box(Alloy,{mid,side*1.027,3.134},{length,.019,.071});
        m.box(Plaster,{mid,side*1.011,3.166},{length,.032,.029});
        m.box(Timber,{mid,side*1.534,1.373},{length,.051,.198});
        for(int i=0;i<layout.rows;++i){
            const double at=-layout.start-(i+.5)*layout.pitch;
            m.box(Linen,{at,side*1.308,3.127},{.016,.591,.154});
            m.box(Plaster,{at,side*1.267,3.063},{.328,.144,.062});
            for(double d:{-.081,.081}){
                m.box(Silver,{at+d,side*1.264,3.029},{.134,.137,.026});
                m.box(Light,{at+d,side*1.264,3.014},{.087,.091,.009});
            }
            m.box(Alloy,{at,side*1.526,2.197},{.453,.111,.022});
            // Roll-up bamboo sunshades. Keep most of the glass clear.
            m.box(wood,{at,side*1.562,3.058},{.696,.049,.055});
            for(int j=0;j<5;++j)
                m.box(Oak,{at,side*1.553,3.024-j*.013},{.609,.016,.01});
            m.box(wood,{at,side*1.554,2.953},{.619,.02,.022});
        }
    }
    for(int i=0;i<layout.rows;++i){
        const double x=-layout.start-(i+.5)*layout.pitch;
        const bool single=i==layout.rows-1 && layout.omitted;
        for(double k:{-1.,1.}){
            const double y=k*(pairPivot+(single?placeOffset:0.));
            m.box(Console,{x,y,1.302},{.301,single?.22:.578,.046});
            m.tube(Iron,{x,y,1.314},{x,y,1.552},.109,10);
            m.tube(Rubber,{x,y,1.547},{x,y,1.586},.163,14);
            m.box(Console,{x,y,1.582},{.155,single?.244:.842,.039});
            for(int j=0;j<(single?1:2);++j){
                const V p{x,k*(pairPivot+(j?-placeOffset:placeOffset)),top};
                if(seats)seats->push_back({p,rear?-pi:0.});
                if(drawSeats){
                    double a=rear?-1.:1.;
                    m.mount(chair,{p,{a,0,0},{0,a,0},{0,0,1}});
                }
            }
        }
    }
}
}
