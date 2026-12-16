#pragma once
#include "Yamaguchi.h"

static void checkExcursion(Series name){
    auto s=ridePreset(name);
    bool turn=name==Series::Yamaguchi;
    const int first=turn?2:1;
    assert(s.yamaguchi() && s.cars==first+5 && !preset(name).yamaguchi());
    assert(std::abs(s.trainLength()-(turn?146.51:126.78))<1.e-7);
    if(turn){
        assert(s.helper(1) && !s.helper(0) && !s.helper(2));
        auto h=buildCar(s,Car::Coach,{.oneWay=true,.carIndex=1});
        checkMesh(h);
        assert(h.lamps.empty() && !h.meshes.contains(Yellow));
        auto gear=mechanism(s,Car::Coach,1);
        assert(gear.size()==mechanism(ridePreset(Series::C57),Car::Lead,0).size());
        assert(std::abs(s.carOffset(1)-19.73)<1.e-7 && std::abs(s.length(1)-20.03)<1.e-7);
    }
    assert(estimate(s).capacity==245);
    auto engine=buildCar(s,Car::Lead,{.oneWay=true,.carIndex=0});
    checkMesh(engine);
    checkLampPositions(s,engine,Car::Lead,true);
    assert(engine.meshes.contains(Yellow));
    const size_t counts[]={0,23,64,40,72,46};
    size_t total=0;
    int gates=0;
    for(int i=first;i<s.cars;i++){
        auto role=roleOf(s,i);
        yama::Plan plan{s.number35(i)};
        assert(plan.no==(turn?i-1:6-i) && !drivingCab(s,role,true));
        assert(std::abs(s.carOffset(i)-(turn?40.26:20.53)-21.3*(i-first))<1.e-7);
        assert(std::abs(s.length(i)-(i==s.cars-1?21.05:20.8))<1.e-7);
        auto gear=mechanism(s,role,i);
        assert(gear.size()==4 && std::abs(gear.front().x+2.15)<1.e-7);
        assert(std::abs(gear[0].x-gear[1].x-2.1)<1.e-7 && std::abs(gear[0].x-gear[2].x-14.4)<1.e-7);
        Model trucks;
        Seating seats;
        Doors doors;
        auto shell=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,.carIndex=i});
        checkMesh(shell);
        checkMesh(trucks);
        checkLampPositions(s,shell,role,true);
        assert((!shell.lamps.empty())==(i==s.cars-1));
        size_t triangles=shell.triangles()+trucks.triangles();
        for(int j=0;j<doorGroups(s,role,i);j++){
            ++gates;
            double x=entryCenter(s,role,j,i);
            checkMesh(doors[j]);
            triangles+=doors[j].triangles();
            for(double dx:{-.327,0.,.327}){
                V a={x+dx,1.08,1.721},b={x+dx+.001,1.61,1.721};
                assert(obstruction(s,shell,a,b)==Count);
                for(double t:{0.,1.}){
                    auto p=doorPosition(s,t,j,role,i);
                    assert((obstruction(s,doors[j],a-p,b-p)==Count)==(t==1.));
                }
            }
        }
        assert(buildCar(s,role,{.oneWay=true,.carIndex=i}).triangles()==triangles);
        if(i==s.cars-1){
            auto open=buildCar(s,role,{.oneWay=true,.carIndex=i,.separateInterior=true});
            auto door=yama::deckDoor();
            checkMesh(door);
            assert(open.triangles()+door.triangles()==triangles);
            V a={-19.577,0,1.601},b={-18.71,.001,1.601};
            assert(obstruction(s,open,a,b)==Count && obstruction(s,door,a,b)!=Count);
        }
        assert(seats.size()==counts[plan.no]);
        total+=seats.size();
        for(auto [pin,yaw]:seats){
            assert(pin.z>1.58 && pin.z<1.65 && std::abs(pin.y)<1.18 && std::abs(pin.y)>.33);
            if(!plan.green()){
                if(turn){
                    pin.x=-yama::span-pin.x;
                    yaw+=pi;
                }
                int j=int((-pin.x-plan.start())/yama::pitch);
                assert(j>=0 && j<plan.bays());
                assert(std::abs(pin.x+std::cos(yaw)*.536+plan.window(j))<1.e-6);
            }
        }
    }
    assert(total==245 && gates==7);
}
static void checkYamaguchi(){
    checkExcursion(Series::C57);
    checkExcursion(Series::Yamaguchi);
}
