#include "Saphir.h"
#include "NumberPlate.h"

namespace rail::izu {
Model chair(bool premium,bool fine){
    // The Green Car uses a striped, flared high back. The first car
    // has a wide rotating shell with a quilted insert and wood arms.
    Model m,back;
    const double w=premium?.321:.269;
    const Surface cloth=premium?CocoaWeave:IvoryWeave;
    const Surface trim=premium?Body:SandWeave;
    const Surface shell=premium?CharcoalWeave:IvoryWeave;
    m.box(Body,{-.008,0,-.173},{.572,2*w,.138});
    upholster(m,cloth,{.076,0,-.065},{.282,w,.086},{.051,.038,.049},fine);
    upholster(m,cloth,{.293,0,-.218},{.051,w-.014,.082},{.032,.026,.052},false);
    upholster(back,cloth,{0,0,.383},{.067,w,.471},{.051,.065,.068},fine);
    upholster(back,shell,{-.092,0,.359},{.048,w+.035,.51},{.025,.073,.057},fine);
    upholster(back,premium?CharcoalWeave:SandWeave,{.097,0,.701},
        {.076,w*.732,.158},{.057,.084,.099},fine);
    if(premium){
        for(double t:{-.269,.269})
            back.beam(CharcoalWeave,{.065,t,.009},{.065,t,.635},.027,.038);
        back.box(Bronze,{-.148,0,.514},{.029,.482,.036});
    }else{
        back.box(Linen,{-.146,0,.293},{.039,.447,.282});
        back.box(Silver,{-.162,0,.461},{.069,.058,.045});
        back.box(CocoaWeave,{-.146,0,-.023},{.037,.453,.21});
    }
    for(int k:{-1,1}){
        // Curved side wings enclose a circular reading lamp.
        double arm=w+(premium?.067:.042);
        V base{.042,arm*k,.034};
        upholster(m,trim,base,{.281,premium?.063:.04,.201},{.054,.023,.07},false);
        V rest=base+V{0.,0.,.218};
        upholster(m,premium?CherryWood:SandWeave,rest,{.29,premium?.073:.052,.033},{.05,.03,.018},fine);
        if(k<0){
            const V keypad=rest+V{.154,0.,.035};
            m.box(premium?Silver:Bronze,keypad,{.147,.071,.009});
            for(int i=-1;i<=1;i++)
                m.tube(CabSlate,keypad+V{i*.041,0,.004},keypad+V{i*.041,0,.009},.015,7);
        }
        auto form=[&](int n,int j){
            double t=n/17.;
            double e=std::sin(t*pi*.73);
            double dz=.878*t;
            double y=arm-.027+.038*e;
            double reach=premium?.273+.047*e-.128*std::sin(t*pi):.111;
            if(!premium && t<.65)reach=.062+.055*std::pow(t/.65,4);
            reach+=(premium?.102:.136)*std::exp(-std::pow((t-.858)/.142,2));
            double bend=1.-std::sqrt(std::max(0.,1.-std::pow(std::max(0.,(t-.836)/.164),2)));
            switch(j){
                case 0:return V{-.122,k*(w-.033),dz};
                case 1:return V{-.083,k*(y+.035),dz};
                case 2:return V{reach-.019-.114*bend,k*(y+.011-.066*bend),dz};
                case 3:return V{reach-.114*bend,k*(y-.066*bend),dz};
                case 4:return V{reach-.035-.114*bend,k*(y-.033-.066*bend),dz};
                default:return V{.038,k*(w-.046),dz};
            }
        };
        int start=premium?0:5;
        for(int i=start;i<17;i++){
            for(int j=0;j<5;j++)
                back.quad(j==2 && premium?Bronze:shell,form(i,j),form(i,j+1),form(i+1,j+1),form(i+1,j));
            if(i==16)back.quad(shell,form(17,0),form(17,2),form(17,4),form(17,5));
        }
        V a=form(14,3)-V{.087,k*.073,0};
        V aim=V{.392,-.919*k,0};
        back.tube(Body,a-aim*.056,a+aim*.021,.063,13);
        back.tube(Zinc,a+aim*.021,a+aim*.028,.05,13);
        back.tube(Seal,a+aim*.028,a+aim*.034,.042,13);
        back.tube(Enamel,a+aim*.034,a+aim*.037,.023,10);
    }
    const double t=premium?.136:.184;
    m.mount(back,{{-.162,0.,0.},{std::cos(t),0.,std::sin(t)},{0.,1.,0.},{-std::sin(t),0.,std::cos(t)}});
    return m;
}

void partition(Model& m,double d,double floor,int from,int style){
    const bool observation=style==1;
    double center=floor+1.027;
    const auto end=style==2?CherryWood:Body;
    if(observation){
        m.box(end,{-d,0.,1.542},{.082,3.166,.578});
        m.box(end,{-d,0.,3.365},{.084,2.936,.637});
        m.quad(Glazing,{-d,-1.56,1.821},{-d,1.56,1.821},{-d,1.56,3.096},{-d,-1.56,3.096});
        for(double y:{-1.498,-.452,.452,1.498}){
            m.box(Body,{-d,y,2.443},{.083,.062,1.28});
            m.box(Bronze,{-d-.049,y,2.443},{.015,.016,1.28});
        }
    }else{
        m.box(end,{-d,0.,3.336},{.138,3.037,.711});
        for(int sign:{-1,1}){
            m.box(end,{-d,sign*1.012,center},{.114,1.093,2.077});
            m.box(Silver,{-d,sign*.466,center},{.128,.026,1.989});
        }
        m.box(CabSlate,{-d,0,center},{.099,.923,2.061});
        m.box(CabMist,{-d+from*.048,0,center+.101},{.03,.769,1.13});
        for(int i=-3;i<=3;i++)
            m.box(Stripe,{-d+from*.064,0,center+.057+.024*i},{.007,.769,.008});
        m.box(Bronze,{-d+from*.061,.354,center-.129},{.031,.018,.331});
    }
    V sign{-d+from*.068,0,3.296};
    m.box(Seal,sign,{.067,1.224,.307});
    numberPlate(m,sign+V{from*.038,0.,0.},{double(from),0.,0.},{0.,double(from),0.},
        style==1?"SHIMODA":"ODORIKO",.088,DeckLamp,Body,false);
}

namespace {
void rows(Model& m,Plan p,Seating* seats,bool separate){
    const bool premium=p.premium();
    Model chairSet=separate?Model{}:chair(premium,false);
    double sign=p.rear()?-1.:1.;
    const double h=p.floor(),a=p.start()-.073,b=p.stop()+.061;
    for(int row=0;row<p.rows;row++)for(int place=0;place<p.width(row);place++){
        double y=premium?(place==0?.947:-.045):(place==0?1.157:place==1?.418:-1.041);
        V v{-p.at(row),sign*y,h+.467};
        m.tube(Iron,v-V{0,0,.466},v-V{0,0,.249},.148,9);
        m.tube(Alloy,v-V{0,0,.299},v-V{0,0,.245},.224,11);
        if(seats)seats->push_back({v,0.});
        if(!separate)m.mount(chairSet,{v});
    }
    const double x=-.5*(a+b);
    m.box(premium?Carpet:CocoaWeave,{x,0,h+.009},{b-a,3.163,.028});
    m.box(premium?CherryWood:CamphorWood,{x,premium?-.993:-sign*.302,h+.025},{b-a,premium?.917:.606,.017});
    partition(m,a,h,-1,p.cab()?1:0);
    if(premium){
        // The far-end racks face the premium aisle.
        partition(m,19.387,h,1,2);
    }else partition(m,b+1.918,h,1,0);
    for(int k:{-1,1}){
        V p0{-b-.944,k*1.051,h+.185};
        m.box(premium?CherryWood:Body,p0,{1.771,.93,.369});
        m.box(Body,p0-V{.827,0,-.891},{.124,.949,1.829});
        for(int i=0;i<=2;i++){
            V shelf=p0+V{0,0,.218+i*.643};
            m.box(premium?Body:CamphorWood,shelf,{1.668,.982,.064});
            m.tube(Silver,shelf+V{.805,-k*.469,.071},shelf+V{-.805,-k*.469,.071},.019,8);
        }
        if(!premium){
            // Suspended glass shelf. A solid board would hide the
            // skylights from a passenger sitting by the aisle.
            m.box(Glazing,{x,1.224*k,3.038},{b-a,.662,.031});
            m.box(Alloy,{x,k*.881,3.042},{b-a,.064,.098});
            m.box(DeckLamp,{x,k*.897,2.989},{b-a,.044,.008});
            for(int j=0;j<=p.rows;j+=2){
                const double u=-p.start()-j*p.pitch();
                m.box(Silver,{u,k*1.223,3.055},{.029,.712,.039});
                m.beam(Alloy,{u,k*.881,3.04},{u,k*.822,3.68},.026,.031);
            }
        }
        m.box(Bronze,{x,k*1.518,1.751},{b-a,.061,.044});
        m.box(DeckLamp,{x,k*1.512,3.173},{b-a,.051,.027});
    }
    if(p.car==4){
        // Two wheelchair spaces on the corridor side, adjacent
        // to single seats 1A and 2A. Keep the aisle completely clear.
        for(int i=0;i<2;i++){
            V panel{-p.at(i),-1.468,1.652};
            m.box(Alloy,panel,{.962,.112,.447});
            m.box(IvoryWeave,panel+V{0,.072,.019},{.851,.048,.296});
            m.box(Silver,panel+V{0,.064,.27},{.956,.219,.046});
            m.tube(Bronze,panel+V{.395,.16,.322},panel+V{-.395,.16,.322},.022,9);
        }
    }
    if(p.car==4 || p.car==6){
        const bool wide=p.car==4;
        double x=wide?-1.795:-18.998;
        for(int k:{-1,1})m.box(Linen,{x,1.061*k,2.111},{wide?3.139:1.677,.883,1.939});
        if(wide){
            m.box(Linen,{-6.654,-1.112,2.111},{2.987,.899,1.939});
            m.box(Body,{-6.659,1.353,1.63},{2.544,.387,.981});
        }
    }
}
}

void interior(Model& m,Plan p,Seating* seats,bool separate){
    double a=p.cab()?seam:0.,b=p.cab()?20.935:20.;
    double x=-.5*(a+b),h=p.floor();
    m.box(Carpet,{x,0,deck-.048},{b-a,3.201,.096});
    m.box(p.premium()?CherryWood:CamphorWood,{x,0,3.731},{b-a,1.784,.066});
    if(p.premium()){
        m.box(Body,{-11.994,0,1.228},{14.787,3.088,.179});
        for(int j=0;j<3;j++)m.box(CocoaWeave,{-19.426-.118*j,0.,h-.065-.055*j},{.121,1.161,.124});
    }
    for(int k:{-1,1}){
        m.box(Body,{x,k*.642,3.702},{b-a,.224,.041});
        m.box(DeckLamp,{x,k*.759,3.695},{b-a,.023,.022});
        for(double d=a+.42;d<b;d+=.926){
            V v{-d,k*.642,3.676};
            m.tube(Bronze,v-V{0.,0.,.014},v+V{0.,0.,.022},.067,10);
            m.tube(DeckLamp,v-V{0.,0.,.016},v,.045,10);
        }
    }
    if(p.rows)rows(m,p,seats,separate);
    else if(p.rooms())rooms(m,p,seats);
    else cafeteria(m);
}
}
