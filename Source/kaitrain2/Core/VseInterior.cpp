#include "Vse.h"
#include "NumberPlate.h"

namespace rail::vse {
Model chair(){
    Model m,back;
    // The three stitched panels have a slight roll at the seams.
    upholster(m,SafflowerWeave,{.024,0,-.049},{.232,.254,.067},{.064,.039,.059});
    m.box(CharcoalWeave,{.014,0,-.134},{.446,.498,.056});
    const Surface finish=CherryWood;
    for(int k:{-1,1}){
        const double y=k*.278;
        m.beam(CharcoalWeave,{-.134,y,-.116},{.156,y,.099},.042,.062);
        m.box(Alloy,{.038,y,.123},{.408,.049,.057});
        upholster(m,finish,{.034,y,.164},{.213,.029,.032},{.033,.018,.022},false);
        m.box(Silver,{.193,y,.111},{.086,.051,.044});
        m.tube(Seal,{.19,y*.887,.113},{.19,y*.95,.113},.015,9);
        m.box(CharcoalWeave,{-.184,y,.045},{.084,.052,.288});
    }
    upholster(back,CharcoalWeave,{-.076,0,.384},{.054,.264,.435},{.023,.039,.064});
    for(int i=0;i<3;i++)
        upholster(back,SafflowerWeave,{.023-i*.007,0,.118+.234*i},{.089,.257,.116},{.046,.043,.031},false);
    upholster(back,SafflowerWeave,{.041,0,.728},{.087,.248,.086},{.043,.053,.049},false);
    for(int k:{-1,1}){
        upholster(back,SafflowerWeave,{.047,k*.217,.451},{.081,.043,.223},{.064,.024,.067},false);
        m.tube(Alloy,{-.176,k*.239,.053},{-.176,k*.283,.053},.047,11);
        back.box(CherryWood,{-.146,k*.216,.298},{.027,.029,.287});
    }
    // A narrow band of ply wraps the rear edge of the curved headrest.
    for(int i=0;i<10;i++)
        back.box(i%3==1?Oak:CherryWood,{-.125,0,.588+.019*i},{.018,.47,.012});
    upholster(back,Oak,{-.147,0,.301},{.023,.212,.138},{.015,.041,.029},false);
    back.tube(Alloy,{-.165,-.173,.473},{-.165,.173,.473},.016,9);
    back.box(Console,{-.165,0,.469},{.046,.047,.043});
    back.box(CharcoalWeave,{-.137,0,.031},{.041,.39,.158});
    back.box(Seal,{-.171,0,.111},{.012,.411,.012});
    constexpr double angle=.133;
    m.mount(back,{{-.167,0,.013},{std::cos(angle),0,std::sin(angle)},{0,1,0},{-std::sin(angle),0,std::cos(angle)}});
    return m;
}

namespace {
void ceiling(Model& m,double a,double b,const Saloon& p){
    // Timber shelves sit below an illuminated barrel vault. The lower
    // ceiling on 3 and 8 makes room for four roof-mounted collectors.
    const bool cafe=p.cafe();
    auto edge=[&](double d,int i){
        const double u=pi*i/36.;
        return V{-d,1.593*std::sin(u),2.822+(cafe?.461:.823)*std::cos(u)};
    };
    for(int i=-18;i<18;i++){
        m.quad(Linen,edge(a,i),edge(a,i+1),edge(b,i+1),edge(b,i));
        if(!cafe && i%2)m.beam(Linen,edge(a,i),edge(b,i),.009,.018);
    }
    // Shelves and lighting rails stop at the door vestibule. The
    // headliner continues uninterrupted across to the gangway.
    if(!p.end()){
        if(p.car<5 && !cafe)a=1.956;
        else if(cafe && p.car==7)a=5.406;
        else if(cafe)b=7.878;
        else b=11.296;
    }
    const double x=-.5*(a+b),length=b-a;
    for(int k:{-1,1}){
        const double h=cafe?2.887:3.044;
        m.box(Light,{x,k*1.211,h},{length,.091,.019});
        m.box(CherryWood,{x,k*1.389,h-.064},{length,.402,.064});
        m.box(Oak,{x,k*1.171,h-.023},{length,.064,.149});
        m.box(CherryWood,{x,k*1.159,h+.031},{length,.111,.047});
        m.tube(Silver,{-a,k*1.116,h-.065},{-b,k*1.116,h-.065},.014,8);
        if(cafe)continue;
        m.box(Oak,{x,k*1.481,2.778},{length,.189,.274});
        m.box(Console,{x,k*1.281,h-.097},{length,.104,.029});
        for(double d=a+.618;d<b;d+=pitch){
            m.box(Seal,{-d,k*1.286,h-.119},{.137,.114,.021});
            for(int j:{-1,1})
                m.tube(Light,{-d+j*.036,k*1.276,h-.119},{-d+j*.036,k*1.276,h-.138},.024,8);
        }
    }
}
void screen(Model& m,double x,int sign,bool cafe){
    for(int k:{-1,1}){
        m.box(Oak,{x,k*1.014,1.999},{.071,1.085,1.851});
        m.box(CherryWood,{x,k*.51,1.989},{.091,.089,1.799});
        m.box(Linen,{x,k*.47,2.951},{.106,.243,.218});
        m.tube(Alloy,{x+sign*.07,k*.58,1.409},{x+sign*.07,k*.58,2.022},.021,9);
        m.box(Display,{x+sign*.04,k*.717,2.476},{.027,.139,.218});
    }
    m.box(Linen,{x,0,2.922},{.082,2.776,.319});
    m.box(Oak,{x,0,3.079},{.091,2.303,.183});
    m.box(Console,{x+sign*.069,0,2.988},{.062,.814,.326});
    m.box(Seal,{x+sign*.084,0,2.987},{.049,.762,.283});
    numberPlate(m,{x+sign*.115,0,2.982},{double(sign),0,0},{0,double(sign),0},"VSE",.121,Linen,Seal,false);
    if(cafe)return;
    for(int i=-13;i<13;i++){
        auto at=[&](int i,bool upper){
            const double u=i*pi/36.;
            return V{x,1.593*std::sin(u),upper?2.822+.823*std::cos(u):3.069};
        };
        m.quad(Linen,at(i,false),at(i+1,false),at(i+1,true),at(i,true));
    }
    for(int k:{-1,1}){
        m.tube(CherryWood,{x+sign*.021,k*.97,2.918},{x+sign*.021,k*1.433,2.918},.021,9);
        m.box(Seal,{x+sign*.071,k*1.064,2.814},{.03,.414,.041});
        m.box(Light,{x+sign*.087,k*1.064,2.814},{.016,.383,.026});
    }
}
// Porcelain on the club tables. Sweep the lip, bowl, foot and saucer as
// one profile, leaving the inside visible above the tea.
void service(Model& m,V p,int k,bool saucer){
    auto circle=[&](int i,double r,double z){
        const double a=i*pi/10;
        return p+V{std::cos(a)*r,std::sin(a)*r,z};
    };
    auto lip=[&](Surface finish,double a,double z,double b,double h){
        for(int i=0;i<20;i++)
            m.quad(finish,circle(i,a,z),circle(i+1,a,z),circle(i+1,b,h),circle(i,b,h));
    };
    if(saucer){
        lip(Shadow,.058,0,.083,.001);
        lip(Paint,.042,.004,.078,.013);
        lip(Paint,.078,.013,.078,.016);
        lip(Paint,.078,.016,.043,.008);
        m.tube(Paint,p+V{0,0,.004},p+V{0,0,.008},.044,20);
    }
    lip(Paint,.029,.007,.032,.017);
    lip(Paint,.032,.017,.044,.039);
    lip(Paint,.044,.039,.047,.078);
    lip(Stripe,.047,.078,.047,.081);
    lip(Paint,.047,.081,.048,.088);
    lip(Paint,.048,.088,.044,.088);
    lip(Paint,.044,.088,.043,.068);
    lip(Iron,.043,.068,.043,.056);
    m.tube(CherryWood,p+V{0,0,.055},p+V{0,0,.061},.044,20);
    auto handle=[&](int j){
        const double t=j*pi/9.;
        return p+V{0,k*(.04+.028*std::sin(t)),.054+.021*std::cos(t)};
    };
    for(int j=0;j<9;j++)m.tube(Paint,handle(j),handle(j+1),.005,7);
}
// Facing pairs have a laminated table, cup recesses and an ash divider.
void table(Model& m,V c,int k){
    m.box(Iron,c-V{0,0,.342},{.144,.115,.632});
    m.box(CherryWood,c,{.493,.99,.061});
    upholster(m,Oak,c+V{0,0,.024},{.246,.492,.018},{.037,.047,.011},false);
    for(int d:{-1,1})for(int j:{-1,1}){
        const V p=c+V{d*.144,j*.255,.039};
        m.tube(Alloy,p,p+V{0,0,.009},.053,15);
        m.tube(Console,p+V{0,0,.009},p+V{0,0,.011},.044,15);
    }
    for(int d:{-1,1}){
        auto x=c.x+d*1.074;
        m.box(CherryWood,{x,c.y,2.008},{.055,1.143,1.78});
        m.box(Oak,{x,c.y,2.021},{.081,.987,1.609});
        m.box(CherryWood,{x,c.y-k*.539,2.151},{.088,.107,2.045});
        m.box(Alloy,{x,c.y-k*.543,2.871},{.109,.121,.025});
    }
    service(m,c+V{-.144,.255*k,.052},-k,true);
    service(m,c+V{.144,-.255*k,.052},k,true);
    const V base=c+V{0,.415*k,.042};
    m.tube(Alloy,base,base+V{0,0,.017},.055,18);
    m.tube(Silver,base,base+V{0,0,.405},.012,10);
    m.tube(Light,base+V{0,0,.284},base+V{0,0,.412},.081,18);
    for(int i=0;i<36;i++){
        auto edge=[&](int j,bool high){
            const double t=j*pi/18.,r=(high?.069:.094)+.004*(j%2);
            return base+V{std::cos(t)*r,std::sin(t)*r,high?.453:.288};
        };
        m.quad(Linen,edge(i,false),edge(i+1,false),edge(i+1,true),edge(i,true));
        for(bool h:{false,true})m.beam(CherryWood,edge(i,h),edge(i+1,h),.006,.006);
    }
}
void counter(Model& m,int k){
    // The two counters face the aisle on opposite sides of their cars.
    Model c;
    const double center=6.094;
    c.box(CherryWood,{-center,1.071,1.594},{2.66,.973,.949});
    c.box(Oak,{-center,.587,1.62},{2.741,.073,.814});
    for(int j=-13;j<=13;j++)c.box(CherryWood,{-center+j*.099,.544,1.62},{.014,.014,.789});
    upholster(c,Linen,{-center,.976,2.091},{1.446,.576,.048},{.133,.184,.028});
    c.box(CherryWood,{-center,1.431,2.426},{2.824,.206,.695});
    c.box(Oak,{-center,1.279,2.618},{2.773,.589,.053});
    c.box(Seal,{-center,1.084,2.57},{2.67,.104,.078});
    c.box(Light,{-center,1.084,2.519},{2.631,.039,.046});
    for(int j=0;j<12;j++){
        const V p{-center-1.214+.217*j,1.156,2.138};
        c.tube(j%3?Linen:CabMist,p,p+V{0,0,.159},.066,13);
        c.tube(Iron,p+V{0,0,.159},p+V{0,0,.162},.051,13);
        c.tube(Alloy,p+V{0,0,.134},p+V{0,0,.144},.068,12);
    }
    // Twin group espresso machine and serving tray.
    c.box(Alloy,{-6.819,.856,2.381},{.542,.268,.441});
    c.box(Console,{-6.819,.702,2.423},{.497,.138,.129});
    for(int d:{-1,1}){
        c.tube(Silver,{-6.819+.135*d,.668,2.364},{-6.819+.135*d,.668,2.308},.041,11);
        c.tube(Seal,{-6.819+.135*d,.645,2.331},{-6.819+.179*d,.504,2.331},.017,10);
        c.box(Light,{-6.819+.135*d,.623,2.429},{.066,.021,.026});
        for(int i=-1;i<=1;i++)c.tube(i==0?Carmine:Silver,
            {-6.819+.135*d+.056*i,.637,2.395},{-6.819+.135*d+.056*i,.62,2.395},.013,8);
    }
    c.box(Seal,{-6.819,.699,2.543},{.393,.067,.081});
    numberPlate(c,{-6.819,.658,2.543},{0,-1,0},{1,0,0},"COFFEE",.044,Linen,Seal,false);
    c.box(Seal,{-6.819,.664,2.158},{.548,.231,.04});
    c.box(Oak,{-5.446,.676,2.151},{.761,.407,.021});
    for(int j=-1;j<2;j++)service(c,{-5.446+.212*j,.664,2.162},-1,true);
    for(int d:{-1,1})c.box(CherryWood,{-5.446,.676+.196*d,2.179},{.779,.017,.042});
    m.mount(c,k==1?Frame{}:Frame{{-13.25,0,0},{-1,0,0},{0,-1,0}});
}
}

void cabin(Model& m,Seating* seats,const Saloon& p,bool separate){
    const double end=p.end()?17.895:13.22;
    if(p.end()){
        screen(m,-16.173,1,false);
        ceiling(m,7.981,end,p);
        m.box(Linen,{-7.373,0,2.929},{1.426,3.141,.129});
        m.box(Console,{-7.28,0,2.851},{.911,.674,.026});
        m.box(Linen,{-7.28,0,2.832},{.862,.629,.017});
        // Keep the rear of the cockpit inside the curved top skin.
        for(int i=-20;i<20;i++){
            auto edge=[](int j){
                const double t=std::sin(j*pi/40.);
                return V{-6.636,t*1.623,2.977+.914*std::sqrt(1.-std::pow(std::abs(t),2.604))};
            };
            V a=edge(i),b=edge(i+1);
            m.quad(CabSlate,{-6.636,a.y,2.928},{-6.636,b.y,2.928},b,a);
        }
        for(int k:{-1,1}){
            m.box(CherryWood,{-7.917,k*1.457,1.944},{.084,.137,1.737});
            m.tube(Alloy,{-7.917,k*1.412,1.246},{-7.917,k*1.412,2.794},.023,9);
        }
    }else{
        ceiling(m,.042,end,p);
        if(p.cafe()){
            // Restrooms share a closed volume aft of the café.
            const bool turn=p.car==7;
            screen(m,turn?-3.731:-9.519,turn?-1:1,true);
            for(int k:{-1,1}){
                m.box(CherryWood,{turn?-1.897:-11.353,k*1.011,2.019},{3.576,1.037,1.786});
                m.box(Linen,{turn?-1.897:-11.353,k*.492,2.073},{3.576,.063,1.894});
            }
            counter(m,turn?-1:1);
            if(turn){
                m.box(CharcoalWeave,{-10.052,0,1.128},{1.143,2.771,.018});
                for(int k:{-1,1})m.tube(Alloy,{-9.407,k*1.522,1.714},{-10.554,k*1.522,1.714},.024,11);
            }else for(int k:{-1,1}){
                table(m,{-1.597,k*.956,1.797},k);
                if(k==1)table(m,{-3.897,.956,1.797},1);
            }
        }else{
            const bool reverse=p.car>=5;
            screen(m,reverse?-11.325:-1.925,reverse?1:-1,false);
        }
    }
    const Model seat=separate?Model{}:chair();
    auto place=[&](double d,double y,double angle,bool pair){
        const V at{-d,y,p.floor()+.454};
        if(seats)seats->push_back({at,angle});
        const double s=std::sin(angle),c=std::cos(angle);
        if(!separate)m.mount(seat,{at,{c,s,0},{-s,c,0}});
        if(!pair){
            m.box(Console,at-V{0,0,.169},{.369,.443,.042});
            m.box(Alloy,at-V{0,0,.311},{.171,.132,.224});
            m.box(Seal,at-V{0,0,.426},{.338,.347,.039});
        }
    };
    if(p.end()){
        for(int row=0;row<4;row++){
            const double d=gallery+frontPitch*row;
            for(int k:{1,-1}){
                V pivot{-d,k*.856,low};
                m.tube(Console,pivot,pivot+V{0,0,.075},.264,16);
                m.tube(Alloy,pivot+V{0,0,.076},pivot+V{0,0,.272},.113,14);
                m.tube(Seal,pivot+V{0,0,.252},pivot+V{0,0,.298},.254,14);
                for(int j:{1,-1})place(d,k*.856+j*.302,0.,true);
            }
        }
    }
    if(p.saloon()){
        for(auto [d,k]:{std::pair{1.597,1},std::pair{1.597,-1},std::pair{3.897,1}})
            for(int j:{1,-1})for(int n:{1,-1})place(d+j*.528,.956*k+.298*n,j==1?0:pi,false);
        return;
    }
    // Turn each pair as a unit by five degrees towards the scenery.
    for(int i=0;i<p.rows;i++)for(int k:{1,-1})for(int j:{1,-1}){
        if(p.car==7 && !i && j==-1)continue;
        const bool reverse=p.car==9;
        const double yaw=k*pi/36.;
        const double d=p.at(i)+(reverse?-1:1)*j*.301*std::sin(yaw);
        place(d,k*.862+j*.301*std::cos(yaw),reverse?-pi-yaw:yaw,false);
    }
}
}
