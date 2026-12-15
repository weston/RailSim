#include "Saphir.h"
#include "NumberPlate.h"

namespace rail::izu {
namespace {
void settee(Model& m,V place,double angle,int count,Seating* seats=nullptr){
    Model q;
    const Surface cloth=seats?SafflowerWeave:CocoaWeave;
    q.box(CherryWood,{-.014,0,-.275},{.546,.551*count,.287});
    for(int i=0;i<count;i++){
        double y=(i-.5*(count-1))*.555;
        upholster(q,cloth,{.027,y,-.073},{.324,.278,.098},{.083,.037,.044},false);
        upholster(q,cloth,{-.257,y,.205},{.114,.276,.371},{.046,.055,.082});
        if(seats)seats->push_back({place+V{-std::sin(angle)*y,std::cos(angle)*y,0},angle});
        for(int j=-2;j<=2;j++){
            if(seats)continue;
            q.box(CharcoalWeave,{-.144,y+j*.106,.249},{.004,.006,.516});
        }
    }
    m.mount(q,{place,{std::cos(angle),std::sin(angle),0},{-std::sin(angle),std::cos(angle),0}});
}

void cabinet(Model& m,V c,int dir){
    m.box(CherryWood,c,{.179,1.746,1.916});
    m.box(CocoaWeave,c+V{.094*dir,0,.247},{.016,1.672,1.373});
    for(int i=-2;i<=2;i++){
        m.box(CherryWood,c+V{.152*dir,i*.413,.245},{.184,.039,1.372});
        if(i==0)continue;
        V table=c+V{.164*dir,.413*i-(i<0?-.211:.211),.083};
        if(i==-1 || i==2){
            // A pair of small ceramics in the glazed display.
            for(int k:{-1,1}){
                V q=table+V{0,k*.084,.036};
                m.tube(k>0?CabBlue:Enamel,q,q+V{0,0,.116},.053,9);
                m.tube(Bronze,q+V{0,0,.116},q+V{0,0,.127},.059,9);
                m.tube(Enamel,q+V{0,0,.127},q+V{0,0,k<0?.229:.166},.027,9);
            }
        }else{
            for(int j=-2;j<=2;j++){
                V book=table+V{0,.054*j,.149};
                m.box(j==2?Stripe:j==0?CabBlue:Bronze,book,{.129,.049,.27+.021*j});
                m.box(CherryWood,book+V{.064*dir,0,-.069},{.004,.049,.013});
            }
        }
    }
    for(int i=-1;i<2;i++)
        m.box(CherryWood,c+V{.14*dir,0,.1+.41*i},{.226,1.716,.049});
    m.box(Glazing,c+V{.243*dir,0,.29},{.018,1.653,.782});
    m.box(DeckLamp,c+V{.201*dir,0,.461},{.028,1.617,.019});
    // Reading light below the shelf.
    V v=c+V{.14*dir,.319,-.151};
    m.box(Bronze,v,{.135,.466,.166});
    m.box(DeckLamp,v+V{.069*dir,0,0},{.019,.354,.061});
}
}
void rooms(Model& m,Plan p,Seating* seats){
    for(int j=0;j<5;j++){
        double d=p.suiteEdge(j);
        m.box(CherryWood,{-d,.478,2.428},{.108,2.167,2.576});
        if(j==4)break;
        bool large=j==0 || j==3;
        double x=-p.suite(j),length=p.suiteEdge(j+1)-d;
        m.box(CherryWood,{x,-.602,2.417},{length,.094,2.571});
        m.box(Body,{x,-.66,2.184},{.928,.063,2.104});
        m.box(CherryWood,{x,-.694,2.157},{.876,.04,2.037});
        m.box(Bronze,{x-.334,-.724,2.149},{.036,.046,.324});
        m.box(CocoaWeave,{x,-.539,2.114},{.864,.044,1.937});
        numberPlate(m,{x+.633,-.659,2.746},{0.,-1.,0.},{1.,0.,0.},
            std::to_string(1+j),.14,DeckLamp,Body,false);
        m.box(IndigoWeave,{x,.486,deck+.009},{length-.094,2.106,.014});
        m.box(CherryWood,{x,.503,3.315},{length-.082,2.104,.196});
        m.box(DeckLamp,{x,.473,3.21},{length-.236,.046,.017});
        if(large){
            // Four seats turn out towards the coast. The outer two
            // flank the long window table.
            for(int k:{-1,1}){
                settee(m,{x+k*.568,.019,1.595},pi*.5+k*.241,2,seats);
                settee(m,{x+k*1.524,1.008,1.595},k==1?pi:0.,1,seats);
            }
            upholster(m,CherryWood,{x,1.046,1.876},{1.168,.458,.046},{.297,.232,.016},false);
            for(int k:{-1,1}){
                V v{x+k*.757,1.11,deck};
                m.tube(Bronze,v,v+V{0,0,.696},.048,11);
            }
            V s{x,1.447,2.384};
            m.tube(DeckLamp,s-V{0,0,.228},s+V{0,0,.228},.063,10);
            for(int n:{-1,1}){
                V a=s+V{0,0,n*.243};
                m.tube(Bronze,a-V{0,0,.031},a+V{0,0,.031},.073,10);
            }
        }else{
            for(int k:{-1,1})
                settee(m,{x+.788*k,.734,1.595},k>0?pi:0.,2,seats);
            m.box(CherryWood,{x,.797,1.891},{.781,1.527,.081});
            m.box(Bronze,{x,.782,1.516},{.094,1.191,.687});
        }
        for(int k:{-1,1})
            cabinet(m,{x+k*(length*.5-.121),.481,2.198},-k);
    }
    const double end=p.car==1?1.588:18.923;
    for(int k:{-1,1})m.box(Linen,{-end,k*1.032,2.192},{p.car==1?2.834:1.822,.924,2.106});
    m.box(DeckLamp,{-10.,-.986,3.333},{17.82,.051,.039});
}

void cafeteria(Model& m){
    // Guests from other cars use the eight counter places and two
    // booths. These chairs do not create sellable tickets.
    m.box(CamphorWood,{-10.762,0,deck+.011},{17.94,3.138,.021});
    m.box(CocoaWeave,{-16.94,1.415,1.611},{5.206,.261,.904});
    m.box(CamphorWood,{-16.94,1.215,2.082},{5.207,.664,.069});
    m.box(Bronze,{-16.94,.874,2.084},{5.165,.028,.066});
    m.box(DeckLamp,{-16.94,1.021,2.035},{5.149,.039,.017});
    for(int j=0;j<8;j++){
        V p{-14.746-j*.626,.642,1.794};
        m.tube(Body,p-V{0,0,.632},p-V{0,0,.108},.042,11);
        m.tube(Bronze,p-V{0,0,.626},p-V{0,0,.583},.186,16);
        m.tube(CocoaWeave,p-V{0,0,.124},p,.226,20);
        for(int i=0;i<=10;i++){
            auto point=[&](int j,double r,double z){
                double angle=j*pi*.1;
                return p+V{r*std::cos(angle),-r*std::sin(angle),z};
            };
            if(i<10)m.tube(CherryWood,point(i,.255,.289),point(i+1,.255,.289),.024,7);
            m.tube(Bronze,point(i,.209,-.071),point(i,.255,.29),.012,6);
        }
        m.box(CherryWood,p+V{0,.72,.336},{.472,.316,.028});
        V cup=p+V{-.188,.673,.353};
        m.tube(Enamel,cup,cup+V{0,0,.107},.04,10);
        m.tube(CabBlue,cup+V{0,0,.107},cup+V{0,0,.109},.032,10);
    }
    for(double x:{-15.353,-17.869}){
        for(int k:{-1,1})settee(m,{x+k*.732,-.987,1.571},k==1?pi:0.,2);
        m.box(Linen,{x,-.981,1.841},{.716,1.14,.054});
        m.box(Bronze,{x,-1.21,1.497},{.114,.333,.669});
        for(int j:{-1,1}){
            V v{x+.236*j,-1.302,1.868};
            m.tube(Enamel,v,v+V{0,0,.127},.049,9);
            m.tube(CabBlue,v+V{0,0,.127},v+V{0,0,.13},.036,9);
        }
    }
    partition(m,19.39,deck,1,0);
    // The galley is behind a serving hatch on the mountain side.
    m.box(Linen,{-7.51,-1.263,2.177},{11.407,.706,2.119});
    m.box(CherryWood,{-7.51,-.597,2.417},{11.341,.103,2.577});
    m.box(Silver,{-6.714,.639,1.664},{9.738,1.799,.987});
    m.box(Body,{-11.761,.651,2.355},{.201,1.871,2.43});
    m.box(CherryWood,{-13.473,0,1.638},{.913,2.982,.999});
    m.box(CamphorWood,{-13.526,0,2.153},{.977,3.063,.091});
    m.box(CherryWood,{-13.241,0,3.187},{1.01,3.181,.721});
    m.box(DeckLamp,{-13.588,0,2.802},{.137,2.811,.064});
    m.box(Body,{-13.756,0,3.153},{.032,1.309,.365});
    numberPlate(m,{-13.781,0,3.154},{-1,0,0},{0,-1,0},"CAFETERIA",.081,DeckLamp,Body,false);
    for(int i=-4;i<=4;i++){
        V c{-13.346,i*.294,2.202};
        m.tube(Enamel,c,c+V{0,0,.091},.097,12);
        m.tube(SandWeave,c+V{0,0,.083},c+V{0,0,.094},.084,12);
        V rack{-11.826,.283*i+.092,2.408};
        m.box(CherryWood,rack,{.278,.247,.408});
        m.box(CabMist,rack-V{.145,0,0},{.022,.18,.241});
    }
}
}
