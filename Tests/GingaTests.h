#pragma once
#include "Ginga.h"

static void checkGinga(){
    const auto s=ridePreset(Series::Ginga);
    assert(s.ginga() && !preset(s.series).ginga());
    assert(s.bodySeries()==Series::C58 && s.cars==5 && s.speedKmh==85);
    assert(std::abs(s.trainLength()-98.275)<1.e-6 && estimate(s).capacity==176);
    assert(std::abs(s.tareTonnes()-246.8)<1.e-6 && s.installedKW()==1781.);
    auto original=ridePreset(Series::C58);
    assert(!original.ginga() && original.imperial() && original.cars==6);
    auto on=buildCar(s,Car::Lead,{.oneWay=true});
    checkLampPositions(s,on,Car::Lead,true);
    size_t count[]={0,32,62,64,18};
    int gates=0;
    for(int i=1;i<=4;i++){
        ginga::Plan plan{i};
        assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-s.gap())<1.e-6);
        const auto role=roleOf(s,i);
        const auto a=axles(s,role,i);
        assert(!drivingCab(s,role,true) && a[0]<-1.62 && a[3]>-17.91);
        assert(std::abs(a[0]-a[1]-(plan.motor()?2.1:2.))<1.e-7);
        assert(std::abs(a[0]-a[2]-14.)<1.e-7);
        Seating seats;
        Model trucks;
        Doors doors;
        auto car=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,.carIndex=i});
        checkMesh(car);checkMesh(trucks);
        assert(car.meshes.count(plan.lacquer()) && car.meshes.at(Stripe).vertices.size()>1500);
        checkLampPositions(s,car,role,true);
        assert(seats.size()==count[i]);
        for(auto [p,dir]:seats){
            assert(dir==0 || dir==pi);
            assert(std::abs(p.z-1.685)<.0001 && std::abs(p.y)<1.05);
            double d=-p.x-.512*std::cos(dir);
            int j=int(std::round((d-plan.window(0))/1.582));
            assert(j>=plan.first() && j<plan.end());
            assert(std::abs(d-plan.window(j))<1.e-6);
            // No opaque saloon walls behind a window or seat back.
            if(p.y>0 && dir==0)
                assert(obstruction(s,car,{-d,.787,2.414},{-d+.01,1.64,2.414})==Count);
        }
        if(plan.stars()){
            assert(obstruction(s,car,{-5.418,-.388,2.331},{-4.81,-.383,2.334})==Count);
            assert(obstruction(s,car,{-5.418,-.388,2.401},{-4.483,-.383,2.406})==BoilerBlack);
            assert(obstruction(s,car,{-5.734,.861,2.338},{-3.559,.847,2.328})==Count);
        }
        auto triangles=car.triangles()+trucks.triangles();
        for(int j=0;j<doorGroups(s,role,i);j++){
            checkMesh(doors[j]);gates++;
            triangles+=doors[j].triangles();
            double x=entryCenter(s,role,j,i);
            for(double dx:{-.374,0.,.374}){
                V start{x+dx,1.19,1.781},end{x+dx+.001,1.596,1.781};
                assert(obstruction(s,car,start,end)==Count);
                for(double t:{0.,1.}){
                    auto shift=doorPosition(s,t,j,role,i);
                    assert((obstruction(s,doors[j],start-shift,end-shift)==Count)==(t==1.));
                }
            }
        }
        assert(buildCar(s,role,{.oneWay=true,.carIndex=i}).triangles()==triangles);
    }
    assert(gates==5);
}
