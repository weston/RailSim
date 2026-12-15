#pragma once
#include "Kiha.h"

static void checkKiha(){
    const auto s=ridePreset(Series::KiHa40);
    assert(s.kihaPair() && s.cars==2 && s.speedKmh==95 && estimate(s).capacity==192);
    assert(std::abs(s.trainLength()-42.6)<1.e-8);
    assert(!valid(s) && !preset(s.series).kihaPair() && valid(preset(s.series)));
    auto old=preset(s.series);
    old.noseCm=220;
    Spec copy;
    assert(valid(old) && decode(encode(old),copy) && copy==old && !copy.kihaPair());
    for(int car:{0,1}){
        const Car role=roleOf(s,car);
        auto wheels=mechanism(s,role);
        assert(wheels.size()==4 && wheels[0].radius==.43);
        assert(std::abs(wheels[0].x-wheels[1].x-2.1)<1.e-8);
        assert(std::abs(wheels[0].x-wheels[2].x-14.4)<1.e-8);
        Doors doors;
        Seating seats;
        auto shell=buildCar(s,role,{.seats=&seats,.doors=&doors,.carIndex=car});
        checkMesh(shell);
        assert(shell.lamps.size()==2 && seats.size()==66);
        assert(std::count_if(seats.begin(),seats.end(),[](const SeatLocation& p){
            return std::abs(std::cos(p.facing))<.1;
        })==14);
        assert(shell.triangles()<202000 && doorGroups(s,role,car)==2);
        checkLampPositions(s,shell,role,true);
        // Follow both sides of the passage all the way between the
        // inner cab doors. A second pair of closed end doors blocks it.
        const double end=car?0.:-s.length();
        for(double y:{-.282,.282})for(double z:{1.398,2.171,2.743}){
            const double from=car?end-2.31:end-.22;
            assert(obstruction(s,shell,{from,y,z},{from+2.53,y,z})==Count);
        }
        for(int j:{0,1}){
            const auto d=entryCenter(s,role,j,car);
            assert(std::abs(d+(j?18.582:2.718)-car*.25)<1.e-6);
            auto shift=doorPosition(s,1.,j,role,car);
            checkMesh(doors[j]);
            assert(shift.y==0. && shift.x==(j?1.025:-1.025));
            for(double side:{-.41,0.,.41}){
                V a={d+side-.001,1.189,1.568},b={d+side+.001,1.627,1.568};
                assert(obstruction(s,shell,a,b)==Count);
                assert(obstruction(s,doors[j],a,b)!=Count);
                assert(obstruction(s,doors[j],a-shift,b-shift)==Count);
            }
        }
        if(!car){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,shell,eye,{80.,0.,0.})==Count);
            // No part of the desk may protrude through the front wall.
            for(auto& v:shell.meshes.at(CabGreen).vertices)assert(v.x<=kiha::face+.001);
            assert(obstruction(s,shell,eye,speedDial(s)-V{.044,0,0})==Count);
        }
    }
}
