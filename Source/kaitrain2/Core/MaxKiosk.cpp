#include "Max.h"

// Compact retail counter on the single-level landing. On E1 it lives
// at the back of car 8, on E4 at the front of car 5.
namespace rail::maxi {
namespace {
constexpr V up{0,0,1};
void bottle(Model& m,V c,int label){
    auto tint=label==0?CabGreen:label==1?CabBlue:label==2?Carmine:CabTurquoise;
    auto drink=label%2?CabMist:GoldWeave;
    m.tube(drink,c,c+up*.147,.036,10);
    m.tube(tint,c+up*.027,c+up*.113,.037,10);
    m.tube(Linen,c+up*.094,c+up*.112,.038,10);
    m.tube(drink,c+up*.147,c+up*.167,.029,10);
    m.tube(Alloy,c+up*.167,c+up*.183,.019,9);
    m.tube(Linen,c+up*.183,c+up*.207,.02,9);
    m.box(IvoryWeave,c+V{0,-.036,.059},{.011,.007,.044});
}
void lunch(Model& m,V c,int j){
    Surface ink=j==0?Carmine:j==1?CabBlue:j==2?Oak:CabGreen;
    m.box(Console,c+up*.024,{.214,.142,.048});
    m.box(ink,c+up*.052,{.221,.151,.03});
    m.box(Linen,c+up*.035,{.106,.157,.069});
    m.box(ink,c+V{0,-.081,.038},{.051,.011,.021});
}
}

void kiosk(Model& m,Plan p,bool separate){
    const double d=p.fore()?p.frontRoom()*.5:p.length()-.5*p.rearRoom();
    V c{-d,0,platform};
    Surface wood=p.first?CherryWood:Oak,band=p.first?CabBlue:CabGreen;
    m.box(wood,c+V{0,1.486,1.14},{3.864,.121,2.27});
    for(int k:{-1,1}){
        m.box(wood,c+V{1.689*k,.971,1.139},{.427,1.132,2.27});
        m.box(band,c+V{1.687*k,.381,1.164},{.314,.036,1.887});
        m.box(Alloy,c+V{1.691*k,.343,1.849},{.249,.041,.028});
        m.box(Seal,c+V{1.691*k,.332,1.641},{.198,.052,.288});
        for(int i=0;i<4;i++)m.box(Iron,c+V{1.684*k,.296,1.563+i*.048},{.168,.026,.023});
    }
    m.box(wood,c+V{0,.961,2.293},{3.877,1.169,.207});
    m.box(band,c+V{0,.361,2.284},{3.298,.136,.238});
    m.box(Light,c+V{0,.91,2.167},{3.042,.219,.046});
    for(int j=0;j<5;j++){
        V a=c+V{(j-2)*.662,.484,2.165};
        m.tube(Bronze,a,a-up*.038,.084,16);
        m.tube(Light,a-up*.037,a-up*.061,.064,16);
    }
    m.box(CabSlate,c+V{0,1.354,1.224},{2.912,.206,1.495});
    for(int j=0;j<4;j++){
        V a=c+V{0,1.19,.922+j*.273};
        m.box(Alloy,a,{2.919,.318,.035});
        m.box(Light,a+V{0,-.14,-.027},{2.744,.041,.018});
        m.box(band,a+V{0,-.172,0},{2.958,.031,.049});
        for(int k=0;k<10;k++){
            V p=a+V{(k-4.5)*.279,-.056,.019};
            if(j==0 || j==3)for(double shift:{-.077,0.,.077})
                bottle(m,p+V{shift,0,0},(k/2+j)%4);
            else{
                for(int i=0;i<3;i++)lunch(m,p+up*(i*.071),(k+j)%4);
            }
        }
    }
    m.box(wood,c+V{0,.454,.519},{2.991,.672,1.033});
    m.box(Seal,c+V{0,.109,.546},{2.73,.073,.771});
    m.box(CabMist,c+V{0,.054,.531},{2.645,.062,.686});
    for(int j=0;j<2;j++){
        V a=c+V{0,-.027,.209+j*.323};
        m.box(Alloy,a,{2.604,.177,.047});
        m.box(Light,a+V{0,-.051,.021},{2.602,.046,.019});
        for(int i=0;i<9;i++){
            V b=a+V{.276*(i-4),-.024,.036};
            if(j)for(int k=0;k<3;k++)lunch(m,b+up*(.073*k),(i%3));
            else for(double dx:{-.076,0.,.076})bottle(m,b+V{dx,0,0},i%4);
        }
    }
    m.box(Glazing,c+V{0,-.138,.532},{2.679,.014,.729});
    m.box(wood,c+V{0,.284,1.055},{3.201,.948,.091});
    m.box(Stripe,c+V{0,-.191,1.055},{3.182,.021,.041});
    if(!separate)for(int i:{-1,0,1}){
        V b=c+V{i*.452,.132,1.102};
        lunch(m,b,i+1);
        bottle(m,b+V{.163,0,0},i+1);
    }
    m.box(Console,c+V{-1.076,.148,1.179},{.535,.476,.156});
    m.box(Seal,c+V{-1.084,.229,1.327},{.465,.089,.238});
    m.box(Display,c+V{-1.084,.177,1.331},{.372,.025,.115});
    for(int i=0;i<6;i++)m.box(CabMist,c+V{-1.298+.087*i,.029,1.273},{.061,.187,.033});
}
}
