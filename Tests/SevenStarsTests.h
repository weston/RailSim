#pragma once
#include "SevenStars.h"

static void checkSevenStars(){
    const auto s=ridePreset(Series::SevenStars);
    assert(s.nanatsu() && s.cars==8 && s.speedKmh==100);
    assert(std::abs(s.trainLength()-163.5)<1.e-7);
    auto old=preset(s.series);
    assert(!old.nanatsu() && old.cars==4 && old.noseCm==303);
    old.noseCm=old.rearNoseCm();
    assert(!old.nanatsu() && drivingCab(old,Car::Tail,false));
    checkBlades(s);
    constexpr int beds[]={0,0,0,2,4,6,4,4};
    int guests=0;
    for(int car=0;car<8;car++){
        const auto role=roleOf(s,car);
        assert(drivingCab(s,role,true)==!car);
        assert(drivingCab(s,role,false)==!car);
        assert(controllerCount(s,role)==(car?0:2));
        const auto gear=mechanism(s,role,car);
        assert(gear.size()==(car?4:6));
        for(size_t i=0;i<gear.size();i++){
            assert(gear[i].radius==(car?.405:.455));
            if(i%2)assert(std::abs(gear[i-1].x-gear[i].x-(car?2.1:2.3))<1.e-6);
            else if(i)assert(std::abs(gear[i-2].x-gear[i].x-(car?14.:6.2))<1.e-6);
        }
        Doors panels;
        Seating cabin;
        auto body=buildCar(s,role,{.seats=&cabin,.oneWay=true,.doors=&panels,.carIndex=car});
        checkMesh(body);
        checkLampPositions(s,body,role,true);
        assert(body.lamps.size()==size_t(car==7?4:car?0:5));
        assert(body.triangles()<(car?66800:80800));
        assert(cabin.size()==size_t(beds[car]));
        for(auto seat:cabin){
            assert(seat.position.x<-.569 && seat.position.x>.57-s.length(car));
            assert(std::abs(seat.position.y)<.528 && seat.position.z>1.761);
            ++guests;
        }
        assert(doorGroups(s,role,car)==1);
        checkMesh(panels[0]);
        assert(!panels[1].triangles());
        if(!car)continue;
        stars::Plan p{car};
        assert(std::abs(s.length(car)-p.end())<1.e-6);
        assert(p.suites()*2==beds[car]);
        auto unseat=doorPosition(s,.156,0,role,car);
        auto open=doorPosition(s,1,0,role,car);
        assert(unseat.x==0. && open.y>.11 && unseat.y==open.y);
        assert((open.x>0.)==aftOnly(s,car) && std::abs(open.x)>.891);
        for(double dx:{-.287,.003,.288})for(double z:{1.31,1.97,3.189}){
            double x=entryCenter(s,role,0,car)+dx;
            V a{x,1.201,z},b{x+.001,1.692,z};
            assert(obstruction(s,body,a,b)==Count);
            assert(obstruction(s,panels[0],a,b)!=Count);
            assert(obstruction(s,panels[0],a-open,b-open)==Count);
        }
        if(car==3){
            Doors studioDoors;
            const auto studio=buildCar(s,role,{.oneWay=true,.doors=&studioDoors,.carIndex=car,.separateInterior=true});
            assert(studioDoors[0].triangles()==panels[0].triangles());
            int total=studio.triangles();
            for(int k:{-1,1}){
                const auto bed=stars::bedding(k);
                checkMesh(bed);
                total+=bed.triangles();
                for(auto& [id,mesh]:bed.meshes)for(auto& v:mesh.vertices){
                    assert(v.x*k<stars::hingeHalf && std::abs(v.y)<1.092);
                    assert(std::hypot(v.x,v.z)<stars::hingeHalf);
                }
            }
            assert(size_t(total)==body.triangles());
            // Standing in the side passage, both folded beds are within
            // reach through the open partition.
            for(double dx:{-.94,.01,.953}){
                V a{-p.bed(0)+dx,1.338,2.573},b{a.x+.001,.379,2.161};
                assert(obstruction(s,studio,a,b)==Count);
            }
        }
        if(car==7)for(double y:{-.804,.0,.821})for(double z:{2.288,2.987}){
            assert(obstruction(s,body,{-p.end()-.3,y,z},{-17.713,.001,2.45})==Count);
        }
    }
    assert(guests==20 && guests==estimate(s).capacity);
}
