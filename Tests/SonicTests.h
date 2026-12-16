#pragma once
#include "Sonic.h"

static void checkWhiteSonic(){
    const auto s=ridePreset(Series::WhiteSonic);
    assert(!preset(s.series).sonic() && s.sonic() && s.cars==6);
    assert(s.speedKmh==130 && std::abs(s.trainLength()-125.3)<1.e-6);
    for(bool green:{false,true})checkMesh(sonic::chair(green));
    constexpr int tickets[]={40,46,60,60,60,48};
    int count=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const sonic::Plan p{i};
        Seating seats;
        Doors doors;
        Model arm,gear;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(gear);checkMesh(doors[0]);
        assert(seats.size()==size_t(tickets[i]) && tickets[i]==p.seats());
        assert(car.lamps.size()==size_t(p.cab()?2:0));
        assert(collectorOn(s,i)==(i==1 || i==4));
        if(collectorOn(s,i))checkMesh(arm);
        else assert(!arm.triangles());
        for(auto& seat:seats){
            const auto v=seat.position;
            const double d=p.rear()?s.length(i)+v.x:-v.x;
            const bool green=i==0 && count<12;
            const auto saloon=green?sonic::premium:p.ordinary();
            assert(std::abs(seat.facing)<.001);
            assert(std::abs(v.z-1.594)<1.e-6 && d>saloon.front && d<saloon.back());
            assert(std::abs(v.y)<s.halfWidth()-.28);
            if(green)assert(std::abs(v.y-p.y(saloon,count%3)*s.halfWidth()/1.65)<1.e-6);
            if(i==1 && d<saloon.front+2.*saloon.pitch())assert(v.y>0 || v.y<-.9);
            ++count;
        }
        const auto axes=axles(s,role);
        for(int j:{0,2})assert(std::abs(axes[j]-axes[j+1]-2.25)<1.e-6);
        assert(std::abs(axes[0]-axes[2]-13.95)<1.e-6);
        assert(doorGroups(s,role,i)==1 && !doors[1].triangles());
        const auto gate=entryCenter(s,role,0,i);
        assert(std::abs(gate+(i?3.39:12.595))<1.e-6);
        auto slide=doorPosition(s,1.,0,role,i);
        assert(std::abs(slide.x+.957)<1.e-6 && std::abs(slide.y+.098)<1.e-6);
        for(double z:{1.461,2.203})for(double d:{-.328,0.,.328}){
            const V a{gate+d-.002,1.147,z},b{gate+d+.002,1.55,z};
            assert(obstruction(s,car,a,b)==Count);
            assert((obstruction(s,doors[0],a,b)==Count)==(d==0. && z>2.));
        }
        if(!i){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,car,eye,{eye.x+85.,0.,0.})==Count);
            assert(obstruction(s,car,eye,speedDial(s)-V{.021,0,0})==Count);
        }
    }
    assert(count==314 && estimate(s).capacity==count);
}
