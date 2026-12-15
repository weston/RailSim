#pragma once
#include "Vse.h"
#include "Jacobs.h"

static void checkVse(){
    const auto s=ridePreset(Series::VSE);
    assert(s.vse() && !preset(s.series).vse() && s.cars==10 && s.speedKmh==110);
    assert(std::abs(s.trainLength()-146.8)<1.e-5 && estimate(s).capacity==358);
    const size_t capacity[]={48,40,12,40,40,40,40,10,40,48};
    checkMesh(vse::chair());
    int axles=0,motors=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const auto cabin=vse::plan(i);
        Seating places;
        Model trucks;
        Doors doors;
        auto car=buildCar(s,role,{.seats=&places,.separateChairs=true,.trucks=&trucks,.doors=&doors,.carIndex=i});
        checkMesh(car);
        checkMesh(trucks);
        checkMesh(doors[0]);
        assert(!doors[1].triangles() && doorGroups(s,role,i)==1);
        assert(places.size()==capacity[i]);
        for(size_t j=0;j<places.size();j++){
            const auto& seat=places[j];
            assert(std::abs(seat.position.y)<s.halfWidth()-.175);
            assert(seat.position.x<0. && seat.position.x>-s.length(i));
            if(cabin.end() && j<16){
                const double sign=i?-1:1;
                const double d=i?s.length(i)+seat.position.x:-seat.position.x;
                assert(std::abs(d-vse::gallery-vse::frontPitch*(j/4))<.001);
                assert(std::cos(seat.facing)*sign>.999);
                if(j<4){
                    V eye{seat.position.x+sign*.034,seat.position.y,2.231};
                    V at{eye.x+sign*58,0.,0.};
                    assert((i?obstruction(s,car,at,eye):obstruction(s,car,eye,at))==Count);
                }
            }else if(!cabin.saloon()){
                assert(std::abs(std::abs(seat.facing)-pi/36.)<1.e-5);
                assert(seat.position.y*seat.facing>0.);
            }
        }
        const auto gear=mechanism(s,role);
        assert(gear.size()==size_t(i?2:4));
        axles+=int(gear.size());
        for(int pair=0;pair<(i?1:2);pair++){
            const auto kind=jacobs::truck(s,i,pair);
            const double cx=jacobs::pivot(s,i,pair);
            motors+=kind==jacobs::Stand::Motor;
            for(int j=0;j<2;j++){
                const auto& wheel=gear[2*pair+j];
                assert(wheel.kind==Part::Axle && std::abs(wheel.x-cx-(j?-1.1:1.1))<1.e-5);
                assert(wheel.radius==(kind==jacobs::Stand::Leading?.381:.43));
                const auto& caps=trucks.meshes.at(Iron).vertices;
                assert(std::any_of(caps.begin(),caps.end(),[&](const Vertex& v){
                    return v.y>1.14 && std::abs(v.x-wheel.x)<1.e-5 && std::abs(v.z-wheel.radius)<1.e-5;
                }));
            }
        }
        const double gate=entryCenter(s,role,0,i);
        const V open=doorPosition(s,1.,0,role,i);
        assert(std::abs(open.x)>cabin.opening() && open.y>.102);
        for(double edge:{-.279,0.,.279})for(double z:{1.219,2.712}){
            const V a{gate+edge-.001,1.197,z},b{gate+edge+.001,1.524,z};
            assert(obstruction(s,car,a,b)==Count);
            if(z<2.)assert(obstruction(s,doors[0],a,b)!=Count);
        }
    }
    assert(axles==22 && motors==8);
}

static void checkArticulation(const Corridor& line,Series series){
    const auto s=ridePreset(series);
    double turn=0.;
    for(bool reverse:{false,true})for(double t=167.;t<line.distance-168;t+=1.79){
        V previous;
        const double sign=reverse?-1.:1.;
        for(int i=0;i<s.cars;i++){
            auto body=carriage(t,i,s,0,&line,reverse);
            const auto gear=mechanism(s,roleOf(s,i));
            if(i)assert((body.point({s.gap()/2,0,0})-previous).norm()<.001);
            for(int j=0;j<(i?1:2);j++){
                const double x=jacobs::pivot(s,i,j);
                auto truck=jacobs::suspension(s,i,j,t,body,&line,reverse);
                previous=body.point(truck.origin);
                turn=std::max(turn,std::abs(truck.forward.y));
                const double d=t-sign*(s.carOffset(i)-x);
                assert((previous-line.point(d)).norm()<.001);
                for(int k=0;k<2;k++){
                    const auto& wheel=gear[j*2+k];
                    auto moved=jacobs::bearing(truck,x,wheel.pose(t));
                    const V contact=body.point(moved.origin-truck.up*wheel.radius);
                    assert((contact-line.point(d+sign*(wheel.x-x))).norm()<.004);
                    assert((moved.left-truck.left).norm()<1.e-6);
                    assert(std::abs(moved.forward.norm()-1.)<1.e-6);
                }
            }
        }
    }
    assert(turn>.002);
}
