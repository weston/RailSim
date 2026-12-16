#include "Swallow.h"
#include "CoachWindow.h"
#include "NumberPlate.h"

namespace rail::vintage {
Model numbers(int car){
    Model m;
    static constexpr const char* mark[]={"","36 11","47 2246","47 2261","42 2234","47 2266","32 2357"};
    for(double k:{-1.,1.}){
        V n{0,k,0},r{-k,0,0};
        auto at=[&](double x,double z,double out){return V{-x,k*(1.4+out),z};};
        numberPlate(m,at(9.75,1.389,.009),n,r,mark[car],.097,Linen,Body,false);
        for(double d:{1.344,18.168}){
            if(d<2 && car==1)continue;
            m.box(Linen,at(d,3.131,.012),{.189,.029,.179});
            numberPlate(m,at(d,3.126,.039),n,r,std::to_string(car),.116,Body,Linen,false);
        }
        m.box(Seal,at(10.372,1.774,.032),{1.145,.066,.228});
        m.box(Alloy,at(10.372,1.782,.068),{1.124,.027,.191});
        m.box(CabBlue,at(10.372,1.783,.086),{1.093,.023,.172});
        numberPlate(m,at(10.372,1.782,.101),n,r,"D51  1",.112,Linen,CabBlue,false);
        for(double x:{9.863,10.882}){
            V c=at(x,1.781,.094);
            m.tube(Bronze,c,c+n*.017,.019,9);
        }
    }
    return m;
}

Model shutter(int k,int leaf){
    Model m;
    const double d=hatch-.5*panel*leaf;
    auto p=[&](double dx,double z,double offset=0.){return V{-d+dx,(1.464+offset)*k,z};};
    V n{0,double(k),0},r{-double(k),0,0};
    auto face=[&](double x,double z,double w,double h){
        m.box(Body,p(x,z),{w,.074,h});
        m.box(CamphorWood,p(x,z,-.047),{w,.015,h});
    };
    // Two glazed panels ride on the outside of the coach. A shallow
    // pocket takes the lower edge and the guide rides above the opening.
    face(0,1.673,.865,.958);
    face(0,2.975,.865,.214);
    for(double j:{-1.,1.}){
        face(.361*j,2.509,.145,.719);
        m.box(Body,p(j*.401,2.137,.051),{.062,.044,1.848});
        m.box(Seal,p(j*.428,2.137,.041),{.015,.029,1.846});
    }
    heritage::inset(m,p(0,2.511,.015),r,n,.578,.718,.033,Body,Seal,Glazing,.029);
    for(int i=0;i<=3;i++){
        m.tube(Iron,p(-.301,2.204+.201*i,-.069),p(.301,2.204+.201*i,-.069),.014,7);
        m.box(CherryWood,p(0,1.323+.221*i,-.058),{.781,.014,.019});
    }
    for(double z:{1.274,2.077,2.939})m.box(Body,p(0,z,.051),{.771,.024,.069});
    const double x=-.334*leaf;
    m.tube(Alloy,p(x,1.712,.128),p(x,2.062,.128),.021,10);
    for(double z:{1.712,2.062}){
        m.tube(Iron,p(x,z,.039),p(x,z,.094),.048,11);
        m.tube(Alloy,p(x,z,.08),p(x,z,.129),.022,8);
    }
    m.box(Alloy,p(-leaf*.366,1.568,.081),{.133,.051,.098});
    m.tube(Bronze,p(-leaf*.371,1.567,.103),p(-leaf*.371,1.567,.133),.022,9);
    return m;
}

// Local origin on the platform below the handle. One leather bag,
// a hard case and a green trunk, all small enough to clear the jambs.
Model trunks(int index){
    Model m;
    const Surface leather[]={PersimmonWood,Carmine,RiverWeave};
    const double width[]={.51,.469,.502},height[]={.367,.473,.416};
    const double a=width[index]/2,b=.123+.012*index,h=height[index];
    V z{0,0,1},x{1,0,0};
    upholster(m,leather[index],{0,0,h*.5},{a,b,h*.5},{.037,.033,.037});
    for(double k:{-1.,1.}){
        const double d=k*a*.681,y=k*b;
        m.box(CamphorWood,{d,0,h*.5},{.032,2*b+.011,h+.009});
        m.box(Seal,{0,y*1.009,h*.5},{a*1.852,.007,.008});
        m.box(Timber,{d,-b-.008,h*.5},{.021,.01,h*.976});
        for(double i:{-1.,1.}){
            for(double j:{.035,h-.035}){
                upholster(m,Bronze,{k*(a-.036),i*(b-.031),j},{.039,.035,.036},{.021,.024,.022},false);
            }
            m.box(Bronze,{d,i*(b+.011),h*.581},{.051,.011,.07});
            m.box(Seal,{d,i*(b+.017),h*.594},{.034,.009,.029});
        }
        m.box(Bronze,{k*.083,0,h},{.056,.079,.018});
        V foot{k*.083,0,h+.008};
        m.tube(Alloy,foot,foot+z*.057,.011,10);
        m.tube(Bronze,foot+z*.051-x*.012,foot+z*.051+x*.012,.017,10);
    }
    m.tube(CherryWood,{-.082,0,h+.052},{.082,0,h+.052},.019,11);
    m.box(Linen,{-.032,-b-.011,h*.696},{.151,.008,.097});
    numberPlate(m,{-.032,-b-.017,h*.696},{0,-1,0},x,"0"+std::to_string(index+1),.06,Iron,Linen,false);
    return m;
}

void stores(Model& m,bool shop){
    for(double k:{-1.,1.}){
        for(int j=0;j<4;j++){
            double y=k*(.366+.267*j);
            m.box(Timber,{-4.664,y,1.205},{8.256,.254,.016});
        }
        // Parcel rack, brass edge strips, and soft-sided mail bags.
        for(double d:{1.72,6.812}){
            for(double x:{d-.979,d+.979})
                m.box(Iron,{-x,.618*k,2.14},{.071,.057,1.881});
            for(int j=0;j<3;j++){
                const double z=1.295+.585*j;
                m.box(CamphorWood,{-d,.938*k,z},{2.014,.655,.064});
                m.box(Bronze,{-d,.611*k,z+.035},{2.018,.021,.077});
                for(int i=0;i<3;i++){
                    if(i==2&&j==1)continue;
                    const V center{-d+(i-1)*.604,.944*k,z+.196};
                    const Surface color=i==j?CocoaWeave:(i+j)%2?SandWeave:PlumWeave;
                    upholster(m,color,center,{.274,.239,.161},{.061,.064,.059},false);
                    m.box(Linen,center,{.027,.491,.335});
                    m.box(Linen,center,{.56,.033,.332});
                    m.box(Plaster,center+V{.111,-.244*k,0},{.119,.019,.086});
                }
            }
        }
        m.box(CamphorWood,{-.423,.792*k,2.318},{.092,.849,2.216});
        m.tube(Bronze,{-.499,.389*k,1.191},{-.499,.389*k,3.25},.022,10);
        m.box(CherryWood,{-8.834,.81*k,2.18},{.106,.886,1.971});
    }
    for(double y:{.464,.769})m.tube(Iron,{-2.837,y,3.203},{-5.608,y,3.203},.028,12);
    // Fixed stops on the luggage deck. The shop places the cases on
    // a trolley outside, and only the near pair of doors can open.
    m.box(CherryWood,{-hatch,.239,1.261},{2.018,.937,.099});
    for(double y:{-.236,.716})m.box(Bronze,{-hatch,y,1.283},{2.018,.019,.062});
    if(!shop)for(int i=0;i<3;i++)m.mount(trunks(i),{{-hatch+.568*(i-1),.211,1.316}});
}
}
