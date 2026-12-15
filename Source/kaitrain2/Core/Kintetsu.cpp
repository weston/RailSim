#include "Kintetsu.h"

namespace rail::kintetsu {
// Shared equipment for the two full-length standard-gauge expresses.
void underframe(Model& m,double mid,bool motor){
    for(int k:{-1,1}){
        for(int j=-3;j<=3;j++){
            const double x=-mid+j*1.313;
            const double r=j%3==0?.103:.112;
            if((k==1 && !motor && std::abs(j)>=2) || (k<0 && j==3)){
                for(double z:{.547,.794}){
                    m.tube(Iron,{x-.608,.988*k,z},{x+.608,.988*k,z},r,14);
                    for(double d:{-.448,.44})
                        m.tube(Alloy,{x+d-.017,.988*k,z},{x+d+.017,.988*k,z},r+.013,12);
                }
            }else{
                const bool vent=(k==1 && motor) || j%2==0;
                m.box(Iron,{x,.825*k,.679},{1.284,.782,.542});
                m.box(Alloy,{x,1.229*k,.676},{1.243,.031,.51});
                for(int q:{-1,1}){
                    const double centre=x+.301*q;
                    m.box(vent?Iron:Zinc,{centre,1.248*k,.676},{.574,.012,.471});
                    if(vent){
                        for(int i=-4;i<=4;i++)
                            m.box(Alloy,{centre,1.258*k,.678+i*.047},{.574,.017,.021});
                    }else{
                        m.box(Iron,{x+.071*q,1.258*k,.665},{.063,.019,.109});
                        m.box(Silver,{x+.071*q,1.269*k,.668},{.02,.012,.067});
                    }
                }
            }
        }
    }
}
void airUnit(Model& m,double h,double x,double w,double height){
    m.box(Alloy,{x,0,h+.032},{w,2.017,.193});
    m.box(Zinc,{x,0,h+height*.5},{w-.117,1.976,height});
    for(int k:{-1,1}){
        m.box(Body,{x,.988*k,h+height-.04},{w-.195,.083,.06});
        for(int side:{-1,1}){
            const double u=x+side*(w*.5-.619);
            m.box(Iron,{u,.996*k,h+height*.492},{.976,.026,height*.638});
            for(int i=-7;i<=7;i++)
                m.box(Alloy,{u+.06*i,1.016*k,h+height*.5},{.017,.026,height*.636});
        }
        for(int i=0;i<2;i++){
            const double d=x+(i-.5)*w*.452;
            const V pos{d,k*.478,h+height+.002};
            m.tube(Iron,pos,pos+V{0,0,.016},.391,19);
            for(int j=-5;j<=5;j++){
                const double v=.067*j;
                m.box(Alloy,pos+V{v,0,.024},{.027,2.*std::sqrt(.15-v*v),.023});
            }
        }
    }
}
void lockers(Model& m,double d,double sign,int count){
    for(int i=0;i<count;i++){
        const double x=-d-i*.398;
        for(int j=0;j<3;j++){
            const double z=1.15+.357+j*.562;
            m.box(CabSlate,{x,sign*1.248,z},{.401,.596,.573});
            m.box(CabBlue,{x,sign*.935,z},{.387,.033,.547});
            m.box(Console,{x+.134,sign*.914,z-.044},{.064,.024,.107});
            m.box(Alloy,{x+.134,sign*.892,z-.039},{.033,.028,.079});
            m.box(Plaster,{x-.116,sign*.916,z+.217},{.083,.014,.045});
        }
    }
}
void lobby(Model& m,double d,double width){
    const double x=-d;
    for(int k:{-1,1}){
        m.box(CamphorWood,{x,k*1.027,2.296},{width,.997,2.287});
        m.box(Silver,{x,k*.496,2.296},{width+.028,.042,2.292});
    }
    m.box(Oak,{x,0,3.297},{width,1.018,.238});
    m.box(Glazing,{x,0,2.229},{.019,.942,1.899});
    m.box(Seal,{x,0,3.301},{width+.028,.779,.151});
    for(int k:{-1,1})m.box(StripLamp,{x+k*(width+.027)*.5,0,3.297},{.004,.471,.023});
}
}
