#include "Geometry.h"

namespace rail {
namespace {
// Cross-section of the console top, rolled toward the driving seat.
void rim(Model& m,Surface s,V from,double y,double r) {
    V along{0,y,0};
    auto arc=[&](int i) {return V{-std::cos(i*pi/14),0,std::sin(i*pi/14)};};
    for(int i=0;i<7;i++){
        V u=arc(i),v=arc(i+1),a=from+u*r,b=from+v*r;
        m.smooth(s,a,b,b+along,a+along,u,v,v,u);
    }
}
void bolt(Model& m, V p, double r=.005){
    m.tube(Silver,p-V{.003,0,0},p+V{.002,0,0},r,8);
    m.box(Iron,p-V{.0032,0,0},{.0008,r*1.5,.0012});
}
}

void suburbanCab(Model& m,const Spec& spec){
    const double L=spec.nose();
    // The destination board and the rear of the headlamps sit behind a
    // service cupboard, above the blind cassette. Dimensions are in metres.
    m.box(Iron,{-.565,0,3.531},{.152,2.978,.27});
    m.box(Zinc,{-.713,0,3.69},{.409,2.83,.04});
    m.box(Zinc,{-.597,0,3.391},{.184,2.941,.024});
    for(int k=-1;k<=1;k++){
        double y=k*.97;
        m.box(Zinc,{-.648,y,3.535},{.044,.966,.263});
        m.box(Alloy,{-.676,y,3.414},{.026,.96,.015});
        for(int side:{-1,1}){
            double at=y+side*.364;
            m.box(Iron,{-.683,at,3.407},{.017,.094,.036});
            m.tube(Silver,{-.699,at-.039,3.399},{-.699,at+.039,3.399},.007,10);
            for(double dy:{-.033,.033})bolt(m,{-.694,at+dy,3.419},.0038);
            bolt(m,{-.671,y+side*.45,3.628});
        }
    }
    for(double side:{-1.,1.}){
        for(int i=0;i<2;i++)for(int j=0;j<6;j++){
            const double y=(1.09+i*.132)*side,z=3.51+j*.017;
            m.box(Iron,{-.671,y,z},{.004,.095,.009});
            m.box(Alloy,{-.675,y,z+.004},{.008,.101,.003});
        }
        m.box(Alloy,{-.64,side*1.445,3.504},{.28,.099,.253});
        V top{-.604,side*1.433,3.422},low{-.558,side*1.463,2.125};
        m.beam(Zinc,low,top,.127,.117);
        m.beam(Iron,low-V{.026,side*.083,0},top-V{.026,side*.083,0},.052,.066);
        m.beam(Seal,low-V{.01,side*.122,0},top-V{.01,side*.122,0},.034,.026);
        m.box(Zinc,{-(L+.58)*.5,side*1.604,3.502},{L-.58,.059,.235});
        m.box(Alloy,{-(L+.58)*.5,side*1.594,3.389},{L-.58,.073,.034});
        m.box(Seal,{-(L+.58)*.5,side*1.61,2.142},{L-.58,.046,.036});
        for(double z:{2.182,2.78,3.32})bolt(m,{-.696,side*1.454,z});
        for(int j=0;j<2;j++){
            const double x=-.59-j*.027;
            m.box(Seal,{x,side*.712,3.365},{.035,1.405,.03});
            m.tube(j?Alloy:Iron,{x,side*.022,3.353},{x,side*1.399,3.353},.012,12);
        }
        for(int i=0;i<5;i++)
            m.box(Iron,{-.733,side*(.01+i*.004),3.577},{.03,.002,.13});
    }
    // Etched vehicle roster plate and latches on the inspection panel.
    m.box(Iron,{-.674,.747,3.536},{.011,.327,.122});
    m.decal(Panel,{-.681,.905,3.59},{-.681,.905,3.482},{-.681,.589,3.482},{-.681,.589,3.59},
            1./1024,321./512,297./1024,429./512);
    m.box(Console,{-.744,0,3.562},{.145,.702,.205});
    m.box(Alloy,{-.819,0,3.562},{.018,.669,.174});
    m.box(Seal,{-.83,0,3.533},{.031,.566,.021});
    m.box(Zinc,{-.838,0,3.551},{.032,.575,.015});
    for(double y:{-.305,.305})for(double z:{3.507,3.622})bolt(m,{-.83,y,z});

    double x=-L+.954;
    // Slatted demister ducts, stitched anti-glare mat and the rolled lip.
    rim(m,Rubber,{x+.005,-1.194,2.807},2.388,.012);
    m.box(Console,{x+.225,0,2.819},{.457,2.392,.006});
    m.box(Iron,{x+.227,0,2.821},{.006,2.366,.006});
    for(double side:{-1.,1.}){
        const double y=side*.622;
        m.box(Rubber,{x+.347,y,2.824},{.141,.934,.004});
        for(int i=-4;i<=4;i++){
            const double d=y+i*.102;
            for(int j=0;j<6;j++)m.box(Iron,{x+.306+j*.017,d,2.826},{.006,.096,.006});
        }
        for(double d:{-.446,.446})m.box(Console,{x+.348,y+d,2.829},{.128,.016,.006});
        m.box(Alloy,{x+.205,side*1.22,2.664},{.45,.054,.258});
        m.box(Seal,{x+.212,side*1.199,2.788},{.433,.03,.05});
        m.box(Zinc,{x+.029,side*1.283,2.33},{.54,.24,.066});
        m.box(Zinc,{x+.21,side*1.279,1.795},{.15,.233,1.086});
        m.box(Seal,{x+.109,side*1.261,2.035},{.059,.193,.474});
        m.box(Iron,{x+.065,side*1.261,2.035},{.036,.162,.447});
        for(int i=0;i<7;i++)
            m.box(Alloy,{x+.04,side*1.261,2.182-i*.016},{.018,.117,.006});
    }
    for(double y:{-.785,-.267,.715}){
        m.box(Console,{x-.022,y,2.777},{.073,.486,.018});
        m.box(Rubber,{x-.052,y,2.767},{.016,.459,.005});
        for(double bias:{-.24,.24})m.box(Rubber,{x-.029,y+bias,2.627},{.08,.022,.292});
    }
    // One-handle master controller on the driver's side.
    m.box(Iron,{x-.27,.577,2.406},{.19,.55,.045});
    m.box(Rubber,{x-.249,.577,2.427},{.115,.276,.043});
    m.beam(Alloy,{x-.243,.577,2.432},{x-.289,.577,2.539},.045,.048);
    m.tube(Seal,{x-.289,.416,2.539},{x-.289,.738,2.539},.034,20);
    for(double y:{.422,.732})m.tube(Silver,{x-.289,y-.005,2.539},{x-.289,y+.005,2.539},.035,20);
    for(int i=0;i<7;i++)m.box(Shell,{x-.333+i*.021,.802,2.431},{.004,.038,.005});
}
}
