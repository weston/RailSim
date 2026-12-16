#include "Umekoji.h"
#include "NumberPlate.h"

namespace rail::kyoto {
namespace {
constexpr double centre=-.364,width=1.898,seatTop=1.69;
// Dark inlaid wood. Each motif lies on a slat, just proud enough
// to stay visible from the other end of the carriage.
void inlay(Model& m,V c,int dir,bool gull,double size){
    V y{0,dir*size,0},z=up*size;
    auto point=[&](double a,double b){return c+y*a+z*b;};
    if(gull){
        for(int k:{-1,1}){
            V l=point(.416*k,.29),t=point(.801*k,.329);
            m.triangle(PersimmonWood,point(0,-.082),l,t);
            m.triangle(PersimmonWood,point(0,-.082),t,point(.537*k,.157));
            m.triangle(PersimmonWood,point(0,-.082),point(.537*k,.157),point(.037*k,-.186));
            m.triangle(PersimmonWood,point(0,-.063),point(.118*k,-.394),point(.013*k,-.211));
        }
        m.triangle(PersimmonWood,point(-.086,-.124),point(.041,.091),point(.174,-.033));
    }else{
        for(int k:{-1,1}){
            V prev=point(-.925*k,-.312),next;
            for(int i=0;i<16;i++){
                double angle=6.44*i/15.,r=.563-.029*i;
                next=point(k*(.079+r*std::sin(angle)),.031-r*std::cos(angle)*.66);
                m.beam(PersimmonWood,prev,next,size*.017,size*(.103-.004*i));
                prev=next;
            }
        }
    }
}

void boxSeat(Model& m,Seating* seats,int j,int dir,int car){
    const double d=opening(j)+dir*.601;
    auto at=[&](double x,double y,double z){return V{-d+dir*x,centre+y,z};};
    for(int k:{-1,1}){
        double y=k*.826;
        m.box(Iron,at(-.216,y,1.653),{.047,.039,.857});
        m.box(Iron,at(-.007,y,1.592),{.395,.047,.059});
        m.beam(Iron,at(-.218,y,1.286),at(.172,y,1.606),.042,.053);
        m.box(Iron,at(-.138,y,1.249),{.251,.136,.031});
    }
    for(int i=0;i<5;i++){
        m.box(CamphorWood,at(.166-i*.085,0,seatTop-.031),{.084,width,.062});
        double z=1.731+i*.087;
        m.box(CamphorWood,at(-.263,0,z),{.082,width,.086});
        for(double k:{-.806,.806}){
            V b=at(-.222,k,z);
            m.tube(Bronze,b,b+V{dir*.002,0,0},.008,6);
        }
    }
    for(int k:{-1,1}){
        const V a=k<0?at(.195,0,seatTop-.039):at(-.263,0,2.115);
        V v{0,width*.5,0};
        m.tube(CamphorWood,a-v,a+v,.042,11);
    }
    for(int i=0;i<4;i++){
        V c=at(-.22,(i-1.5)*.437,1.951+.051*std::sin(2.28*i));
        inlay(m,c,dir,car==2 || j>=4,.17+.03*(i%2));
    }
    if(seats)for(int i=0;i<6;i++){
        V p=at(.011,(i-2.5)*.309,seatTop+.011);
        seats->push_back({p,dir>0?0.:pi});
    }
}
void accessible(Model& m,Seating* places){
    // Two longitudinal folding seats. Four guests can also use this
    // bay when the wooden panels fold up against their frames.
    for(int k:{-1,1}){
        const double y=pivot(k);
        m.box(Iron,{-16.834,y+k*.058,1.616},{1.016,.069,.706});
        for(int i=0;i<5;i++)
            m.box(CamphorWood,{-16.834,y+.026*k,1.758+.079*i},{1.016,.065,.077});
        m.tube(CamphorWood,{-17.335,y+.033*k,2.094},{-16.329,y+.033*k,2.094},.046,10);
        for(int i:{-1,1}){
            V c{-16.834+.223*i,y-.009*k,1.932};
            for(int j=0;j<5;j++){
                double a=2*pi*j/5.;
                V o=c+V{.039*std::sin(a),0,.039*std::cos(a)};
                m.tube(CherryWood,o,o+V{0,-.003*k,0},.023,8);
            }
            if(places)places->push_back({{-16.834+.223*i,y-.214*k,bench+.028},-k*pi/2.});
            V pin{-16.834+.417*i,y,bench};
            m.tube(Bronze,pin-V{.042,0,0},pin+V{.042,0,0},.054,10);
        }
        numberPlate(m,{-15.968,-1.285,1.602+.139*k},{0,1,0},{-1,0,0},
                    k>0?"FOLD":"SEATS",.103,Linen,CabBlue);
    }
}
void deskPlate(Model& m,V c,const char* text,double h,bool frame){
    Model lettering;
    numberPlate(lettering,{},{1,0,0},{0,1,0},text,h,frame?Linen:Iron,CabSlate,frame);
    m.mount(lettering,{c,up,{0,1,0},{-1,0,0}});
}
void guard(Model& m){
    // Simple reverse-running desk, with a protected handle, two
    // pressure gauges and a telephone above the low door.
    V c{-17.151,.877,2.25};
    m.box(CabSlate,c-up*.553,{.593,.801,1.083});
    m.box(CabMist,c,{.609,.813,.047});
    m.box(Carmine,c+V{.302,.092,-.368},{.027,.465,.628});
    m.box(Silver,c+V{.31,0,-.026},{.027,.819,.082});
    m.box(Seal,c+V{.327,.093,-.418},{.012,.387,.458});
    m.box(Carmine,c+V{.341,.093,-.415},{.021,.378,.446});
    m.box(Silver,c+V{.364,.221,-.41},{.034,.044,.168});
    numberPlate(m,c+V{.354,.016,-.321},{1,0,0},{0,1,0},"310",.039,Linen,Carmine,false);
    for(int k:{-1,1})for(int j:{-1,1}){
        V nut=c+V{.258*j,.35*k,.021};
        m.tube(Silver,nut,nut+up*.009,.013,8);
        m.box(Iron,nut+up*.009,{.016,.002,.002});
    }
    for(int k:{-1,1}){
        V a=c+V{-.051,.078+.14*k,.031};
        m.tube(Iron,a-up*.009,a+up*.053,.095,24);
        m.tube(Silver,a+up*.048,a+up*.059,.099,26);
        m.tube(Seal,a+up*.057,a+up*.061,.091,24);
        m.tube(Linen,a+up*.061,a+up*.062,.086,24);
        for(int i=0;i<41;i++){
            double angle=-2.41+i*.12025;
            V r{-std::cos(angle),std::sin(angle),0};
            m.tube(i>=36?Carmine:Iron,a+r*(i%4?.072:.066)+up*.063,a+r*.081+up*.063,i%4?.0007:.0012,5);
            if(i%8==0)deskPlate(m,a+r*.052+up*.055,std::to_string(i/4).c_str(),.011,false);
        }
        m.tube(Carmine,a+V{.014,-.016*k,.066},a+V{-.046,.049*k,.066},.002,6);
        m.tube(Iron,a+up*.063,a+up*.071,.007,10);
        deskPlate(m,a+V{.027,0,.056},"BAR",.008,false);
        deskPlate(m,a+V{.146,0,-.004},k>0?"PIPE":"TANK",.02,true);
    }
    V b=c+V{.193,-.244,.036};
    m.box(Iron,b+V{-.028,0,.043},{.181,.163,.094});
    m.tube(Seal,b+up*.085,b+up*.174,.064,18);
    m.tube(Silver,b+up*.167,b+up*.178,.069,18);
    m.tube(Iron,b+up*.177,b+up*.215,.048,16);
    m.tube(Bronze,b+up*.212,b+up*.218,.028,12);
    m.tube(Silver,b+up*.216,b+up*.226,.017,7);
    m.tube(Bronze,b+up*.198,b+V{.17,0,.198},.022,9);
    m.tube(Seal,b+V{.156,0,.191},b+V{.156,0,.308},.035,10);
    m.tube(CabSlate,b+V{.156,0,.304},b+V{.156,0,.314},.032,14);
    m.tube(Silver,b+V{.156,0,.312},b+V{.156,0,.318},.012,9);
    V d=c+V{.203,.085,.029};
    for(int i=0;i<3;i++){
        V key=d+V{0,(i-1)*.114,0};
        m.tube(Iron,key-up*.006,key+up*.016,.035,12);
        m.tube(Silver,key+up*.016,key+up*.019,.037,12);
        m.tube(i==0?Carmine:i==1?CabTurquoise:Safflower,key+up*.019,key+up*.032,.025,12);
    }
    // Intercom handset and spiral lead.
    V base=c+V{-.211,-.332,.254};
    m.box(CabSlate,base,{.083,.101,.341});
    m.tube(Iron,base+V{.069,0,-.103},base+V{.069,0,.103},.024,11);
    for(int i:{-1,1})m.tube(Seal,base+up*(.119*i),base+V{.103,0,.119*i},.046,11);
    for(int i=0;i<17;i++){
        V p=base+V{.078,-.012,-.15-.007*i};
        m.tube(Seal,p,p-up*.006,.014,7);
    }
    m.tube(Silver,{-17.249,.481,2.418},{-17.249,.481,3.766},.029,9);
    m.box(Body,{-16.323,.892,1.751},{.093,.824,1.017});
    m.tube(Iron,{-16.32,.474,2.272},{-16.32,1.294,2.272},.032,9);
}
}

Model tipSeat(int k){
    Model m;
    double y=pivot(k);
    for(int i=0;i<5;i++)
        m.box(CamphorWood,{-16.834,y-k*(.058+.081*i),bench},{1.011,.08,.051});
    m.tube(CamphorWood,{-17.331,y-.413*k,bench},{-16.336,y-.413*k,bench},.031,10);
    for(double x:{-16.447,-17.221}){
        m.box(Iron,{x,y-.212*k,bench-.047},{.069,.414,.051});
        m.tube(Iron,{x-.057,y,bench},{x+.057,y,bench},.043,10);
        for(double a:{.116,.336}){
            V p{x,y-a*k,bench+.025};
            m.tube(Bronze,p,p+up*.003,.009,8);
        }
    }
    for(int i=0;i<5;i++){
        V c{-16.836+.041*std::cos(i*pi*.4),y-.206*k+.041*std::sin(i*pi*.4),bench+.026};
        m.tube(CherryWood,c,c+up*.002,.022,9);
    }
    return m;
}

void interior(Model& m,int car,Seating* seats){
    for(int j=0;j<bays(car);j++)for(int dir:{-1,1})boxSeat(m,seats,j,dir,car);
    if(car==2){
        accessible(m,seats);
        guard(m);
    }
}
}
