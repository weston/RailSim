#pragma once
#include "Azusa.h"

static void checkAzusa(){
    const auto s=ridePreset(Series::E353);
    assert(!preset(s.series).azusa() && s.azusa() && s.cars==9);
    assert(s.speedKmh==130 && std::abs(s.trainLength()-186.36)<1.e-6);
    for(bool green:{false,true})checkMesh(azusa::chair(green));
    constexpr int tickets[]={48,66,64,66,64,30,64,64,58};
    int count=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const azusa::Plan p{i};
        Seating seats;
        Doors doors;
        Model arm,gear;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(gear);checkMesh(doors[0]);
        assert(seats.size()==size_t(tickets[i]));
        assert(car.lamps.size()==(i==0?20:i==8?10:0));
        assert(collectorOn(s,i)==(i==1 || i==3 || i==6));
        if(collectorOn(s,i))checkMesh(arm);
        else assert(!arm.triangles());
        for(auto& seat:seats){
            assert(std::abs(seat.facing)<.001);
            auto v=seat.position;
            const double d=p.rear()?s.length(i)+v.x:-v.x;
            assert(std::abs(v.z-azusa::floor-.447)<1.e-6 && d>p.start() && d<p.stop());
            assert(std::abs(v.y)<s.halfWidth()-.28);
            if((p.green() || i==6) && d<p.start()+2*p.pitch())assert(v.y>0 || v.y<-.9);
            if(p.luggage() && (p.rear()?d<p.start()+p.pitch():d>p.stop()-p.pitch()))assert(v.y<0);
            ++count;
        }
        auto axes=axles(s,role);
        for(int j:{0,2})assert(std::abs(axes[j]-axes[j+1]-2.1)<1.e-6);
        assert(std::abs(axes[0]-axes[2]-14.)<1.e-6);
        assert(doorGroups(s,role,i)==(i?1:2));
        assert(bool(doors[1].triangles())==(i==0));
        for(int j=0;j<(i?1:2);j++){
            const auto gate=entryCenter(s,role,j,i);
            auto slide=doorPosition(s,1.,j,role,i);
            assert(std::abs(std::abs(slide.x)-.943)<1.e-6 && slide.y<-.1 && (slide.x>0)==(j || i));
            for(double z:{1.461,2.486})for(double d:{-.313,0.,.313}){
                const V a{gate+d-.002,1.147,z},b{gate+d+.002,1.55,z};
                assert(obstruction(s,car,a,b)==Count);
                assert((obstruction(s,doors[j],a,b)==Count)==(d==0. && z>2.));
            }
        }
        if(i==0){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,car,eye,{eye.x+85.,0.,0.})==Count);
            assert(obstruction(s,car,eye,speedDial(s)-V{.021,0,0})==Count);
        }
    }
    assert(count==524 && estimate(s).capacity==count);
}
