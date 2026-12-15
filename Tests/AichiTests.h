#pragma once
#include "Aichi.h"
#include "JanneyTests.h"

static void checkAichi(){
    auto s=ridePreset(Series::DD51),legacy=preset(Series::DD51);
    Spec copy;
    assert(!legacy.aichi() && valid(legacy) && decode(encode(legacy),copy) && copy==legacy);
    assert(s.aichi() && s.cars==13 && s.hauledGoods());
    assert(std::abs(s.trainLength()-180.84)<1.e-7 && std::abs(s.tareTonnes()-287.4)<1.e-7);
    assert(s.installedKW()==1618 && s.speedKmh==95 && estimate(s).capacity==540);
    for(int i=0;i<s.cars;i++){
        auto role=roleOf(s,i);
        if(i)assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-s.gap())<1.e-7);
        const auto gear=mechanism(s,role,i);
        assert(gear.size()==(i?4:6) && gear[0].radius==(i?.405:.43));
        assert(std::abs(gear[0].x-gear[1].x-(i?1.9:2.2))<1.e-7);
        assert(std::abs(gear[0].x-gear[i?2:4].x-(i?9.37:11.14))<1.e-7);
        if(!i)assert(std::abs(gear[2].x-gear[3].x-1.6)<1.e-7);
        auto shell=buildCar(s,role,{.oneWay=true,.carIndex=i});
        checkMesh(shell);
        if(i){
            assert(shell.lamps.empty() && shell.meshes.contains(Beacon)==(i==12));
            Model empty=buildCar(s,role,{.oneWay=true,.carIndex=i,.separateFreight=true});
            assert(empty.triangles()+oil::numbers(i).triangles()==shell.triangles());
            for(auto& [surface,mesh]:shell.meshes)for(auto& v:mesh.vertices){
                assert(v.z>0 && v.z<3.96 && std::abs(v.y)<1.598);
                assert(hookClearance(v,13.17));
            }
        }else{
            Model hood;
            auto open=buildCar(s,role,{.oneWay=true,.cylinderCover=&hood});
            checkMesh(hood);
            checkMesh(open);
            checkLampPositions(s,shell,role,true);
            assert(open.triangles()+2*(hood.triangles()+aichi::fanBlades().triangles())==shell.triangles());
            Doors doors;
            auto fixed=buildCar(s,role,{.oneWay=true,.doors=&doors});
            checkMesh(doors[0]);
            for(double dx:{-.23,0.,.23}){
                V a={s.door()+dx,1.13,1.77},b={s.door()+dx+.001,1.79,1.77};
                assert(obstruction(s,fixed,a,b)==Count);
                for(double t:{0.,1.}){
                    auto p=doorPosition(s,t);
                    assert((obstruction(s,doors[0],a-p,b-p)==Count)==(t==1.));
                }
            }
        }
    }

    checkMesh(aichi::piston());
    checkMesh(aichi::link());
    checkMesh(aichi::block());
    checkMesh(aichi::shaft());
    checkMesh(aichi::fanBlades());
    auto initial=aichi::cycle(0.);
    std::array<double,12> lo,hi{};
    lo.fill(1.);
    for(int n=0;n<=360;n++){
        auto frames=aichi::cycle(n*pi/180.);
        if(n==360)for(size_t i=0;i<frames.size();i++)assert((frames[i].origin-initial[i].origin).norm()<1.e-8);
        for(int i=0;i<12;i++){
            auto link=frames[2*i+1],piston=frames[2*i+2];
            auto pivot=piston.origin;
            assert(std::abs(link.origin.x-pivot.x)<1.e-8);
            assert((link.point({0,0,aichi::rod})-pivot).norm()<1.e-8);
            assert(std::abs(std::hypot(link.origin.y,link.origin.z-aichi::engine.z)-.1)<1.e-8);
            assert(piston.up.y==(i%2?.5:-.5));
            double lift=std::hypot(pivot.y,pivot.z-aichi::engine.z);
            assert(std::abs(piston.up.y*lift-pivot.y)<1.e-8);
            lo[i]=std::min(lo[i],lift);
            hi[i]=std::max(hi[i],lift);
        }
    }
    for(int i=0;i<12;i++)assert(std::abs(hi[i]-lo[i]-aichi::stroke)<1.e-7);
}
