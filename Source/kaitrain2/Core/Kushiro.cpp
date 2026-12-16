#include "Kushiro.h"
#include "CoachWindow.h"
#include "NumberPlate.h"

namespace rail::kushiro {
namespace {
constexpr V up={0,0,1};
struct Wall {
    Model& m;
    Plan plan;
    int k;
    V p(double d,double z,double rise=0.)const{return {-d,k*(plan.width()+rise),z};}
    V n()const{return {0,double(k),0};}
    V right()const{return {-double(k),0,0};}
    void flat(Surface s,double a,double b,double low,double high,double h)const{
        m.quad(s,p(a,low,h),p(a,high,h),p(b,high,h),p(b,low,h));
    }
    void panel(double a,double b,double low,double high)const{
        if(b-a<.0001 || high-low<.0001)return;
        // The 14 Series rolls in under its waist. The older cafe
        // coach has a straight side with a small rain gutter.
        const double toe=plan.cafe()?0.:.127;
        auto portion=[&](double l,double h,double u,double v,Surface mat){
            if(h<=low || l>=high)return;
            auto point=[&](double d,double z){return p(d,z,std::lerp(u,v,(z-l)/(h-l)));};
            const double top=std::min(h,high),bottom=std::max(l,low);
            m.quad(mat,point(a,bottom),point(b,bottom),point(b,top),point(a,top));
        };
        portion(.963,1.061,-toe,-.703*toe,BoilerBlack);
        portion(1.061,1.309,-.703*toe,-.231*toe,Body);
        portion(1.309,belt-.078,-.231*toe,0.,Body);
        portion(belt-.078,belt+.078,0.,0.,Carmine);
        portion(belt+.078,3.533,0.,0.,Body);
        if(high>floor){
            double h=std::max(low,floor);
            flat(CherryWood,a,b,h,high,-.143);
            if(h<1.311)flat(BoilerBlack,a,b,h,std::min(high,1.311),-.149);
        }
    }
    void pane(double a,double b,double l=sill,double h=head,bool obscure=false)const{
        heritage::inset(m,p((a+b)*.5,(h+l)*.5),right(),n(),b-a,h-l,plan.cafe()?.037:.094,
                       Body,plan.cafe()?Alloy:Seal,obscure?CabMist:Glazing,.049);
        for(double z:{l,h}){
            m.quad(CamphorWood,p(a,z,-.148),p(a,z,-.042),p(b,z,-.042),p(b,z,-.148));
            m.box(CherryWood,p((a+b)*.5,z,-.145),{b-a,.037,.039});
            m.box(Iron,p((a+b)*.5,z,-.141),{b-a,.041,.011});
        }
        for(double x:{a,b}){
            m.quad(CherryWood,p(x,l,-.147),p(x,l,-.03),p(x,h,-.03),p(x,h,-.147));
            m.box(CamphorWood,p(x,(l+h)*.5,-.146),{.029,.039,h-l});
        }
        if(plan.cafe()){
            m.box(Alloy,p((a+b)*.5,2.739,-.041),{b-a,.051,.036});
            for(double x:{a+.036,b-.036}){
                m.box(Silver,p(x,(l+h)*.5,-.041),{.027,.054,h-l});
                m.box(Body,p(x,2.738,-.004),{.031,.043,.091});
            }
        }
    }
    void window(double d,double w,double lo=sill,double hi=head,bool obscure=false)const{
        double a=d-w*.5,b=d+w*.5;
        panel(a,b,.963,lo);
        panel(a,b,hi,3.533);
        pane(a,b,lo,hi,obscure);
    }
    void door(double d,int j,Doors* moving)const{
        double w=plan.cafe()?.849:.89;
        Model& leaf=moving && k==1?(*moving)[j]:m;
        auto metal=[&](double x,double z,double span,double h){
            leaf.box(Body,p(x,z,-.069),{span,.026,h});
            leaf.box(CherryWood,p(x,z,-.087),{span,.009,h});
        };
        double glass=plan.cafe()?.476:.596,low=2.054,high=3.039;
        metal(d,(low+floor)*.5,w,low-floor);
        metal(d,(high+lintel)*.5,w,lintel-high);
        heritage::inset(leaf,p(d,(low+high)*.5,-.055),right(),n(),glass,high-low,.093,Body,Alloy,Glazing,.019);
        for(int dir:{-1,1}){
            metal(d+dir*(w+glass)*.25,(low+high)*.5,(w-glass)*.5,high-low);
            double edge=d+w*.5*dir;
            m.box(Seal,p(edge,2.217,-.027),{.026,.048,2.101});
            m.box(Body,p(edge+dir*.028,2.265),{.067,.038,2.206});
            m.box(CamphorWood,p(edge+dir*.044,2.229,-.152),{.086,.041,2.106});
            m.box(Body,p(edge+dir*.071,1.585,-.019),{.079,.062,.896});
            for(double z:{1.826,2.472}){
                m.tube(Iron,p(edge+dir*.069,z),p(edge+dir*.069,z,.082),.016,8);
            }
            m.tube(Iron,p(edge+dir*.069,1.829,.084),p(edge+dir*.069,2.472,.084),.017,9);
        }
        panel(d-w*.5,d+w*.5,lintel,3.533);
        m.box(Body,p(d,lintel+.011),{w+.11,.043,.057});
        m.box(Iron,p(d,floor-.055,-.046),{w+.125,.254,.106});
        m.box(Alloy,p(d,floor-.011,-.037),{w+.115,.232,.029});
        m.box(BoilerBlack,p(d,.949,-.161),{w+.146,.065,.304});
        for(int dir:{-1,1})m.box(Iron,p(d+dir*w*.49,.908,-.107),{.069,.178,.384});
        m.box(Iron,p(d,.746,-.043),{w+.058,.273,.055});
        for(double y:{-.111,-.041,.024,.081})m.box(Zinc,p(d,.773,y),{w,.019,.015});
        leaf.box(Zinc,p(d-.28,1.886,-.045),{.101,.013,.202});
        leaf.box(Seal,p(d-.28,1.886,-.037),{.047,.011,.163});
    }
    void side(const Spec& s,Doors* doors)const{
        double last=.041;
        const int car=plan.car;
        Car role=roleOf(s,car);
        auto glass=[&](double d,double w,double l=sill,double h=head,bool obscure=false){
            panel(last,d-w*.5,.963,3.533);
            window(d,w,l,h,obscure);
            last=d+w*.5;
        };
        auto gate=[&](int j){
            const double d=-entryCenter(s,role,j,car);
            const double r=plan.cafe()?.4245:.445;
            panel(last,d-r,.963,3.533);
            door(d,j,doors);
            last=d+r;
        };
        auto passage=[&](bool front){
            auto distance=[&](double u){return front?u:plan.length()-u;};
            // Pair the lookout panes with floor-level lights. The top
            // window spans the bay, the lower one is inset on each side.
            auto lookout=[&](double u){
                const double d=distance(u),w=u>3.?1.356:1.389;
                double a=d-w*.5,b=d+w*.5;
                panel(last,a,.963,3.533);
                panel(a,b,.963,1.352);
                panel(a,a+.112,1.352,1.839);
                panel(b-.112,b,1.352,1.839);
                pane(a+.112,b-.112,1.352,1.839);
                panel(a,b,1.839,1.921);
                pane(a,b,1.921,3.065);
                panel(a,b,3.065,3.533);
                last=b;
                for(double x:{a+.021,b-.021}){
                    m.box(CherryWood,p(x,2.199,-.165),{.044,.044,1.731});
                    for(double z:{2.013,2.757})
                        m.box(Stripe,p(x,z,-.189),{.11,.034,.032});
                }
            };
            if(front)glass(distance(.821),.534,2.066,3.065);
            lookout(front?2.643:4.167);
            lookout(front?4.167:2.643);
            if(!front)glass(distance(.821),.534,2.066,3.065);
            for(double d:{2.643,4.167}){
                m.box(CherryWood,p(distance(d),1.912,-.167),{1.403,.138,.031});
                m.tube(Stripe,p(distance(d-.69),1.936,-.204),p(distance(d+.69),1.936,-.204),.014,8);
            }
            glassGuard(distance(.868));
        };
        if(car==1){
            if(k>0)passage(true);
            else vents(true);
        }else{
            if(car==5 && k>0)glass(1.186,.731,2.448,2.811,true);
            gate(0);
        }
        for(int i=0;i<plan.bays();i++){
            const double d=plan.window(i);
            glass(d,plan.windowWidth(),plan.cafe()?2.028:sill,plan.cafe()?2.921:head);
            // Each main window has an independent reveal and a brass
            // stop on the inner sill. The café still has sliding sashes.
            if(!plan.cafe()){
                m.box(CamphorWood,p(d,sill-.012,-.165),{plan.windowWidth(),.121,.034});
                m.box(Seal,p(d,head+.03,-.168),{.038,.011,.017});
            }
        }
        if(car==5){
            if(k>0)passage(false);
            else vents(false);
        }else{
            if(plan.cafe()){
                glass(17.837,.628,2.214,2.853,true);
            }
            gate(car==1?0:1);
            if(!plan.cafe() && k>0)glass(19.785,.853,2.478,2.826,true);
        }
        panel(last,plan.length()-.041,.963,3.533);
        for(double d:{.026,plan.length()-.026}){
            m.box(Body,p(d,2.264,-.046),{.064,.065,2.538});
            m.tube(Body,p(d,1.059,-.029),p(d,3.548,-.029),.029,8);
        }
        m.box(Seal,p(plan.length()*.5,3.539),{plan.length()-.081,.051,.033});
        m.box(Body,p(plan.length()*.5,3.567),{plan.length()-.083,.063,.036});
        m.box(Iron,p(plan.length()*.5,1.049,-.115),{plan.length()-.109,.052,.119});
        const double sign=plan.length()*.5;
        numberPlate(m,p(sign,1.314,-.014),n(),right(),plan.number(),.098,Linen,Body,false);
        numberPlate(m,p(sign+1.234,1.685,.021),n(),right(),"KUSHIRO",.085,BoilerBlack,Linen);
        bird(m,p(sign+1.91*k,1.68,.044),right(),up,.168,Linen);
        auto plaque=[&](int j){
            double d=-entryCenter(s,role,j,car)+(j||car==1?-.822:.822);
            numberPlate(m,p(d,3.262,.014),n(),right(),std::to_string(car),.119,BoilerBlack,Linen);
            double pos=d+(j||car==1?-.412:.412);
            m.box(Body,p(pos,3.261,.017),{.513,.048,.197});
            m.box(Carmine,p(pos,3.261,.048),{.485,.015,.166});
            numberPlate(m,p(pos,3.261,.067),n(),right(),"SL 171",.076,Linen,Carmine,false);
        };
        for(int j=0;j<doorGroups(s,role,car);j++)plaque(j);
    }
    void glassGuard(double d)const{
        for(double z:{1.526,1.799}){
            m.tube(Iron,p(d-.343,z,.026),p(d+.343,z,.026),.014,8);
            for(double x:{d-.343,d+.343})m.box(BoilerBlack,p(x,z,.015),{.041,.049,.096});
        }
    }
    void vents(bool front)const{
        double d=front?3.247:plan.length()-3.247;
        m.box(Body,p(d,2.446,.028),{2.774,.087,1.744});
        for(double x:{d-.675,d+.675}){
            for(double h:{2.087,2.813}){
                m.box(Seal,p(x,h,.081),{1.211,.033,.623});
                for(int j=0;j<8;j++){
                    double z=h-.238+j*.071;
                    m.quad(Body,p(x-.601,z,.128),p(x+.601,z,.128),p(x+.601,z+.078,.091),p(x-.601,z+.078,.091));
                    m.box(CabSlate,p(x,z,.125),{1.21,.016,.011});
                }
            }
        }
    }
};
}

// A long-necked crane with black primary feathers in the seat and sign motifs.
void bird(Model& m,V c,V right,V v,double size,Surface ink){
    auto p=[&](double x,double y){return c+right*(size*x)+v*(size*y);};
    m.quad(ink,p(-.47,-.021),p(-.107,-.038),p(.174,.027),p(-.062,.06));
    m.triangle(ink,p(-.12,-.017),p(-.48,.233),p(.093,.027));
    m.triangle(ink,p(-.091,.019),p(-.329,-.222),p(.051,-.003));
    m.quad(ink,p(.071,-.004),p(.391,.029),p(.409,.072),p(.134,.062));
    m.triangle(ink,p(.379,.027),p(.529,.039),p(.417,.067));
}
Model coach(const Spec& s,int car,Seating* seats,Model* trucks,Doors* moving){
    Plan plan{car};
    Model m;
    for(int k:{-1,1})Wall{m,plan,k}.side(s,moving);
    detail(m,s,plan,trucks);
    furnish(m,plan,seats);
    return m;
}
}
