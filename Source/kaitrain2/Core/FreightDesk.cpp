#include "CabDetail.h"

namespace rail::desk {
namespace {
// A recessed metal frame around an upright moving pointer scale.
// The pressure and load estimates share the small gauge atlas update.
void strip(Model& m,V p,int index){
    m.box(Rubber,p+V{.009,0,0},{.035,.082,.222});
    m.box(Iron,p-V{.01,0,0},{.007,.069,.199});
    auto c=p-V{.014,0,0};
    double u=170.+29.*index;
    m.decal(Panel,c+V{0,.03,.091},c+V{0,.03,-.091},c+V{0,-.03,-.091},c+V{0,-.03,.091},
            (u+.5)/1024.,242.5/512.,(u+24.5)/1024.,309.5/512.);
}
void annunciator(Model& m,V at,int rows,int columns){
    m.box(Rubber,at+V{.011,0,0},{.028,columns*.059+.012,rows*.053+.009});
    for(int j=0;j<columns;j++)for(int i=0;i<rows;i++){
        auto p=at+V{-.004,(j-(columns-1)*.5)*.059,(i-(rows-1)*.5)*.053};
        auto surface=i==rows-1 && j==1?RedLight:i==0 && j==0?Display:i==j?Linen:Iron;
        m.box(surface,p,{.009,.05,.041});
        m.box(Seal,p-V{.005,0,0},{.001,.032,.005});
    }
}
void shelf(Model& m,V p,Surface paint,bool segmented){
    // The centre of the pressed counter is set back for knee clearance.
    m.box(paint,p+V{.371,0,-.599},{.511,2.58,1.13});
    m.box(Console,p+V{.492,0,.084},{.229,2.74,.523});
    m.box(paint,p+V{.177,0,-.078},{.645,2.67,.156});
    m.box(Iron,p+V{.057,0,-.188},{.49,1.021,.026});
    for(int side:{-1,1}){
        double y=side*.948;
        m.box(paint,p+V{-.184,y,-.078},{.082,.775,.156});
        m.tube(paint,p+V{-.224,y-.382,-.078},p+V{-.224,y+.382,-.078},.078,24);
        m.box(Seal,p+V{.013,y,-.357},{.189,.72,.342});
        for(int i=0;i<9;i++)
            m.box(Iron,p+V{-.083,y,-.223-i*.023},{.016,.537,.009});
        if(segmented)m.box(Iron,p+V{.044,side*.554,-.002},{.536,.005,.006});
        for(int j:{-1,1}){
            auto q=p+V{-.149,side*.345+j*.079,-.081};
            m.tube(Silver,q,q-V{.017,0,0},.017);
            m.tube(Iron,q-V{.017,0,0},q-V{.019,0,0},.008);
        }
    }
    V a=p+V{-.153,.16,-.071};
    for(int side:{-1,1})
        m.tube(Alloy,a+V{0,side*.169,0},a+V{-.057,side*.169,0},.023,14);
    m.tube(Silver,a+V{-.057,-.179,0},a+V{-.057,.179,0},.018,14);
    indicator(m,p+V{-.15,-.219,-.081},Carmine);
}
void gate(Model& m,V base,bool brake,bool single){
    double w=single?.184:.13;
    m.box(Alloy,base,{.249,w,.011});
    m.box(Seal,base+V{0,0,.006},{.216,.048,.005});
    for(int j=-5;j<=5;j++){
        m.box(j==0?RedLight:Iron,base+V{.019*j,.04,.007},{.004,j%5?.016:.029,.004});
        m.box(j>0 && brake?Carmine:Rubber,base+V{.019*j,-.043,.007},{.009,.009,.004});
    }
    for(int k:{-1,1})for(int j:{-1,1}){
        auto q=base+V{.112*k,(w*.5-.014)*j,.005};
        m.tube(Silver,q,q+V{0,0,.004},.005,7);
    }
}
void marker(Model& m,V p){
    m.box(Seal,p,{.041,.244,.074});
    V c=p-V{.021,0,0};
    m.decal(Panel,c+V{0,.114,.031},c+V{0,.114,-.031},c+V{0,-.114,-.031},c+V{0,-.114,.031},
            .003,243./512.,.158,306./512.);
}
}

Model freightHandle(const Spec& s,int index){
    Model m;
    const bool brake=index!=0, cargo=s.series==Series::M250;
    const bool wood=s.series==Series::SevenStars;
    const double h=cargo?.128:brake?.15:.145;
    const Surface grip=wood?Timber:Rubber;
    m.tube(Seal,{0,0,0},{0,0,.034},.021,12);
    m.tube(wood?Bronze:Silver,{0,0,.013},{0,0,h-.023},.015,12);
    m.tube(Iron,{0,0,h-.053},{0,0,h},.025,12);
    if(brake && s.bodySeries()==Series::EH500){
        m.tube(grip,{0,0,h-.03},{0,0,h+.021},.039,20);
        m.tube(Seal,{0,0,h+.021},{0,0,h+.028},.031,20);
    }else{
        double a=brake?-.041:cargo?-.157:-.092,b=brake?.219:-a;
        m.tube(grip,{0,a,h},{0,b,h},.031,18);
        for(int k:{-1,1}){
            double y=k>0?b:a;
            m.tube(wood?Bronze:Silver,{0,y,h},{0,y+k*.01,h},.033,20);
            m.tube(Seal,{0,y,h},{0,y+k*.013,h},.023,16);
        }
    }
    return m;
}

void freight(Model& m,const Spec& s){
    const bool twin=s.bodySeries()==Series::EH500,cargo=s.series==Series::M250,cruise=s.series==Series::SevenStars;
    const Surface hood=cruise?Timber:Seal,paint=cruise?Oak:cargo?CabSlate:twin?CabMist:Zinc;
    V dialAt{-s.nose()+.937,meterOffset(s),2.736+deskRise(s)};
    V origin=dialAt-V{0,dialAt.y,0};
    shelf(m,origin+V{-.27,0,-.224},paint,!cargo);
    // The raised part of the visor is over the speedometer. Leave a
    // clear gap around the second instrument bank on the right.
    m.box(hood,origin+V{.151,0,-.024},{.214,2.64,.386});
    m.box(hood,origin+V{.151,.554,.171},{.214,.956,.05});
    m.box(Rubber,origin+V{.332,0,.175},{.283,2.643,.014});
    visor(m,hood,origin+V{-.058,.589,-.005},.757,.215,.204);
    for(double y:{-.845,.755}){
        V v=origin+V{.326,y,.183};
        m.box(Iron,v,{.135,.642,.006});
        for(int j=-6;j<=6;j++)
            m.box(Rubber,v+V{0,j*.045,.004},{.116,.013,.006});
    }
    circularMeter(m,dialAt+V{.012,0,0});
    V p=dialAt+V{.014,.333,0};
    dial(m,p,.122,0);
    if(cruise){
        // The game carries the warm interior trim through to the cab.
        for(int n=0;n<2;n++)dial(m,dialAt+V{.014,-.328-n*.255,0},.113,n?4:1);
        for(V c:{dialAt,p}){
            double radius=c.y>dialAt.y?.128:.147;
            m.tube(Bronze,c+V{.013,0,0},c+V{.022,0,0},radius,32);
        }
        m.box(Bronze,origin+V{.023,.583,.17},{.016,1.363,.009});
        m.box(Bronze,origin+V{-.415,0,-.247},{.007,1.076,.016});
        annunciator(m,origin+V{.031,1.238,.031},3,2);
    }else{
        for(int i=0;i<(twin?3:2);i++)strip(m,dialAt+V{.017,-.238-i*.089,.011},i);
        if(!cargo){
            strip(m,dialAt+V{.021,.573,.017},2);
            strip(m,dialAt+V{.021,.665,.017},0);
        }else annunciator(m,origin+V{.024,1.222,.012},4,3);
        annunciator(m,dialAt+V{-.009,-.014,.158},1,4);
        rotary(m,dialAt+V{.033,.174,.051},true);
        indicator(m,dialAt+V{.029,.175,-.053},RedLight);
        // Selector and two rows of lamps to the right of the line meter.
        double selector=twin?-.027:.038;
        rotary(m,origin+V{.021,selector,.062},false);
        annunciator(m,origin+V{.024,selector,-.072},2,twin?3:4);
    }
    if(twin){
        m.box(Console,origin+V{.081,-.41,-.012},{.151,.672,.385});
        m.box(Iron,origin+V{.031,-.41,.144},{.186,.679,.035});
        annunciator(m,origin+V{-.003,-.355,.006},4,4);
        for(int i=-1;i<=1;i++)strip(m,origin+V{-.012,-.636+.099*i,.006},i+1);
    }else {
        annunciator(m,origin+V{.026,-.324,.018},4,3);
        for(int i=-1;i<=1;i++)indicator(m,origin+V{.034,-.49,.073*i},i==1?RedLight:Iron);
        if(!cruise)dial(m,origin+V{.013,-.658,.005},.099,1);
    }
    schedule(m,origin+V{-.025,-.989,-.003},.335);
    V base=origin+V{-.27,0,-.224};
    for(int i=0;i<controllerCount(s,Car::Lead);i++)gate(m,origin+pivot(s,i),i!=0,cargo);
    if(cargo)keys(m,base+V{.011,.284,.01},5);
    else keys(m,base+V{.034,.609,.01},4,twin);
    marker(m,origin+V{.006,-.347,-.137});
    V at=base+V{.041,-.489,.009};
    callSet(m,at+V{-.086,-.543,0},cruise);
    for(int j=-1;j<=1;j++){
        V q=at+V{0,j*.131,0};
        m.box(Iron,q,{.106,.095,.023});
        m.tube(Silver,q,q+V{-.016,0,.073},.008,9);
        m.tube(j==1?Carmine:Seal,q+V{-.013,0,.062},q+V{-.02,0,.093},.017,12);
    }
}
}
