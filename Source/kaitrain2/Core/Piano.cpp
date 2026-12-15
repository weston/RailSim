#include "Piano.h"

namespace rail {
void uprightPiano(Model& m,V key,double pitch,bool separate,Surface casing){
    m.box(casing,key+V{-.266,0,-.195},{.298,1.563,1.059});
    m.box(casing,key+V{-.262,0,.335},{.315,1.591,.024});
    m.box(Iron,key+V{-.012,0,-.061},{.226,1.522,.071});
    m.box(Seal,key+V{-.013,0,-.029},{.197,1.488,.011});
    m.box(Carmine,key+V{-.082,0,.022},{.011,1.402,.019});
    m.box(casing,key+V{-.112,0,.081},{.067,1.424,.112});
    m.box(Bronze,key+V{-.076,0,.041},{.009,1.404,.006});
    m.box(CherryWood,key+V{-.073,0,.157},{.082,.641,.023});
    m.box(Bronze,key+V{-.068,0,.09},{.015,.16,.018});
    for(int n:{-1,1}){
        V cheek=key+V{0,.736*n,0};
        m.box(casing,cheek+V{-.02,0,-.021},{.259,.065,.131});
        m.box(casing,cheek+V{-.008,0,-.398},{.063,.072,.633});
        m.tube(Bronze,cheek-V{.008,0,.727},cheek-V{.008,0,.679},.054,10);
        // Two pages of staff paper seated on the music rack.
        V page=key+V{-.048,n*.102,.247};
        m.box(Linen,page,{.009,.198,.186});
        for(int i:{-1,1})for(int j=-2;j<=2;j++){
            V staff=page+V{.006,0,.046*i+.006*j};
            m.box(CherryWood,staff,{.002,.169,.0011});
            auto note=staff+V{.003,.032*j*i,0};
            m.box(Seal,note,{.003,.009,.006});
            m.box(Iron,note+V{.001,.004,.01},{.002,.001,.021});
        }
    }
    for(int i=-1;i<=1;i++)
        m.box(Bronze,key+V{-.063,i*.074,-.654},{.153,.043,.026});
    m.box(casing,key+V{.439,0,-.512},{.341,.741,.365});
    upholster(m,casing,key+V{.439,0,-.324},{.196,.406,.057},{.033,.041,.036},false);
    // In the viewer keys are instanced and move independently.
    if(separate)return;
    for(int i=0;i<52;i++){
        V v=key+V{0,(i-26.5)*pitch,0};
        m.box(Enamel,v-V{0,0,.012},{.15,pitch-.0016,.024});
        if(i%7!=1 && i%7!=4 && i!=51)
            m.box(Seal,v+V{-.029,pitch*.5,.008},{.092,.014,.016});
    }
}
}
