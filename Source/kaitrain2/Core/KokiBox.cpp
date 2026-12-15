#include "Koki.h"
#include "NumberPlate.h"

namespace rail::koki {
namespace {
// The 19D opens from both sides. Raised corrugations run up to
// the smooth marking strip and return along each folded edge.
void door(Model& m,int k,Surface tin,Surface ink,int style){
    constexpr double half=boxLength*.5;
    V out{0,double(k),0},across{-double(k),0,0};
    auto at=[&](double x,double z,double y=0){return V{0,0,z}+out*(1.123+y)+across*x;};
    m.box(tin,at(0,1.245,.014),{3.582,.047,2.362});
    m.box(Iron,at(0,1.248,.041),{.028,.012,2.348});
    for(int j:{-1,1}){
        // Shallow pressed channels on each of the paired leaves.
        for(int i=0;i<8;i++){
            double mid=j*(.133+.211*i);
            for(int upper:{0,1}){
                const double a=upper?1.901:.161,b=upper?2.379:.731;
                auto fold=[&](double x,double y,double z){return at(mid+x,z,y);};
                V u=fold(-.067,.061,a+.049),v=fold(.067,.061,a+.049);
                V w=fold(.067,.061,b-.049),t=fold(-.067,.061,b-.049);
                m.quad(tin,u,v,w,t);
                m.quad(tin,fold(-.091,.037,a),u,t,fold(-.091,.037,b));
                m.quad(tin,v,fold(.091,.037,a),fold(.091,.037,b),w);
                m.quad(tin,t,w,fold(.091,.037,b),fold(-.091,.037,b));
                m.quad(tin,fold(-.091,.037,a),fold(.091,.037,a),v,u);
            }
        }
        for(double z:{.119,2.411})
            m.box(tin,at(.913*j,z,.056),{1.784,.051,.061});
        m.box(tin,at(.879*j,1.212,.043),{1.687,.016,.057});
        m.box(ink,at(.911*j,1.226,.057),{1.573,.008,.038});
        for(double x:{.077,1.706})m.box(tin,at(j*x,1.229,.049),{.039,.04,2.358});
        for(double z:{.303,.847,1.701,2.219}){
            m.box(tin,at(j*1.701,z,.066),{.203,.032,.072});
            m.box(Zinc,at(j*1.774,z,.088),{.071,.027,.045});
        }
        m.box(Iron,at(j*.21,.851,.064),{.267,.034,.066});
        m.box(CabSlate,at(j*.068,.882,.086),{.064,.016,.171});
        m.box(tin,at(j*.149,.813,.088),{.121,.013,.051});
        for(double z:{.293,2.184})m.box(Iron,at(.039*j,z,.061),{.036,.037,.213});
        m.box(tin,at(j*(half-.059),1.257,.025),{.104,.11,2.424});
        for(double z:{.077,2.426}){
            m.box(tin,at(j*(half-.069),z,.059),{.132,.049,.121});
            m.box(Seal,at(j*(half-.069),z,.086),{.061,.006,.041});
        }
        // Floor fork cut-outs and warning yellow end markings.
        m.box(tin,at(.849*j,.072,.032),{1.662,.094,.126});
        m.box(Yellow,at(j*.944,.058,.084),{.323,.013,.069});
        m.box(Seal,at(j*.944,.057,.093),{.256,.011,.042});
    }
    numberPlate(m,at(.848,1.652,.053),out,across,"KAI",.318,ink,tin,false);
    numberPlate(m,at(1.081,.904,.053),out,across,"19D",.127,ink,tin,false);
    numberPlate(m,at(-1.243,.918,.054),out,across,"KT",.112,ink,tin,false);
    for(int j=0;j<3;j++){
        m.box(ink,at(1.395,.331+j*.053,.073),{.146-j*.026,.008,.018});
        m.box(ink,at(-1.279,1.014+j*.039,.063),{.361-j*.037,.01,.014});
    }
    if(style==2){
        m.box(CabBlue,at(0,1.324,.065),{3.32,.008,.067});
        V p=at(-1.116,1.601,.061);
        m.quad(CabBlue,p-across*.387,p+V{0,0,-.193},p+across*.387,p+V{0,0,.193});
        m.box(Shell,p+out*.014,{.356,.012,.046});
    }
}
}
Model dryBox(int style){
    Model m;
    const Surface tin=style==2?Shell:style?Copper:Carmine,ink=style==2?CabBlue:Shell;
    m.box(tin,{0,0,1.248},{boxLength-.152,2.269,2.438});
    m.box(tin,{0,0,.041},{boxLength-.09,2.286,.082});
    for(int j=-7;j<=7;j++){
        m.box(tin,{.211*j,0,2.478},{.106,2.195,.044});
        m.box(tin,{.211*j-.062,0,2.476},{.018,2.16,.03});
    }
    for(int k:{-1,1}){
        door(m,k,tin,ink,style);
        const double x=k*(boxLength*.5-.057);
        m.box(tin,{x,0,1.249},{.054,2.361,2.46});
        for(int j=-5;j<=5;j++)m.box(tin,{x+k*.022,j*.189,1.251},{.026,.094,2.224});
        for(double z:{.077,2.432})m.box(tin,{x,0,z},{.071,2.398,.103});
        numberPlate(m,{x+.041*k,.458*k,2.154},{double(k),0,0},{0,double(k),0},"19D",.14,ink,tin,false);
    }
    return m;
}
}
