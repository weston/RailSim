#include "Narita.h"
#include "NumberPlate.h"

namespace rail::narita {
Model chair(bool green){
    // The regular seats have checked fabric and red wings. Give the
    // Green Car leather, adjustable head pads and flip-up T footrests.
    Model base,back;
    const auto trim=green?CocoaWeave:CharcoalWeave;
    const double width=green?.254:.241;
    upholster(base,trim,{.014,0,-.041},{.244,width,.068},{.071,.052,.046});
    base.box(Seal,{.011,0,-.142},{.434,.453,.071});
    upholster(back,trim,{-.041,0,.344},{.064,width,.42},{.056,.079,.071});
    upholster(back,trim,{.024,0,.125},{.056,width-.031,.157},{.027,.024,.046},false);
    if(green)upholster(back,trim,{.044,0,.427},{.037,.201,.207},{.029,.052,.061},false);
    for(int k:{-1,1}){
        const double y=(width+.024)*k;
        base.box(Iron,{-.152,y,-.024},{.051,.036,.327});
        upholster(base,Console,{.02,y,.164},{.214,.031,.036},{.046,.026,.023},false);
        base.box(Seal,{.231,y,.159},{.034,.063,.065});
        base.box(Silver,{.249,y,.159},{.005,.036,.023});
        for(double u:{-.011,.011})base.box(Rubber,{.252,y+u,.161},{.004,.005,.014});
        upholster(back,trim,{.008,k*(width-.037),.39},{.063,.043,.254},{.041,.031,.067},false);
        upholster(back,green?trim:PlumWeave,{.081,k*(width-.029),.662},{.089,.046,.124},{.066,.038,.062},false);
        back.box(Console,{-.113,k*.178,.274},{.017,.023,.298});
    }
    if(green){
        back.box(Silver,{-.102,0,.701},{.018,.189,.134});
        base.box(Rubber,{-.237,0,-.248},{.068,.044,.233});
        base.tube(Silver,{-.26,-.186,-.349},{-.26,.186,-.349},.028,11);
        for(int k:{-1,1})base.box(Console,{-.276,k*.113,-.336},{.115,.144,.042});
    }
    upholster(back,PlumWeave,{.073,0,.687},{.036,.155,.101},{.026,.016,.018},false);
    for(int k:{-1,1})back.beam(Linen,{.111,0,.677},{.111,.046*k,.704},.009,.006);
    back.box(CabSlate,{-.122,0,.329},{.024,.399,.224});
    back.box(Alloy,{-.138,0,.331},{.014,.368,.193});
    back.box(Console,{-.142,0,.447},{.028,.061,.037});
    back.box(Seal,{-.113,0,.097},{.02,.368,.139});
    for(int i=0;i<4;i++)back.box(Iron,{-.13,0,.049+i*.032},{.009,.343,.009});
    const double a=green?.147:.112;
    base.mount(back,{{-.166,0,.003},{std::cos(a),0,std::sin(a)},{0,1,0},{-std::sin(a),0,std::cos(a)}});
    return base;
}

namespace {
void suitcase(Model& m,double x,int k,Surface colour){
    const V at{x,k*1.113,bagFloor+.042};
    upholster(m,colour,at+V{0,0,.32},{.137,.224,.32},{.057,.056,.067},false);
    m.box(Rubber,at+V{.012,0,.319},{.012,.452,.565});
    for(int side:{-1,1}){
        m.tube(Rubber,at+V{.086*side,0,.646},at+V{.086*side,0,.681},.019,8);
        m.box(Rubber,at+V{side*.078,k*.101,-.018},{.03,.051,.045});
    }
    m.box(Seal,at+V{0,0,.678},{.182,.043,.03});
    for(int j:{-1,1})m.box(colour,at+V{j*.083,-k*.224,.321},{.037,.013,.456});
    m.box(Linen,at+V{-.069,-k*.229,.499},{.064,.01,.096});
}
void rack(Model& m,double d,int k,bool first){
    const double x=-d;
    // Four combination locks above each shelf and stainless rails on
    // the walnut dividers. Leave the first lower bay free for the shop.
    for(int j:{-1,1}){
        m.box(Timber,{x+.592*j,k*1.076,2.078},{.052,.746,1.863});
        m.tube(Alloy,{x+.591*j,k*.699,floor},{x+.591*j,k*.699,3.021},.029,9);
    }
    for(int i=0;i<3;i++){
        const double z=bagFloor+.846*i;
        m.box(Timber,{x,k*1.082,z-.036},{1.149,.701,.072});
        m.box(Seal,{x,k*1.059,z-.004},{1.127,.651,.011});
        m.box(Alloy,{x,k*.724,z-.042},{1.143,.024,.056});
        m.box(Yellow,{x,k*.71,z-.009},{1.132,.012,.013});
        if(!i)continue;
        for(int j=0;j<4;j++){
            const double u=x+(j-1.5)*.285;
            m.box(Iron,{u,k*.762,z-.103},{.246,.081,.067});
            m.box(Rubber,{u,k*.716,z-.103},{.215,.016,.05});
            for(int q=0;q<4;q++)m.box(Silver,{u-.039+.026*q,k*.704,z-.104},{.009,.008,.015});
            m.box(Bronze,{u+.083,k*.706,z-.108},{.019,.013,.018});
        }
    }
    if(!first){
        m.tube(Silver,{x-.584,.67*k,1.575},{x+.584,.67*k,1.575},.018,10);
        m.tube(Yellow,{x-.081,.67*k,1.575},{x+.081,.67*k,1.575},.022,9);
        suitcase(m,x-.29,k,CabBlue);
        suitcase(m,x+.039,k,Alloy);
        if(d>7.)suitcase(m,x+.357,k,Console);
    }
    if(d<5. || first){
        upholster(m,CocoaWeave,{x-.216,k*1.063,2.244},{.306,.222,.153},{.044,.047,.048},false);
        m.box(Seal,{x-.216,k*.845,2.233},{.156,.031,.024});
        for(int j:{-1,1})m.box(Oak,{x-.216+j*.187,k*1.062,2.235},{.033,.463,.266});
    }
}
void partition(Model& m,double d,int car,bool green){
    const double x=-d;
    const auto tone=green?CamphorWood:Plaster;
    for(int k:{-1,1}){
        m.box(tone,{x,k*1.036,2.28},{.057,1.036,2.281});
        m.box(Alloy,{x,k*.529,2.248},{.073,.023,2.202});
        m.box(MillGlass,{x+.024*k,k*.25,2.141},{.016,.493,1.971});
        m.box(Alloy,{x+.013*k,k*.489,2.141},{.038,.021,1.958});
    }
    m.box(Seal,{x,0,3.279},{.065,1.761,.329});
    for(int k:{-1,1}){
        numberPlate(m,{x+k*.038,-.695*k,3.28},{double(k),0,0},{0,double(k),0},
                    std::to_string(car+1),.117,Linen,Seal,false);
        m.box(StripLamp,{x+.036*k,0,3.176},{.009,.63,.014});
    }
}
void information(Model& m,double x){
    m.box(Seal,{x,0,3.269},{.106,1.163,.338});
    for(int k:{-1,1})for(int side:{-1,1}){
        V p{x+.061*k,.277*side,3.269};
        m.box(Enamel,p,{.028,.517,.279});
        m.box(Seal,p+V{.016*k,0,.097},{.007,.516,.074});
        m.box(Carmine,p+V{.016*k,0,-.032},{.007,.472,.022});
        for(int j=-2;j<=2;j++){
            m.box(Alloy,p+V{.022*k,.107*j,-.032},{.009,.016,.033});
            m.box(Iron,p+V{.022*k,.107*j,-.082},{.007,.067,.009});
        }
    }
}
void ceiling(Model& m,Plan p){
    const double range=p.stop()-p.start(),x=-p.start()-.5*range;
    const Surface trim=p.green()?CamphorWood:Plaster;
    m.box(Linen,{x,0,3.479},{range,2.784,.09});
    for(int k:{-1,1}){
        m.box(trim,{x,k*1.073,3.346},{range,.96,.162});
        m.box(StripLamp,{x,k*.657,3.263},{range,.061,.028});
        m.box(Alloy,{x,k*.747,3.301},{range,.043,.132});
        m.box(trim,{x,k*1.214,2.978},{range,.697,.068});
        m.box(Silver,{x,k*.844,2.992},{range,.059,.111});
        m.box(Iron,{x,k*.811,2.99},{range,.013,.074});
        m.box(Alloy,{x,k*1.498,2.866},{range,.097,.136});
        m.tube(Plaster,{-p.start(),k*1.487,2.824},{-p.stop(),k*1.487,2.824},.055,12);
        for(int i=0;i<p.rows;i++){
            const double d=-p.at(i);
            m.box(Plaster,{d,k*.801,2.991},{.237,.009,.051});
            for(int j:{-1,1}){
                const double y=j*.117+1.031*k;
                m.box(Rubber,{d,y,2.938},{.108,.091,.016});
                m.tube(Alloy,{d,y,2.949},{d,y,2.929},.036,10);
            }
            if(i%2==1)m.box(Plaster,{d-p.pitch()*.5,k*1.179,3.147},{.035,.689,.262});
        }
    }
    information(m,x);
    information(m,-p.start()-.144);
    information(m,-p.stop()+.151);
}
}
void interior(Model& m,Plan p,Seating* seats,bool separate){
    const auto lo=p.cab()?seam:0.,end=p.cab()?21.:20.;
    m.box(Carpet,{-(end+lo)*.5,0,floor-.053},{end-lo,3.133,.106});
    const double half=.5*(p.stop()-p.start()),x=-p.start()-half;
    m.box(SandWeave,{x,0,floor+.001},{2.*half,3.061,.002});
    partition(m,p.start()-.029,p.car,p.green());
    partition(m,p.stop()+.029,p.car,p.green());
    ceiling(m,p);
    for(int k:{-1,1}){
        rack(m,frontBag(p),k,!p.car && k<0);
        if(!p.green())rack(m,rearBag(p),k,false);
        m.box(p.green()?CamphorWood:Linen,{x,k*1.546,1.526},{2*half,.041,.829});
        if(!p.car || p.green()){
            m.box(Oak,{-20.013,k*1.055,2.302},{1.882,.961,2.316});
            if(p.green()){
                m.box(CamphorWood,{-16.953,k*.603,2.302},{3.996,.107,2.309});
                m.box(CamphorWood,{-15.144,k*1.04,2.302},{.079,1.026,2.309});
                m.box(Seal,{-16.638,k*.537,2.11},{.079,.031,.141});
            }
        }
    }
    if(p.accessible())for(int k:{-1,1}){
        const double x=-p.at(p.rows-1);
        m.box(CabBlue,{x,k*.594,floor+.008},{.899,.547,.013});
        m.box(Alloy,{x-.374,k*.594,floor+.027},{.033,.459,.031});
    }
    const Model fixed=separate?Model{}:chair(p.green());
    const double sign=p.green()?-1.:1.;
    for(int i=0;i<p.rows;i++)for(int j=0;j<4;j++){
        if(!p.fitted(i,j))continue;
        const V at{-p.at(i),p.side(j),floor+.458};
        m.box(Console,at+V{0,0,-.283},{.251,.209,.284});
        m.box(Iron,at+V{0,0,-.428},{.366,.273,.052});
        if(seats)seats->push_back({at,p.green()?-pi:0.});
        if(!separate)m.mount(fixed,{at,{sign,0,0},{0,sign,0}});
    }
}
}
