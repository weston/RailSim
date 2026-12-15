#pragma once
#include "Laview.h"

static void checkLaview(){
    const auto s=ridePreset(Series::Laview);
    assert(!preset(s.series).laview() && s.laview() && s.cars==8);
    assert(s.speedKmh==105 && std::abs(s.trainLength()-160.6)<1.e-6);
    checkMesh(laview::chair());
    // Measure the two radii in finished, full-width coordinates.
    for(double y:{0.,.3,1.15})for(double z:{2.134,2.674,2.991}){
        auto v=laview::point(y,z,0.);
        v.y*=s.halfWidth()/1.65;
        assert(std::abs((v-V{-1.5,0,2.252}).norm()-1.5)<1.e-6);
    }
    const int tickets[]={26,60,60,60,48,60,60,48};
    int count=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        auto p=laview::plan(i);
        Doors doors;
        Seating seats;
        Model arm,gear;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(gear);checkMesh(doors[0]);
        assert(!doors[1].triangles() && seats.size()==size_t(tickets[i]));
        assert(car.lamps.size()==(p.cab()?2:0));
        if(i==1 || i==3 || i==5)checkMesh(arm);
        else assert(!arm.triangles());
        auto ax=axles(s,role);
        assert(std::abs(ax[0]-ax[1]-2.1)<1.e-6 && std::abs(ax[0]-ax[2]-13.8)<1.e-6);
        for(auto& seat:seats){
            auto v=seat.position;
            const double d=p.rear()?s.length(i)+v.x:-v.x;
            assert(d>p.start() && d<p.stop() && !seat.facing && std::abs(v.y)<1.061);
            if(!i && d>p.at(5)+.1)assert(v.y>.98);
            ++count;
        }
        const auto gate=entryCenter(s,role,0,i);
        assert(std::abs(gate+(i?1.947:17.232))<1.e-6);
        auto slide=doorPosition(s,1.,0,role,i);
        assert(std::abs(slide.x-(i?.975:-1.079))<1.e-6 && slide.y<-.111);
        for(double d:{-.411,0.,.114,.421}){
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
    assert(count==422 && estimate(s).capacity==count);
}
