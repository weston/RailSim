#include "Lse.h"
#include "NumberPlate.h"

namespace rail::lse {
Model chair(){
    // Piped blue seats with cloth antimacassars and a magazine in
    // the mesh pocket. Geometry is shared by all 454 instances.
    Model m,back;
    upholster(m,IndigoWeave,{.034,0,-.039},{.238,.258,.064},{.051,.023,.044});
    m.box(Console,{.017,0,-.135},{.453,.496,.072});
    upholster(back,IndigoWeave,{0,0,.394},{.081,.264,.459},{.048,.049,.064});
    for(int j=-2;j<=2;j++){
        const double y=j*.091;
        upholster(back,IndigoWeave,{.068,y,.288},{.026,.044,.254},{.022,.018,.029},false);
    }
    upholster(back,Linen,{.004,0,.746},{.092,.202,.118},{.038,.023,.064},false);
    back.box(Linen,{.087,0,.672},{.02,.411,.139});
    back.box(Linen,{-.089,0,.684},{.018,.404,.161});
    back.box(Seal,{-.102,0,.553},{.041,.068,.029});
    back.box(Alloy,{-.127,0,.552},{.032,.047,.018});
    back.box(Linen,{-.086,0,.34},{.017,.312,.262});
    back.box(Carmine,{-.098,0,.372},{.013,.299,.188});
    back.box(Stripe,{-.107,0,.424},{.014,.199,.034});
    back.box(Blue,{-.108,0,.335},{.016,.302,.082});
    back.box(Console,{-.108,0,.162},{.042,.416,.187});
    for(int j=0;j<6;j++)back.box(Iron,{-.134,0,.085+j*.032},{.009,.391,.011});
    back.tube(Rubber,{-.128,-.194,.256},{-.128,.194,.256},.009,6);
    for(int k:{-1,1}){
        const double y=k*.276;
        m.beam(Iron,{-.194,y,-.08},{-.121,y,.167},.06,.063);
        m.box(Alloy,{.044,y,.151},{.368,.046,.038});
        upholster(m,CherryWood,{.046,y,.187},{.218,.031,.031},{.036,.016,.017},false);
        m.tube(Seal,{.111,y,.15},{.111,y+k*.034,.15},.015,8);
    }
    const double t=.142;
    m.mount(back,{{-.178,0,.048},{std::cos(t),0,std::sin(t)},{0,1,0},{-std::sin(t),0,std::cos(t)}});
    return m;
}

namespace {
void panel(Model& m,double x,double sign,int n){
    const V out{sign,0,0};
    for(int k:{-1,1}){
        const auto y=.988*k;
        m.box(Oak,{x,y,2.144},{.071,1.103,2.113});
        m.box(CherryWood,{x,k*.446,2.087},{.11,.049,1.934});
        m.box(Silver,{x+sign*.041,k*.633,1.817},{.021,.034,.798});
    }
    m.box(Oak,{x,0,3.06},{.081,1.316,.198});
    m.box(Seal,{x+sign*.042,0,2.894},{.039,1.191,.171});
    numberPlate(m,{x+sign*.072,0,2.891},out,{0,sign,0},std::to_string(n),.108,Stripe,Seal,false);
}
void ceiling(Model& m,const Saloon& s){
    const double lo=s.end()?seam:0.,hi=s.end()?16.15:12.1,x=-(hi+lo)*.5;
    const double len=hi-lo;
    m.box(Linen,{x,0,3.111},{len,2.877,.077});
    for(int k:{-1,1}){
        m.box(Linen,{x,k*1.48,2.94},{len,.187,.351});
        m.box(Iron,{x,k*.583,3.061},{len,.177,.037});
        for(int n=0;n<5;n++){
            const double span=len*.2;
            m.box(Light,{-lo-span*(n+.5),k*.583,3.044},{span-.168,.137,.041});
            for(int j=0;j<4;j++)
                m.box(CabMist,{-lo-span*(n+.5),k*(.277+.041*j),3.066},{span-.248,.02,.019});
        }
        const double first=s.first-.468,last=s.at(s.rows-1)+.492;
        const V top{-.5*(first+last),k*1.223,2.804};
        m.box(Linen,top,{last-first,.531,.053});
        m.box(CherryWood,top-V{0,k*.245,-.031},{last-first,.059,.123});
        m.tube(Alloy,{-first,k*.971,2.874},{-last,k*.971,2.874},.021,9);
        for(int i=0;i<s.rows;i+=2){
            const double d=s.at(i);
            m.beam(Alloy,{-d,k*.969,2.815},{-d,k*1.392,3.078},.039,.041);
            m.box(CabMist,{-d,k*1.197,2.761},{.183,.359,.033});
            m.box(Iron,{-d,k*1.136,2.741},{.133,.123,.029});
            m.box(Light,{-d,k*1.137,2.719},{.095,.076,.018});
            if(i%4==2){
                const int alt=(i+1)*k+s.car;
                const auto color=alt%3?CabSlate:Copper;
                m.box(color,{-d,k*1.203,2.928},{.496,.343,.168});
                for(int sgn:{-1,1})m.box(Seal,{-d+sgn*.164,k*1.203,2.928},{.032,.35,.174});
            }
        }
    }
}
void buffet(Model& m,bool flip){
    // The narrow refreshment pantry takes the place of two rows.
    auto at=[&](double d,double y,double h){
        d-=.441;
        return V{flip?d-12.1:-d,flip?-y:y,h};
    };
    m.box(CherryWood,at(2.009,1.088,1.674),{1.904,.779,.964});
    m.box(Linen,at(2.009,1.062,2.177),{1.986,.873,.064});
    m.box(CabMist,at(1.467,1.085,2.477),{.658,.626,.556});
    m.box(Console,at(1.467,.755,2.458),{.543,.056,.401});
    m.box(Seal,at(1.467,.652,2.249),{.521,.256,.068});
    for(int i=0;i<2;i++){
        const double d=1.349+.236*i;
        m.tube(Alloy,at(d,.692,2.544),at(d,.692,2.47),.027,9);
        m.tube(Linen,at(d,.682,2.294),at(d,.682,2.401),.056,16);
        m.box(i?Light:Carmine,at(d,.703,2.593),{.094,.026,.056});
    }
    for(int i=0;i<5;i++){
        const double d=2.051+i*.156;
        m.tube(i%2?Carmine:CabGreen,at(d,1.198,2.211),at(d,1.198,2.37),.044,12);
        m.tube(Alloy,at(d,1.198,2.37),at(d,1.198,2.413),.027,9);
    }
    m.box(Oak,at(2.016,-1.058,2.132),{1.894,.943,1.906});
    for(int i=0;i<4;i++)m.box(Alloy,at(1.406+i*.413,-.573,2.093),{.073,.021,.037});
}
}

void interior(Model& m,Seating* seats,const Saloon& p,bool separate){
    ceiling(m,p);
    if(p.end()){
        // The driver climbs through the right-hand hatch above the
        // space where the last observation pair would otherwise sit.
        m.box(Linen,{-4.798,-.845,2.907},{.712,.72,.033});
        for(double j:{-.316,.316})m.box(Alloy,{-4.798,-.845+j,2.886},{.719,.019,.032});
        m.box(Linen,{-5.376,0,2.976},{.074,2.797,.151});
        panel(m,-6.309,-1,p.car+1);
        panel(m,-15.094,1,p.car+1);
    }else{
        const bool flip=p.car>=5;
        panel(m,flip?-p.at(p.rows-1)-.588:-p.first+.573,flip?1:-1,p.car+1);
        if(p.pantry())buffet(m,flip);
        if(p.wash())for(int k:{-1,1}){
            const auto u=V{flip?-10.097:-2.003,k*1.054,2.083};
            m.box(Oak,u,{1.909,.926,1.947});
            m.box(CherryWood,u-V{0,k*.462,0},{.766,.06,1.785});
            m.box(Seal,u-V{-.251,k*.504,.094},{.078,.031,.109});
        }
    }
    const auto chairModel=separate?Model{}:chair();
    auto pair=[&](double d,int k){
        const double y=k*.881;
        auto center=V{-d,y,p.floor()};
        m.tube(Iron,center,center+V{0,0,.044},.243,11);
        m.tube(Alloy,center,center+V{0,0,.229},.115,12);
        m.box(Console,center+V{0,0,.243},{.323,1.046,.085});
        for(int j:{1,-1}){
            const auto at=center+V{0,j*.307,.445};
            if(seats)seats->push_back({at,0.});
            if(!separate)m.mount(chairModel,{at});
        }
    };
    if(p.end())for(int i=0;i<4;i++){
        pair(gallery+i*pitch,1);
        if(i<3)pair(gallery+i*pitch,-1);
    }
    for(int r=0;r<p.rows;r++){
        pair(p.at(r),1);
        if(!p.wide() || r)pair(p.at(r),-1);
    }
}
}
