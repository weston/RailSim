#include "Corridor.h"
#include <algorithm>

namespace rail {
Survey Corridor::section(int i)const{
    if(terrain.empty())return {};
    return terrain[std::clamp(i,0,int(terrain.size())-1)];
}

bool Corridor::urban(int segment)const{
    if(provingGround&&segment<3)return false;
    const auto s=section(segment);
    if(s.structure)return false;
    if(s.leftBank!=Land::Survey)return s.leftBank==Land::Street;
    const double metres=segment*160.;
    if(wetland){
        const double here=chainage(metres+80.);
        return std::abs(here)<1050.||std::abs(here-distance)<420.;
    }
    const int density=metres<distance*.5?departure:arrival;
    if(std::min(std::abs(metres),std::abs(distance-metres))<160*(3+density*2))return true;
    if(s.tea)return false;
    // Small settlements extend over several consecutive segments.
    return s.height<80 && std::sin(std::floor(metres/800)*47.913+seed*7.03)>.59;
}

// The control points describe the outbound railway, even on the return.
// Integrate the unit tangent once per ride, keeping arc length independent
// of grade. Centre the railway on the fixed geographic origin of the sky.
void Corridor::align(){
    const int n=2*int(std::ceil(distance/4.));
    stride=distance/n;
    size_t next=1;
    samples.reserve(n+1);
    for(int i=0;i<n;++i){
        const double s=(i+.5)*stride;
        while(next+1<course.size() && course[next].metres<s)++next;
        const auto a=course[next-1],b=course[next];
        const double t=std::clamp((s-a.metres)/(b.metres-a.metres),0.,1.);
        const double ease=t*t*(3.-2.*t);
        const double angle=std::lerp(a.angle,b.angle,ease);
        const double slope=std::lerp(a.grade,b.grade,ease);
        const V axis{std::cos(angle),std::sin(angle),slope};
        samples.push_back(samples.back()+axis.unit()*stride);
    }
    const V middle=samples[n/2];
    if(returning)std::reverse(samples.begin(),samples.end());
    const double sign=returning?-1.:1.;
    for(auto& p:samples){
        p=p-middle;
        p={distance*.5+sign*p.x,sign*p.y,p.z};
    }
}

void Corridor::prepare(){
    samples.clear();
    samples.push_back({});
    if(course.size()>1){align();levelWater();return;}
    stride=5;
    // Integrate unit tangents, rather than advancing along a world axis.
    // Filter noisy height data and ease to flat, straight station throats.
    double slope=0, angle=0;
    const double phase=seed*1.317;
    for(double s=0;s<distance;s+=5){
        const auto v=section(int(s/160));
        const double margin=std::min(s,distance-s);
        double target=std::clamp((v.height*.2-samples.back().z)*.002,-.011,.011);
        if(wetland)target=0;
        // Ease into a straight deck from either bank. The distance argument
        // measures track length, including the climb toward the shipping lane.
        if(v.structure==inlandSea){
            double delta=bridgeElevation(chainage(s+5))-bridgeElevation(chainage(s));
            angle=0;
            slope=delta/std::sqrt(25.-delta*delta);
            samples.push_back(samples.back()+V{std::sqrt(25.-delta*delta),0,delta});
            continue;
        }
        if(margin<480)target=0;
        if(provingGround&&s<2400)target=0;
        if(across(s+640))target=0;
        slope+=std::clamp(target-slope,-.00042,.00042);
        if(margin<160)slope=0;
        if(bends.size()>1){
            const double p=std::clamp(chainage(s+2.5)/40.,0.,double(bends.size()-1));
            const size_t i=std::min(size_t(p),bends.size()-2);
            angle=std::lerp(bends[i],bends[i+1],p-i);
        }else{
            // The workshop and timetable simulator also support paths
            // without a mapped alignment, including player drawings.
            double bend=.109*std::sin(s/641+phase)+.057*std::sin(s/206+phase)+.09*std::sin(v.heading);
            if(wetland){
                const double x=chainage(s);
                bend=x<2400?0.:.27*std::sin(x*.00183)+.121*std::sin(x*.00485);
            }
            const double curve=margin<600||across(s+640)||(provingGround&&s<2400)?0:bend;
            angle+=std::clamp(curve-angle,-.0028,.0028);
            if(margin<160)angle=0;
        }
        V axis=V{std::cos(angle),std::sin(angle),slope}.unit();
        samples.push_back(samples.back()+axis*5.);
    }
}
V Corridor::point(double s)const{
    if(samples.size()<2)return {s-base,0,0};
    const double u=s/stride;
    const auto i=size_t(std::clamp(std::floor(u),0.,double(samples.size()-2)));
    const double t=u-i;
    const V delta=samples[i+1]-samples[i];
    auto p=samples[i]+delta*t;
    // Continuous derivatives also matter at the camera's sub-metre scale.
    // The station tangents extend linearly out to the last carriage.
    if((!course.empty() || !bends.empty()) && i>0 && i+2<samples.size()){
        // The bogies of unequal coaches do not all cross sample
        // boundaries together. A unit tangent on the coarser 5 m
        // bearings keeps their yaw continuous and preserves speed.
        auto tangent=[&](size_t k){
            V chord=samples[k+1]-samples[k-1];
            return course.empty()?chord.unit()*stride:chord*.5;
        };
        const V a=tangent(i)-delta,b=tangent(i+1)-delta;
        p=p+(a*(1.-t)-b*t)*(t*(1.-t));
    }
    p.x-=base;
    return p;
}
}
