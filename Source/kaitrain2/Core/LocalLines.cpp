#include "Corridor.h"
#include "Geometry.h"
#include <algorithm>

namespace rail {
double Corridor::localOffset(double s)const{
    if(loop){
        // Leave room for the full seven-car set between the two
        // 120 m turnouts. Both directions pass the same snow sheds.
        const double x=std::clamp((240.-std::abs(chainage(s)-loop))/120.,0.,1.);
        return 4.4*x*x*(3.-2.*x);
    }
    if(!localPair||course.empty())return 0.;
    // The four tracks at Yamazaki begin under a lattice portal.
    // On the open line their centres are at 0, 4, 8 and 12 metres.
    const double start=40.*std::ceil((course.front().metres+8.)/40.);
    const double x=(std::min(s,distance-s)-start)/120.;
    if(x<=0.)return 0.;
    if(x>=1.)return 4.;
    return 4.*x*x*(3.-2.*x);
}

Frame Corridor::localTrack(double s,bool other)const{
    auto f=track(s,this);
    const double gap=localOffset(s);
    auto offset=[&](double d){
        if(other)return 12.-d;
        return loop&&returning?-d:d;
    };
    f.origin=f.point({0,offset(gap),0});
    if(gap>0.&&gap<(loop?4.4:4.)){
        auto sample=[&](double t){
            const double y=localOffset(t);
            return track(t,this).point({0,offset(y),0});
        };
        f.forward=(sample(s+.5)-sample(s-.5)).unit();
        f.left=V{0,0,1}.cross(f.forward).unit();
        f.up=f.forward.cross(f.left);
    }
    return f;
}

void buildLocalLines(Model& m,const Corridor& line,int segment,bool instanceTies){
    const double start=segment*160.;
    if(line.loop&&std::abs(line.chainage(start+80.)-line.loop)>=320.)return;
    const auto bed=line.section(segment).bed;
    for(int i=0;i<160;i+=4){
        const double s=start+i;
        const double u=line.localOffset(s),v=line.localOffset(s+4);
        if(!u&&!v)continue;
        const auto a=track(s,&line),b=track(s+4,&line);
        for(bool other:{false,true}){
            if(other&&!line.localPair)continue;
            const double sign=other||(line.loop&&line.returning)?-1.:1., base=other?12.:0.;
            auto p=[&](double y,double z){return a.point({0,base+sign*y,z});};
            auto q=[&](double y,double z){return b.point({0,base+sign*y,z});};
            // Cover the sloping inner edge of the outer ballast. The
            // switch bearers continue outwards from the regular ties.
            const double edge=bed==Bed::Direct?1.56:1.48;
            const auto surface=bed==Bed::Direct?Gravel:Roadbed;
            if(sign<0)m.decal(surface,p(u+1.6,-.243),q(v+1.6,-.243),q(edge,-.243),p(edge,-.243),
                -1.6,i,edge-u,i+4);
            else m.decal(surface,p(edge,-.243),q(edge,-.243),q(v+1.6,-.243),p(u+1.6,-.243),
                edge-u,i,1.6,i+4);
            if(sign<0)m.quad(Gravel,p(u+1.99,-.87),q(v+1.99,-.87),q(v+1.6,-.243),p(u+1.6,-.243));
            else m.quad(Gravel,p(u+1.6,-.243),q(v+1.6,-.243),q(v+1.99,-.87),p(u+1.99,-.87));
            auto x=line.localTrack(s,other),y=line.localTrack(s+4,other);
            // Recess the stock rail crossing very slightly to keep the
            // two running faces from flickering where they coincide.
            if(u<2.6)x.origin.z-=.004;
            if(v<2.6)y.origin.z-=.004;
            for(double rail:{-.75,.75})railHead(m,x,y,rail);
        }
    }
    for(int i=0;i<line.seatsPerCell();i++){
        const double s=start+i*160./line.seatsPerCell();
        const double d=line.localOffset(s);
        if(d<.02)continue;
        if(d>=2.6){
            if(!instanceTies){
                supportTie(m,line.localTrack(s,false),bed);
                if(line.localPair)supportTie(m,line.localTrack(s,true),bed);
            }
            continue;
        }
        auto f=track(s,&line);
        for(int sign:{-1,1}){
            if(line.loop&&sign!=(line.returning?-1:1))continue;
            const double base=sign<0&&line.localPair?12.:0.;
            auto at=[&](double y,double z){return f.point({0,base+sign*y,z});};
            m.beam(Sleeper,at(1.25,-.249),at(1.27+d,-.249),.226,.098);
            if(d>.57)m.beam(Iron,at(d+.60,-.182),at(d+.90,-.182),.188,.018);
        }
    }
}
}
