#include "Hinotori.h"

namespace rail::hino {
std::array<Frame,3> position(bool premium,double fraction){
    // Forward runners under the base counteract the arc of the headrest.
    // Only moving upholstery is transformed. The shell, tray, reading
    // lamps, controls and drinks shelf never follow the reclining back.
    double t=std::clamp(fraction,0.,1.);
    const double slide=t*(premium?.211:.144),dip=-.026*t;
    const double angle=.126+(premium?.265:.193)*t,leg=(premium?.974:.162)*t;
    auto frame=[](V p,double a){
        return Frame{p,{std::cos(a),0,std::sin(a)},{0,1,0},{-std::sin(a),0,std::cos(a)}};
    };
    return {frame({slide,0,dip},.079*t),
            frame({slide-.181,0,dip-.004},angle),
            frame({slide+.221,0,dip-.067},leg)};
}
Chair chair(bool premium){
    Chair parts;
    auto& [shell,base,back,leg]=parts;
    const double hw=premium?.266:.233;
    const Surface leather=premium?IvoryWeave:SandWeave;
    const Surface edge=premium?GoldWeave:CharcoalWeave;
    const Surface casework=premium?CocoaWeave:CharcoalWeave;
    // A continuous wraparound fixed back shell with walnut tray.
    upholster(shell,casework,{-.39,0,.277},{.032,hw+.063,.557},{.024,.061,.082});
    shell.box(casework,{-.155,0,-.209},{.231,2*hw,.139});
    shell.box(Alloy,{-.426,0,.342},{.017,.354,.318});
    shell.box(premium?CherryWood:Console,{-.439,0,.339},{.017,.344,.296});
    shell.tube(Silver,{-.454,-.17,.534},{-.454,.17,.534},.012,10);
    shell.box(Iron,{-.453,0,.514},{.014,.053,.063});
    shell.box(casework,{-.435,0,.026},{.031,.365,.16});
    shell.tube(Silver,{-.451,-.168,.113},{-.451,.168,.113},.009,8);
    for(int k:{-1,1}){
        const double y=(hw+.038)*k;
        upholster(shell,casework,{-.278,y,.332},{.127,.031,.459},{.082,.026,.067},false);
        upholster(shell,casework,{-.009,y,-.051},{.319,.036,.216},{.061,.027,.057},false);
        upholster(shell,leather,{.037,y,.169},{.242,.036,.038},{.044,.023,.023},false);
        shell.box(Console,{.16,y,.208},{.132,.064,.008});
        if(premium){
            for(int j=-1;j<=1;j++)for(int r:{-1,1})
                shell.box(j==1 && r==1?Display:Silver,{.162+j*.038,y+r*.014,.213},{.022,.011,.003});
            shell.box(CherryWood,{.337,y,.181},{.142,.089,.018});
            shell.box(Silver,{.334,y,.17},{.149,.096,.008});
            shell.tube(Iron,{-.157,y,.671},{-.141,y,.671},.031,12);
            shell.tube(StripLamp,{-.14,y,.671},{-.137,y,.671},.018,12);
        }else shell.box(Alloy,{.142,y,.214},{.063,.019,.006});
    }
    upholster(base,leather,{.017,0,-.061},{.241,hw,.067},{.073,.042,.049});
    for(int k:{-1,1}){
        upholster(base,leather,{.015,k*(hw-.049),-.038},{.221,.048,.061},{.079,.035,.056},false);
        upholster(back,leather,{.059,k*(hw-.051),.363},{.075,.052,.315},{.056,.041,.066},false);
        if(premium)upholster(back,leather,{.051,k*(hw-.023),.729},{.107,.055,.127},{.064,.041,.046},false);
    }
    upholster(back,edge,{-.001,0,.427},{.049,hw,.417},{.036,.081,.072});
    for(int j=0;j<3;j++)
        upholster(back,leather,{.046,0,.122+.209*j},{.056,hw-.034,.112},{.038,.032,.026},false);
    if(premium){
        upholster(back,leather,{.119,0,.727},{.077,.169,.104},{.042,.063,.049});
        for(int k:{-1,1})back.beam(GoldWeave,{.199,0,.731},{.197,.043*k,.76},.011,.004);
    }else{
        upholster(back,leather,{.047,0,.727},{.078,hw,.116},{.043,.068,.067});
        upholster(back,CharcoalWeave,{.124,0,.723},{.013,.135,.104},{.011,.025,.016},false);
        back.box(Stripe,{.138,0,.676},{.004,.036,.008});
    }
    leg.box(Console,{-.061,0,-.135},{.063,.316,.222});
    upholster(leg,leather,{0,0,-.131},{.041,hw-.018,.134},{.036,.061,.037},false);
    if(premium)leg.box(GoldWeave,{0,0,-.264},{.072,.392,.024});
    return parts;
}
Model upright(const Chair& parts,bool premium){
    auto poses=position(premium,0.);
    Model m=parts[0];
    for(int q=0;q<3;q++)m.mount(parts[q+1],poses[q]);
    return m;
}
}
