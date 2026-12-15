#include "Geometry.h"

namespace rail {
namespace {
// Interior dimensions are in the same 3.30 m working section as the
// other coaches. sizeBody scales these fittings and the seat positions.
void strap(Model& m,double x,double y,bool priority){
    const auto colour=priority?Yellow:Fabric;
    m.box(colour,{x,y,2.996},{.031,.014,.226});
    for(double z:{3.094,2.917})m.box(Seal,{x,y,z},{.036,.021,.019});
    // Rounded triangular handgrip. One loop extrusion with bevelled
    // edges avoids separate cylinders and internal caps at each corner.
    constexpr double outline[][2]={{-.074,-.059},{.074,-.059},{.083,-.052},
        {.083,-.04},{.016,.079},{0,.087},{-.016,.079},{-.083,-.04},{-.083,-.052}};
    auto at=[&](int i,double scale,double depth){
        auto& p=outline[i%9];
        return V{x+p[0]*scale,y+depth,2.812+p[1]*scale};
    };
    for(int i=0;i<9;i++){
        for(double d:{-.011,.011})
            m.quad(colour,at(i,1,d),at(i+1,1,d),at(i+1,.761,d),at(i,.761,d));
        for(double r:{.761,1.})
            m.quad(colour,at(i,r,.011),at(i+1,r,.011),at(i+1,r,-.011),at(i,r,-.011));
    }
}
void partition(Model& m,double x,int k){
    // The opaque perimeter encloses a translucent patterned panel.
    constexpr double profile[][2]={{.938,1.426},{1.555,1.426},{1.555,2.44},
        {1.46,2.462},{1.022,2.273},{.969,2.197},{.912,1.622}};
    V centre{x,k*1.259,1.911};
    auto point=[&](int i,double scale,double dx){
        auto& p=profile[i%7];
        return centre+V{dx,k*(p[0]-1.259)*scale,(p[1]-1.911)*scale};
    };
    for(int i=0;i<7;i++){
        for(double d:{-.023,.023}){
            m.quad(Shell,point(i,1,d),point(i+1,1,d),point(i+1,.79,d),point(i,.79,d));
            m.quad(Alloy,point(i,.79,d),point(i+1,.79,d),point(i+1,.79,0),point(i,.79,0));
        }
        m.quad(Shell,point(i,1,-.023),point(i+1,1,-.023),point(i+1,1,.023),point(i,1,.023));
        m.triangle(Glazing,point(i,.79,0),point(i+1,.79,0),centre);
    }
}
void post(Model& m,double x,int k,bool priority){
    auto at=[&](double y,double z){return V{x,y*k,z};};
    auto trim=priority?Yellow:Silver;
    m.tube(Silver,at(.953,1.655),at(.953,2.056),.016,7);
    m.tube(trim,at(.953,2.056),at(.798,2.74),.016,7);
    m.tube(Silver,at(.798,2.74),at(.807,3.107),.016,7);
    m.tube(Alloy,at(.798,3.074),at(.798,3.119),.029,8);
}
void cushion(Model& m,double x,int k,double span,bool priority){
    // Back and base follow the same curved section as the end cap.
    // Grey bolsters dip at the centre of each passenger's cushion.
    constexpr double profile[][2]={{1.502,1.672},{1.501,1.755},{1.233,1.76},
        {1.024,1.785},{.946,1.761},{.925,1.717},{.94,1.674},
        {1.464,1.711},{1.401,1.789},{1.386,1.861},{1.481,2.123},
        {1.512,2.146},{1.561,2.127},{1.583,1.717}};
    auto p=[&](int i,double a){
        double dip=i>=2 && i<=4?.015*(1.-std::abs(a)):0.;
        return V{x+span*a*.5,k*profile[i][0],profile[i][1]-dip};
    };
    for(int start:{0,7}){
        auto cloth=start==0?CabSlate:priority?Carmine:Fabric;
        V mid{x,k*(start?1.486:1.223),start?1.851:1.718};
        for(int j=0;j<7;j++){
            int a=start+j,b=start+(j+1)%7;
            m.quad(cloth,p(a,-1),p(a,0),p(b,0),p(b,-1));
            m.quad(cloth,p(a,0),p(a,1),p(b,1),p(b,0));
            for(double d:{-1.,1.})m.triangle(cloth,p(a,d),p(b,d),mid+V{span*.5*d,0,0});
        }
    }
}
void screens(Model& m,double x,int k,int count){
    const double width=.526;
    const double y=1.238*k;
    m.box(Plaster,{x,y,3.24},{width*count+.036,.086,.31});
    // A geometric transit diagram above the door and sets of colour
    // panels along the racks. The actual route is on the exterior LEDs.
    for(int j=0;j<count;j++){
        double px=x+(j-.5*(count-1))*width;
        m.box(Seal,{px,y-.047*k,3.236},{.505,.012,.278});
        m.box(CabMist,{px,y-.057*k,3.236},{.482,.01,.255});
        if(!j){
            m.box(CabGreen,{px,y-.065*k,3.266},{.444,.007,.031});
            for(int i=-2;i<=2;i++)m.box(i==0?Carmine:Shell,{px+.084*i,y-.071*k,3.266},{.042,.009,.045});
            m.box(CabSlate,{px,y-.066*k,3.175},{.362,.009,.029});
        }else{
            m.box(j==1?CabBlue:CabGreen,{px,y-.065*k,3.298},{.481,.009,.129});
            m.box(Plaster,{px+.086,y-.071*k,3.297},{.196,.009,.026});
            m.box(Iron,{px,y-.065*k,3.177},{.237,.009,.028});
        }
    }
}
}
void cityThreshold(Model& m,const Spec&,double center,int k,double width){
    m.box(Yellow,{-center,k*1.388,1.276},{width+.027,.406,.01});
    if(k==1){
        m.tube(Silver,{-center,-.819,3.108},{-center,.819,3.108},.022,9);
        for(double y:{-.686,0.,.686})strap(m,-center,y,false);
        for(double y:{-.783,.783})
            m.tube(Silver,{-center,y,3.106},{-center,y,3.389},.018,8);
    }
    for(int n=0;n<4;n++)
        m.box(Oak,{-center,k*(1.262+.077*n),1.282},{width,.011,.003});
    screens(m,-center,k,2);
    for(int j:{-1,1}){
        double x=-center+j*(width*.5+.038);
        m.box(Plaster,{x,k*1.476,2.262},{.059,.059,1.948});
        m.tube(Silver,{x,k*1.389,1.819},{x,k*1.389,2.764},.017,8);
        for(double z:{1.819,2.764})m.tube(Silver,{x,k*1.376,z},{x,k*1.48,z},.017,8);
    }
}
void cityBay(Model& m,const Spec& s,Car role,int car,int gap,int k,double nearEnd,double farEnd,Seating* seats){
    const bool end=gap==0 || gap==4;
    const bool shortCar=role==Car::Coach && offsetTrailer(s,car);
    const bool free=end && gap==4 && k==1;
    const bool shortBench=shortCar && gap==3;
    const int count=end?(shortCar && gap==4?4:3):shortBench?5:(role!=Car::Coach && gap==1?4:7);
    const double x=-(nearEnd+farEnd)*.5;
    const double span=farEnd-nearEnd;
    const double w=std::min(count*.473,span-.27);
    const double pitch=w/count;
    if(end)m.box(Carmine,{x,k*1.157,1.274},{span-.059,.867,.007});
    // Concealed tracks and a slatted stainless luggage rack.
    m.box(Plaster,{x,k*1.493,3.236},{span,.182,.224});
    for(int j=0;j<6;j++)
        m.box(Silver,{x,k*(1.151+j*.069),3.038},{span-.04,.026,.017});
    m.box(Silver,{x,k*1.105,3.041},{span-.035,.039,.042});
    if(!end && !shortBench)screens(m,x,k,3);
    if(free){
        m.box(Shell,{x,k*1.506,1.721},{span-.034,.079,.851});
        for(double z:{1.942,2.077})m.tube(Silver,{x-.42*span,k*1.397,z},{x+.42*span,k*1.397,z},.023,8);
        for(int j:{-1,1})
            m.tube(Yellow,{x+.425*span*j,k*1.397,1.853},{x+.425*span*j,k*1.397,2.129},.023,8);
        return;
    }
    m.box(Console,{x,k*1.336,1.529},{w+.01,.411,.285});
    m.box(Iron,{x,k*1.221,1.641},{w,.569,.053});
    m.tube(Silver,{x-.5*w,k*.807,3.107},{x+.5*w,k*.807,3.107},.021,8);
    for(int i=0;i<count;i++){
        const double p=x-.5*w+pitch*(i+.5);
        if(seats)seats->push_back({{p,k*1.244,1.758},-k*pi*.5});
        cushion(m,p,k,pitch-.005,end);
        strap(m,p,k*.807,end);
    }
    for(int j:{-1,1}){
        const double edge=x+j*(w*.5+.028);
        partition(m,edge,k);
        post(m,edge,k,end);
        if(count>=5)post(m,x+j*pitch*(count*.5-2),k,false);
    }
}
}
