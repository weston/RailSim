#pragma once
#include "Spacia.h"

static void checkSpacia(){
    const auto s=ridePreset(Series::Spacia);
    assert(!preset(s.series).spacia() && s.spacia() && s.cars==6);
    assert(s.speedKmh==120 && std::abs(s.trainLength()-122.66)<1.e-6);
    for(bool fine:{false,true})for(bool premium:{false,true})checkMesh(spx::chair(premium,fine));
    const int tickets[]={20,35,56,56,22,23};
    const double gates[]={18.544,3.528,16.991,16.991,12.147,2.284};
    int count=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        auto p=spx::plan(i);
        Doors doors;
        Seating seats;
        Model arm,gear;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(gear);checkMesh(doors[0]);
        assert(!doors[1].triangles() && seats.size()==size_t(tickets[i]));
        assert(car.lamps.size()==(p.cab()?2:0));
        if(i==2 || i==4)checkMesh(arm);
        else assert(!arm.triangles());
        auto ax=axles(s,role);
        assert(std::abs(ax[0]-ax[1]-2.1)<1.e-6 && std::abs(ax[0]-ax[2]-(p.cab()?14.6:13.6))<1.e-6);
        for(auto& seat:seats){
            auto v=seat.position;
            const double d=p.suite()?s.length(i)+v.x:-v.x;
            assert(std::abs(v.y)<1.248 && d>0 && d<s.length(i));
            if(p.rowsOnly())assert(d>p.start() && d<p.stop() && !seat.facing);
            ++count;
        }
        const auto gate=entryCenter(s,role,0,i);
        assert(std::abs(gate+gates[i])<1.e-6);
        auto slide=doorPosition(s,1.,0,role,i);
        assert(std::abs(slide.x-(i==1 || i==5?1.027:-1.027))<1.e-6 && slide.y<-.102);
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
    assert(count==212 && estimate(s).capacity==count);
}
