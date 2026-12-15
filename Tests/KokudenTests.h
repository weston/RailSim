#pragma once
#include "Kokuden.h"

static void checkKokuden(Series series){
    const auto s=ridePreset(series);
    assert(s.jnrLocal() && s.cars==10 && s.speedKmh==100);
    assert(std::abs(s.trainLength()-200.)<1.e-7 && estimate(s).capacity==1424);
    assert(!preset(series).jnrLocal());
    const bool original=s.yate70();
    checkBlades(s);
    auto rotor=kokuden::rotor();
    checkMesh(rotor);
    // The rotor can turn through every angle without hitting the guard.
    for(auto& [id,part]:rotor.meshes)for(const auto& p:part.vertices)
        assert(std::hypot(p.x,p.y)<.219 && p.z>-.042 && p.z<.064);
    int tickets=0;
    for(int car=0;car<s.cars;car++){
        const auto role=roleOf(s,car);
        assert(s.localMotor(car)==(car%3!=0));
        const bool large=original && s.localMotor(car);
        const bool end=role!=Car::Coach;
        const auto gear=mechanism(s,role,car);
        assert(gear.size()==4);
        for(int i=0;i<4;i++){
            assert(gear[i].radius==(large?.455:.43));
            if(i%2)assert(std::abs(gear[i-1].x-gear[i].x-(large?2.3:2.1))<1.e-6);
            if(i==2)assert(std::abs(gear[0].x-gear[2].x-13.8)<1.e-6);
        }
        Seating seats;
        Doors doors;
        auto body=buildCar(s,role,{.seats=&seats,.doors=&doors,.carIndex=car,.separateInterior=true});
        checkMesh(body);
        checkLampPositions(s,body,role,true);
        assert(kokuden::uncooled(s,car)==(original && car>=3 && car<=5));
        assert(body.triangles()<142000);
        assert(seats.size()==size_t(end?48:54));
        for(auto p:seats){
            assert(std::abs(p.position.y)>.93 && std::abs(p.position.y)<.98);
            assert(p.position.x<0 && -p.position.x<s.length(car));
            assert(std::abs(p.facing+std::copysign(pi*.5,p.position.y))<1.e-6 ||
                   std::abs(p.facing-2*pi+std::copysign(pi*.5,p.position.y))<1.e-6);
            tickets++;
        }
        if(end){
            // The seat back clears the bulkhead. The driver sits ahead
            // of it in both directions with or without a chosen route.
            for(bool trip:{false,true})assert(driverEye(s,car!=0,trip).x>-s.nose());
            for(auto p:body.meshes.at(Fabric).vertices)
                assert((car?s.length(car)+p.x:-p.x)<s.nose()+.023);
        }
        // Both sets of sliding leaves have a separate recessed track.
        // They clear every one of the four openings when fully retracted.
        assert(localEntries(s,car)==4 && doorGroups(s,role,car)==2);
        for(int j=0;j<2;j++){
            auto open=doorPosition(s,1,j,role,car);
            assert(open.y==0 && std::abs(open.x-(j?.669:-.669))<1.e-6);
            checkMesh(doors[j]);
            for(auto& [id,part]:doors[j].meshes)for(auto p:part.vertices){
                assert(p.y>1.278 && p.y<1.376);
                for(int gate=0;gate<4;gate++){
                    auto d=localEntry(s,role,gate,car);
                    if(role==Car::Tail)d=s.length(car)-d;
                    assert(std::abs(p.x+open.x+d)>.65);
                }
            }
        }
        if(s.t101()){
            assert(body.meshes.contains(GoldWeave) && body.meshes.contains(CocoaWeave));
            assert(collectorOn(s,car)==(car%3==1));
            Model arm,roof;
            roofEquipment(roof,s,role,s.roof(),collectorOn(s,car),&arm,car);
            if(collectorOn(s,car)){
                for(auto& [id,part]:arm.meshes)
                    for(auto p:part.vertices)assert(p.x<0 && p.x>-5);
            }
        }
        if(original && car==kokuden::fanCar){
            auto ride=buildCar(s,role,{.doors=&doors,.carIndex=car});
            assert(ride.triangles()==body.triangles()+kokuden::count*rotor.triangles());
        }
    }
    assert(tickets==528);
}

static void checkKokuden(){
    checkKokuden(Series::JNR103);
    checkKokuden(Series::JNR201);
}
