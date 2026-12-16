#include "Azusa.h"
#include "NumberPlate.h"

namespace rail::azusa {
namespace {
constexpr V z{0,0,1};
void pillow(Model& back,bool green){
    // Soft cover folded over a sliding pad. The cloth curls up at the
    // hem and rolls back over the top in a tight arc.
    const double h=green?.619:.591;
    const auto fabric=green?PlumWeave:IvoryWeave;
    upholster(back,SandWeave,{.081,0,h},{.058,.189,.122},{.044,.047,.047},false);
    constexpr double shape[][2]={{.043,.116},{.091,.124},{.126,.112},{.141,.083},{.145,.021},{.139,-.073},
                                 {.148,-.123},{.144,-.128},{.131,-.119}};
    auto corner=[&](int j,int i){
        const double u=i*.125-1;
        const double curl=std::pow(std::abs(u),5.);
        const double ripple=std::sin(8*u)*.0029+std::sin(14*u)*.0017;
        return V{shape[j][0]+.012+ripple-curl*.012,u*(.157+j*.0011),h+shape[j][1]+curl*(j>=5?.015:-.012)};
    };
    for(int j=0;j<8;j++)for(int i=0;i<16;i++)
        back.quad(fabric,corner(j,i),corner(j,i+1),corner(j+1,i+1),corner(j+1,i));
}

void bulkhead(Model& m,Plan p,int dir){
    const double x=dir>0?-p.stop()-.041:-p.start()+.041;
    V out{double(dir),0,0},right{0,double(dir),0};
    for(int k:{-1,1}){
        m.box(Linen,{x,k*1.012,2.229},{.086,1.117,2.201});
        m.box(Console,{x,k*.462,2.142},{.112,.046,2.031});
        m.box(Seal,{x,k*1.128,1.257},{.096,.819,.212});
        V q{x,k*.841,2.417};
        m.box(CabMist,q+out*.049,{.022,.356,.265});
        m.box(Linen,q+out*.062,{.01,.323,.236});
        if(k*dir<0){
            numberPlate(m,q+out*.075,out,right,std::to_string(p.number()),.128,Stripe,Linen,false);
        }else{
            for(int i=0;i<3;i++)m.box(i?Alloy:Paint,q+out*.075+z*(.072-i*.064),{.014,.267,.027});
        }
    }
    m.box(p.green()?Carmine:CabMist,{x,0,2.148},{.044,.887,2.054});
    m.box(Alloy,{x,0,1.191},{.051,.886,.091});
    m.box(Seal,{x,0,3.082},{.127,.96,.238});
    for(int i=0;i<17;i++){
        const int n=(i*7%5+1);
        V q{x,(i-8)*.047,3.087};
        m.box(i<4?CabGreen:Light,q+out*.069,{.016,.028,.023+.01*n});
    }
}

void luggage(Model& m,Plan p){
    const double x=-p.row(p.rear()?0:p.rows()-1),y=p.rear()?-1.023:1.023;
    m.box(Console,{x,y,1.212},{.921,1.013,.151});
    for(int j=0;j<2;j++){
        const double h=1.31+.732*j;
        m.box(Alloy,{x,y,h},{.891,1.008,.056});
        m.box(Seal,{x,y,h+.029},{.876,.95,.009});
        for(int i=-4;i<=4;i++)m.box(Iron,{x+.084*i,y,h+.036},{.028,.951,.012});
        for(int k:{-1,1}){
            const V c{x+k*.457,y,h+.341};
            m.box(Linen,c,{.034,1.005,.735});
            m.box(Alloy,c+V{0,p.rear()?.503:-.503,0},{.047,.034,.73});
        }
    }
    m.box(Plaster,{x,y,2.779},{.94,1.033,.078});
}

void ceiling(Model& m,Plan p){
    const double d=p.stop()-p.start(),x=-p.start()-d*.5;
    m.box(Linen,{x,0,3.361},{d,2.976,.061});
    m.box(p.green()?Carmine:CabMist,{x,0,3.319},{d,.515,.029});
    for(int k:{-1,1}){
        m.box(Light,{x,k*.359,3.294},{d,.144,.028});
        m.box(Plaster,{x,k*.775,3.278},{d,.672,.083});
        m.box(Seal,{x,k*1.138,3.208},{d,.089,.034});
        // Sloped parcel shelf with a chamfered fascia and a fine
        // continuous slot for the curtain and booking lamps.
        m.box(Linen,{x,k*1.162,2.911},{d,.766,.094});
        m.box(Seal,{x,k*.771,2.898},{d,.041,.038});
        m.box(Alloy,{x,k*.765,2.936},{d,.021,.019});
        m.box(Console,{x,k*1.127,2.849},{d,.145,.033});
        m.box(Console,{x,k*1.506,1.475},{d,.046,.663});
        for(int i=0;i<p.rows();i++){
            const double a=-p.row(i);
            m.box(Seal,{a,k*1.127,2.827},{.258,.14,.022});
            for(int j:{-1,1}){
                V c{a+j*.053,k*1.123,2.812};
                m.tube(Iron,c,c-z*.016,.038,10);
                m.tube(CabMist,c-z*.016,c-z*.027,.031,10);
                m.box((i+k+j+3)%5?CabGreen:Carmine,{c.x,k*.746,2.898},{.04,.022,.02});
            }
            if(i%2==1){
                m.box(Plaster,{a+p.pitch()*.5,k*1.196,3.141},{.041,.641,.425});
                m.box(Silver,{a+p.pitch()*.5,k*.829,3.141},{.034,.039,.407});
            }
        }
    }
    if(!p.green())for(int i=0;i<p.rows();i+=2){
        const double d=-p.row(i);
        for(int j=-3;j<=3;j++)m.box(Iron,{d+j*.036,0,3.297},{.019,.397,.011});
    }
}
}

Model chair(bool green){
    Model seat,back;
    const Surface cushion=green?SandWeave:CharcoalWeave;
    const Surface cover=green?CocoaWeave:IndigoWeave;
    const double half=green?.258:.248;
    upholster(seat,cushion,{.026,0,-.042},{.253,half,.071},{.061,.063,.059});
    seat.box(Console,{.016,0,-.126},{.421,.439,.065});
    upholster(back,cover,{0.,0.,.341},{.071,half,.423},{.059,.048,.061});
    upholster(back,cushion,{.045,0,.11},{.057,half-.014,.142},{.053,.056,.074},false);
    if(green){
        for(int k:{-1,1})upholster(back,cover,{.061,k*.225,.569},{.078,.043,.182},{.061,.037,.102},false);
        seat.tube(Alloy,{-.188,-.183,-.333},{-.188,.183,-.333},.026,10);
        seat.box(Iron,{-.214,0,-.259},{.046,.048,.147});
        seat.box(Console,{-.238,0,-.331},{.142,.351,.034});
    }
    pillow(back,green);
    for(int k:{-1,1}){
        const double y=k*(half+.028);
        seat.box(Console,{-.132,y,-.009},{.079,.046,.302});
        upholster(seat,green?CocoaWeave:Seal,{.009,y,.154},{.216,.027,.034},{.037,.022,.023},false);
        seat.box(Alloy,{.203,y,.116},{.024,.044,.021});
        back.box(Iron,{-.103,k*.203,.247},{.041,.022,.389});
        back.box(Silver,{-.115,k*.205,.396},{.024,.029,.053});
    }
    // Table, latch, safety card, route magazine, elastic net and
    // paired sockets on the seat backs.
    upholster(back,CabSlate,{-.098,0,.501},{.031,.213,.149},{.021,.028,.036},false);
    back.box(Seal,{-.128,0,.663},{.016,.038,.059});
    back.box(Alloy,{-.144,0,.659},{.021,.059,.019});
    back.box(Enamel,{-.132,0,.506},{.009,.174,.065});
    for(int k=0;k<4;k++)back.box(Iron,{-.138,0,.522-.012*k},{.005,k==3?.081:.131,.006});
    back.box(Seal,{-.104,0,.167},{.031,.347,.211});
    back.box(Body,{-.123,.047,.242},{.015,.211,.158});
    back.box(CabBlue,{-.132,.047,.261},{.008,.209,.046});
    back.box(Paint,{-.124,-.109,.185},{.02,.091,.209});
    for(int j=-6;j<=6;j++)back.box(Console,{-.145,j*.027,.169},{.01,.007,.176});
    for(int j=0;j<7;j++)back.box(Console,{-.146,0,.082+j*.029},{.011,.341,.007});
    seat.box(Seal,{-.217,0,-.122},{.044,.109,.069});
    for(int k:{-1,1})seat.box(Alloy,{-.241,.017*k,-.12},{.003,.007,.027});
    const double a=green?.204:.154;
    seat.mount(back,{{-.154,0,0},{std::cos(a),0,std::sin(a)},{0,1,0},{-std::sin(a),0,std::cos(a)}});
    return seat;
}

void interior(Model& m,Plan p,Seating* seats,bool separate){
    const double a=p.cab()?seam:0.,end=p.cab()?21.18:20.,span=p.stop()-p.start();
    const double x=-p.start()-span*.5;
    m.box(Carpet,{-(a+end)*.5,0,floor-.053},{end-a,3.18,.106});
    const double ceilingStart=p.cab()?3.827:0.;
    m.box(Linen,{-(ceilingStart+end)*.5,0,3.426},{end-ceilingStart,2.767,.069});
    for(int k:{-1,1})bulkhead(m,p,k);
    ceiling(m,p);
    if(p.green()){
        m.box(SandWeave,{x,0,floor+.002},{span,3.044,.004});
        m.box(Carmine,{x,0,floor+.006},{span,.627,.006});
        for(int k:{-1,1}){
            m.box(Plaster,{-16.421,k*1.217,2.221},{6.925,.667,2.186});
            m.box(Alloy,{-15.666,k*.863,2.047},{.054,.029,1.778});
            m.box(CabMist,{-14.541,k*.871,2.047},{1.101,.025,1.759});
        }
    }else for(int i=0;i<p.rows();i+=2)
        m.box(SandWeave,{-p.row(i),0,floor+.002},{p.pitch(),3.043,.004});
    if(p.luggage())luggage(m,p);
    const Model fixed=separate?Model{}:chair(p.green());
    const double sign=p.rear()?-1.:1.;
    for(int row=0;row<p.rows();row++)for(int j=0;j<4;j++){
        if(p.clear(row,j))m.box(Alloy,{-p.row(row),p.side(j),floor+.01},{.904,.494,.012});
        if(!p.fitted(row,j))continue;
        const V c{-p.row(row),p.side(j),floor+.447};
        m.box(Console,c+V{0,0,-.27},{.222,.186,.283});
        m.box(Iron,c+V{0,0,-.413},{.316,.269,.051});
        if(seats)seats->push_back({c,p.rear()?-pi:0.});
        if(!separate)m.mount(fixed,{c,{sign,0,0},{0,sign,0}});
    }
}
}
