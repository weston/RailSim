#pragma once
#include "Bogie.h"
#include "Jacobs.h"

// Fit the running gear twice, just as the ride and the stationary
// exhibition do. A reused template must preserve every suspension
// component, motor, shoe and cable, including in the reversed cab.
static void checkRunningGear(const Corridor& line){
    int sets=0,cars=0;
    for(int code=0;code<fleetSize;code++){
        const Spec s=ridePreset(Series(code));
        if(s.locomotive() || s.articulated())continue;
        ++sets;
        double turn=0;
        std::map<int,Model> shapes;
        for(int i=0;i<s.cars;i++){
            ++cars;
            const auto role=roleOf(s,i);
            const auto gear=mechanism(s,role,i);
            assert(gear.size()==4);
            Model fixed,aligned;
            auto shell=buildCar(s,role,{.separateChairs=true,.trucks=&fixed,.oneWay=true,.carIndex=i});
            checkMesh(fixed);
            const bool reversed=i==s.cars-1 || (s.maxPair() && i==7);
            for(int k:{0,1}){
                const int j=reversed?1-k:k;
                const auto type=passengerTruck(s,i,j);
                const double x=(gear[2*j].x+gear[2*j+1].x)*.5;
                assert(std::abs(type.x-x)<1.e-7 && reversed==type.reversed);
                if(!shapes.contains(type.shape))shapes.emplace(type.shape,truckTemplate(s,i,type));
                const double sign=reversed?-1.:1.;
                aligned.mount(shapes.at(type.shape),{{x,0,0},{sign,0,0},{0,sign,0}});
                for(double t=297.;t<line.distance-296;t+=39.417)for(bool backwards:{false,true}){
                    const auto car=carriage(t,i,s,0,&line,backwards);
                    const auto bogie=steerTruck(s,i,x,t,car,&line,backwards);
                    turn=std::max(turn,std::abs(bogie.forward.y));
                    for(int axle=0;axle<2;axle++){
                        const auto& wheel=gear[2*j+axle];
                        const auto moved=jacobs::bearing(bogie,x,wheel.pose(t));
                        const V contact=car.point(moved.origin-bogie.up*wheel.radius);
                        const double d=t-(backwards?-1.:1.)*(s.carOffset(i)-wheel.x);
                        assert((moved.left-bogie.left).norm()<1.e-7);
                        assert(std::abs(moved.forward.norm()-1.)<1.e-7);
                        assert((contact-line.point(d)).norm()<.012);
                    }
                }
            }
            assert(aligned.triangles()==fixed.triangles());
            for(const auto& [surface,data]:fixed.meshes){
                const auto& replacement=aligned.meshes.at(surface);
                assert(data.indices==replacement.indices && data.vertices.size()==replacement.vertices.size());
                for(size_t n=0;n<data.vertices.size();n++){
                    const auto f=data.vertices[n],r=replacement.vertices[n];
                    assert(std::abs(f.x-r.x)<1.e-5 && std::abs(f.y-r.y)<1.e-5 && std::abs(f.z-r.z)<1.e-5);
                    assert(std::abs(f.nx-r.nx)<1.e-4 && std::abs(f.ny-r.ny)<1.e-4 && std::abs(f.nz-r.nz)<1.e-4);
                }
            }
            if(i==0 || reversed || i==2){
                auto detached=buildCar(s,role,{.separateChairs=true,.oneWay=true,.carIndex=i,.steerTrucks=true});
                assert(detached.triangles()==shell.triangles());
            }
        }
        assert(turn>.002);
    }
    std::cout<<sets<<" independent formations, "<<2*cars<<" bogies checked on both sides of the curve\n";
}
