#pragma once
#include "Skyliner.h"

static void checkSkyliner(){
    const auto s=ridePreset(Series::Skyliner);
    assert(!preset(s.series).skyliner() && s.skyliner() && s.cars==8);
    assert(s.speedKmh==160 && std::abs(s.trainLength()-153.)<1.e-6);
    checkMesh(ae::chair());
    const int tickets[]={40,56,56,52,42,56,56,40};
    const double gates[]={5.97,1.016,1.016,2.07,4.327,1.016,1.016,1.016};
    int count=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        auto p=ae::plan(i);
        Doors doors;
        Seating seats;
        Model arm,gear;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(gear);checkMesh(doors[0]);
        assert(!doors[1].triangles() && seats.size()==size_t(tickets[i]));
        assert(car.lamps.size()==(p.cab()?4:0));
        if(i%2)checkMesh(arm);
        else assert(!arm.triangles());
        auto ax=axles(s,role);
        assert(std::abs(ax[0]-ax[1]-2.1)<1.e-6 && std::abs(ax[0]-ax[2]-12.5)<1.e-6);
        for(auto& seat:seats){
            auto v=seat.position;
            const double d=p.rear()?s.length(i)+v.x:-v.x;
            assert(d>p.start() && d<p.stop() && !seat.facing && std::abs(v.y)<1.035);
            if(i==4 && d<p.first+.51)assert(v.y>0.);
            ++count;
        }
        const auto gate=entryCenter(s,role,0,i);
        assert(std::abs(gate+gates[i])<1.e-6);
        auto slide=doorPosition(s,1.,0,role,i);
        assert(std::abs(slide.x+1.032)<1.e-6 && slide.y<-.102);
        for(double d:{-.377,0.,.114,.354}){
            const V a{gate+d-.002,1.137,1.419},b{gate+d+.002,1.511,1.419};
            assert(obstruction(s,car,a,b)==Count);
            assert(obstruction(s,doors[0],a,b)!=Count);
        }
        if(!i){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,car,eye,{eye.x+85.,0.,0.})==Count);
            assert(obstruction(s,car,eye,speedDial(s)-V{.021,0,0})==Count);
        }
    }
    assert(count==398 && estimate(s).capacity==count);
}
