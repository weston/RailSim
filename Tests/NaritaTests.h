#pragma once
#include "Narita.h"

static void checkNarita(){
    const auto s=ridePreset(Series::E259);
    assert(!preset(s.series).narita() && s.narita() && s.cars==6);
    assert(s.speedKmh==130 && std::abs(s.trainLength()-124.5)<1.e-6);
    for(bool green:{false,true})checkMesh(narita::chair(green));
    constexpr int tickets[]={40,56,56,56,54,28};
    int count=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const auto p=narita::plan(i);
        Seating seats;
        Doors doors;
        Model arm,gear;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(gear);checkMesh(doors[0]);
        assert(seats.size()==size_t(tickets[i]));
        assert(car.lamps.size()==(p.cab()?4:0));
        assert(collectorOn(s,i)==(i==2 || i==4));
        if(collectorOn(s,i))checkMesh(arm);
        else assert(!arm.triangles());
        for(auto& seat:seats){
            assert(std::abs(seat.facing)<.001);
            auto v=seat.position;
            const double d=p.green()?s.length(i)+v.x:-v.x;
            assert(std::abs(v.z-narita::floor-.458)<1.e-6 && d>p.start() && d<p.stop());
            assert(std::abs(v.y)<s.halfWidth()-.3);
            if(p.accessible() && d>p.stop()-.6)assert(std::abs(v.y)>.9);
            ++count;
        }
        auto axes=axles(s,role);
        for(int j:{0,2})assert(std::abs(axes[j]-axes[j+1]-2.1)<1.e-6);
        assert(std::abs(axes[0]-axes[2]-14.15)<1.e-6);
        assert(bool(doors[1].triangles())!=p.green());
        for(int j=0;j<(p.green()?1:2);j++){
            const auto gate=entryCenter(s,role,j,i);
            auto slide=doorPosition(s,1.,j,role,i);
            assert(std::abs(std::abs(slide.x)-.958)<1.e-6 && slide.y<-.1 && (slide.x>0)==(j || i==5));
            for(double z:{1.461,2.486})for(double d:{-.291,0.,.291}){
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
    assert(count==290 && estimate(s).capacity==count);
}
