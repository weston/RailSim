#include "Corridor.h"
#include "Geometry.h"

namespace rail {
namespace {
// On the return the train runs on the line beside the platform. Build
// in increasing chainage so the supports and every seat keep their side.
Frame edge(const Corridor& line,double s){
    auto f=track(s,&line);
    if(line.returning){
        f.forward=f.forward*(-1);
        f.left=f.left*(-1);
    }else{
        f.origin=f.point({0,line.trackSpacing(s),0});
    }
    return f;
}
}

// An eight-metre bay between consecutive bank sections. Share both ends
// with the next bay, including over a streaming boundary on a bend.
void buildThroughStationBay(Model& m,const Corridor& line,double s){
    const auto stop=*line.through;
    const double step=line.returning?-8.:8.;
    const double x=s+(line.returning?8.:0.);
    const auto a=edge(line,x),b=edge(line,x+step),mid=edge(line,x+.5*step);
    const int bay=int(line.chainage(x)-stop.begin)/8;
    const int count=(stop.end-stop.begin)/8;
    const bool fair=stop.canopy==Canopy::Temporary;
    const bool gorge=stop.canopy==Canopy::Gorge;
    const bool relay=stop.canopy==Canopy::Relay;
    const Surface trim=relay?Carmine:gorge?Girder:Blue;
    const double rim=1.91,back=fair?6.35:10.;
    auto p=[&](double y,double z){return a.point({0,y,z});};
    auto q=[&](double y,double z){return b.point({0,y,z});};
    auto strip=[&](Surface mat,double y,double z,double v,double h){
        m.quad(mat,p(y,z),q(y,z),q(v,h),p(v,h));
    };
    auto rail=[&](Surface mat,double y,double z,double w,double h){
        m.beam(mat,p(y,z),q(y,z),w,h);
    };

    // Match the height of the terminal platforms. The temporary deck at
    // Balloon Saga stands on open scaffolding above the grass.
    const double low=fair?.89:-1.04;
    strip(fair?Zinc:Concrete,rim,low,rim,platform);
    strip(Tile,rim,platform,2.43,platform);
    strip(Yellow,2.43,platform,2.84,platform);
    if(relay){
        strip(Paving,2.84,platform,back-.93,platform);
        strip(Yellow,back-.93,platform,back-.52,platform);
        strip(Tile,back-.52,platform,back,platform);
        buildRelayBay(m,a,b,edge(line,x+2.*step),bay,count);
    }else strip(fair?Timber:Paving,2.84,platform,back,platform);
    strip(Concrete,back,platform,back,low);
    rail(Iron,rim-.018,1.16,.059,.053);
    if(!bay)m.quad(Concrete,p(rim,low),p(rim,platform),p(back,platform),p(back,low));
    if(bay+1==count)m.quad(Concrete,q(rim,low),q(back,low),q(back,platform),q(rim,platform));

    if(gorge){
        strip(Concrete,back,-1.04,rim,-1.04);
        if(bay%2==0){
            m.beam(Concrete,p(8.5,-12.),p(8.5,-.9),2.,1.43);
            m.beam(Concrete,p(4.51,-1.4),p(9.92,-1.4),2.3,.95);
        }
    }
    const double fence=back-.17;
    if(!relay){
        for(double z:{1.79,2.42})rail(Zinc,fence,z,.11,.087);
        m.beam(Zinc,p(fence,platform),p(fence,2.48),.11,.11);
    }
    if(!bay||bay+1==count){
        const auto& f=bay?b:a;
        for(double z:{1.79,2.42})
            m.beam(Zinc,f.point({0,2.33,z}),f.point({0,fence,z}),.11,.087);
        for(double y:{2.33,fence})m.beam(Zinc,f.point({0,y,platform}),f.point({0,y,2.48}),.117,.117);
    }
    if(fair){
        strip(Iron,back,.89,rim,.89);
        for(double y:{2.29,5.94}){
            m.beam(Zinc,p(y,-1.),p(y,.96),.17,.17);
            m.beam(Iron,p(y,bay%2?.95:-.86),q(y,bay%2?-.86:.95),.117,.113);
            if(bay+1==count)m.beam(Zinc,q(y,-1.),q(y,.96),.17,.17);
        }
        return;
    }

    // Keep the cantilevers and feeder wires on the track side of the
    // shelter. The paired roof sections fold up against the gorge.
    if((!bay||bay+1==count)&&count>6)return;
    const double crown=relay?6.12:gorge?5.52:6.76;
    const double lip=relay?6.12:gorge?6.37:5.94;
    for(double y:{5.47,10.32}){
        if(y<7.9){
            strip(Zinc,y,lip,7.9,crown);
            strip(Concrete,7.9,crown-.16,y,lip-.16);
        }else{
            strip(Zinc,7.9,crown,y,lip);
            strip(Concrete,y,lip-.16,7.9,crown-.16);
        }
        if(bay==(count>6?1:0)||bay==count-(count>6?2:1)){
            const auto& end=bay*2<count?a:b;
            m.beam(trim,end.point({0,y,lip-.08}),end.point({0,7.9,crown-.08}),.16,.21);
        }
        rail(trim,y,lip-.16,.21,.43);
        rail(StripLamp,y+(y<7?.26:-.26),lip-.29,.175,.077);
        const auto tip=mid.point({0,y,lip-.17});
        m.beam(Iron,mid.point({0,7.9,crown-.13}),tip,.23,.22);
        m.beam(Zinc,mid.point({0,7.9,4.38}),tip,.14,.14);
    }
    m.beam(Concrete,mid.point({0,7.9,platform}),mid.point({0,7.9,crown}),.38,.38);
    if(!relay&&bay%3==1){
        rail(trim,9.86,3.24,.16,3.91);
        rail(Plaster,9.75,3.52,.13,3.03);
        rail(trim,9.66,3.39,.074,.43);
    }else if(!relay||(bay>=count/3 && bay<2*count/3)){
        // On the island platform keep the transfer paths open at the
        // ends. Group the shared seats beside the middle carriages.
        auto slat=[&](double y,double z,double w,double h){
            m.beam(Oak,mid.point({-1.85,y,z}),mid.point({1.85,y,z}),w,h);
        };
        slat(7.16,1.76,.59,.12);
        slat(7.45,2.04,.1,.46);
        for(double d:{-1.42,1.42})
            m.beam(Iron,mid.point({d,7.18,platform}),mid.point({d,7.18,1.74}),.18,.54);
    }
}
}
