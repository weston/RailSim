#pragma once
#include "Geometry.h"
#include <cassert>
#include <iostream>

namespace {
// The web player renders interior trim and body shells double sided.
// Test an open sightline in the direction of increasing local X.
Surface obstruction(const Spec& s,const Model& car,V eye,V target){
    assert(target.x>eye.x);
    V ray=target-eye;
    auto dot=[](V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;};
    for(const auto& [surface,mesh]:car.meshes){
        if(surface==Glazing || material(surface,s).alpha<.5)continue;
        auto point=[&](size_t i){
            const auto& v=mesh.vertices[mesh.indices[i]];
            return V{v.x,v.y,v.z};
        };
        for(size_t i=0;i<mesh.indices.size();i+=3){
            V a=point(i),b=point(i+1),c=point(i+2);
            if(std::max({a.x,b.x,c.x})<eye.x || std::min({a.x,b.x,c.x})>target.x)continue;
            V ab=b-a,ac=c-a,h=ray.cross(ac);
            double det=dot(ab,h);
            if(std::abs(det)<1.e-10)continue;
            V diff=eye-a,r=diff.cross(ab);
            double u=dot(diff,h)/det,v=dot(ray,r)/det;
            if(u<0 || v<0 || u+v>1.)continue;
            double t=dot(ac,r)/det;
            if(t>1.e-6 && t<1.-1.e-6)return surface;
        }
    }
    return Count;
}

void checkCabSightlines(){
    {
        const auto s=ridePreset(Series::E2);
        Doors leaves;
        const auto green=buildCar(s,Car::Coach,{.doors=&leaves,.carIndex=8});
        for(double z:{1.54,2.02,2.64,3.16}){
            assert(obstruction(s,green,{-1.61,1.51,z},{-1.59,2.02,z})!=Count);
            const double x=entryCenter(s,Car::Coach,0,8);
            assert(obstruction(s,green,{x-.01,1.51,z},{x+.01,2.02,z})==Count);
            const bool visible=obstruction(s,leaves[0],{x-.01,1.51,z},{x+.01,2.02,z})==Count;
            assert(visible==(z==2.64)); // closed door with a glazed inset
        }
    }
    for(int i=0;i<fleetSize;i++){
        Spec s=ridePreset(Series(i));
        for(int length:{s.minNose(),s.noseCm,s.maxNose()}){
            s.noseCm=length;
            const auto shell=buildCar(s,Car::Lead,{.animatedWiper=true,.movingHandle=true});
            const V eye=driverEye(s,false,true);
            auto visible=[&](const char* part,V target){
                assert(target.x>eye.x);
                auto hit=obstruction(s,shell,eye,target);
                if(hit!=Count)
                    std::cerr<<s.type().code<<" at "<<length<<" cm, "<<material(hit,s).name
                             <<" blocks the "<<part<<"\n";
                assert(hit==Count);
            };
            V dial=speedDial(s)-V{.012,0,0};
            visible("speedometer",dial);
            if(!s.conventional() && !s.maxSeries()){
                const double wall=-s.nose()-cabLining(s,false);
                const auto across=[&](double y,double z){
                    return obstruction(s,shell,{wall-.13,y,z},{wall+.13,y,z});
                };
                // The two lockers should screen the saloon without
                // putting the driver's seat or the passage inside one.
                assert(eye.x>wall+.21 && across(0,3.207)!=Count);
                for(int side:{-1,1}){
                    const double x=.177-s.nose();
                    assert(obstruction(s,shell,{x,side*.718,1.16},{x+.02,side*.718,1.35})==Carpet);
                    for(double z:{1.46,2.136,2.985}){
                        assert(across(side*.67,z)!=Count);
                        assert(across(side*.383,z)==Count);
                    }
                    Journey j;
                    j.train=s;j.onboard=true;j.yaw=0.;
                    j.foot={s.door(),side*.984,platform};
                    // U001 boards at the gangway end. Walk from the
                    // actual entrance and traverse the same cab doorway.
                    const int steps=int(std::ceil((wall+.522-s.door())*60./2.85));
                    for(int step=0;step<steps;step++){
                        j.tick(1./60.,{1});
                        if(std::abs(j.foot.x-wall)<.12)assert(std::abs(j.foot.y)<.30);
                    }
                    assert(j.onboard && j.foot.x>wall+.408);
                }
            }
            for(int k:{-1,1}){
                if(linearSpeedometer(s)){
                    visible("scale",dial+V{0,k*.255,0});
                }else{
                    visible("dial edge",dial+V{0,k*.09,0});
                    visible("dial edge",dial+V{0,0,k*.09});
                }
            }
            // Look over the stepped ceiling of the observation lounge.
            if(s.loft() || s.series==Series::E2 || s.series==Series::MaxE4)
                visible("track",{eye.x+88.,0,0});
            if(s.steam())continue;
            if(s.series==Series::DD51 || s.series==Series::KiHa40){
                V rpm{.932-s.nose(),(meterOffset(s)-(s.series==Series::DD51?.302:.88))*s.halfWidth()/1.65,
                      2.743+deskRise(s)};
                for(double a:{-1.28,-.64,0.}){
                    Model brake;
                    brake.mount(masterHandle(s,1),handleFrame(s,{.acceleration=a,.door=0.},false,1));
                    for(double z:{-.045,0.,.045}){
                        V target=rpm+V{0,0,z};
                        visible("tachometer",target);
                        assert(obstruction(s,brake,eye,target)==Count);
                    }
                }
            }
            for(int j=0;j<controllerCount(s,Car::Lead);j++){
                Frame lever=handleFrame(s,{.acceleration=0.,.door=0.},false,j);
                if(s.olderDesk() && s.rotaryHandle(j)){
                    for(double a:{0.,j?-1.28:1.08}){
                        Frame grip=handleFrame(s,{.acceleration=a,.door=0.},false,j);
                        visible("controller end",grip.point({-.061,j?.221:-.221,0}));
                    }
                    continue;
                }
                if(!s.conventional() && j==1){
                    for(double a:{0.,-.64,-1.28}){
                        Frame brake=handleFrame(s,{.acceleration=a,.door=0.},false,j);
                        visible("brake bar",brake.point({0,-.18,0}));
                    }
                    continue;
                }
                visible("lever shaft",lever.point({0,0,.052}));
                visible("lever grip",lever.point({0,0,.128}));
            }
        }
    }
}
}
