#pragma once
#include "Koki.h"

static void checkKoki(){
    auto s=ridePreset(Series::EF210);
    assert(s.momotaro() && s.cars==13 && s.speedKmh==110);
    assert(s.installedKW()==3390 && std::abs(s.tareTonnes()-441.)<1.e-7);
    assert(std::abs(s.trainLength()-263.)<1.e-7 && estimate(s).capacity==300);
    const auto classic=preset(s.series);
    Spec copy;
    assert(valid(classic) && decode(encode(classic),copy) && copy==classic && !copy.momotaro());
    std::array<size_t,3> loads;
    for(int i=0;i<3;i++){
        auto box=koki::dryBox(i);
        checkMesh(box);
        loads[i]=box.triangles();
        assert(loads[i]>2000 && loads[i]<8000);
        for(const auto& [key,mesh]:box.meshes)for(const auto& v:mesh.vertices){
            assert(std::abs(v.x)<=koki::boxLength*.5+.0001 && std::abs(v.y)<=koki::boxWidth*.5+.0001);
            assert(v.z>=-.003 && v.z<=2.501);
        }
    }
    Doors doors;
    Model trucks;
    const auto shell=buildCar(s,Car::Lead,{.trucks=&trucks,.oneWay=true,.doors=&doors});
    checkMesh(shell);
    checkMesh(trucks);
    checkMesh(doors[0]);
    checkLampPositions(s,shell,Car::Lead,true);
    assert(shell.lamps.size()==2);
    assert(shell.triangles()+trucks.triangles()==buildCar(s,Car::Lead).triangles());
    const V shut=doorPosition(s,0.),open=doorPosition(s,1.);
    assert(shut.x==s.door() && open.x<s.door()-.693 && open.y>.08);
    for(double dx:{-.223,0.,.221}){
        const V a={s.door()+dx,1.138,1.693},b={s.door()+dx+.001,1.711,1.693};
        assert(obstruction(s,shell,a,b)==Count);
        assert(obstruction(s,doors[0],a-shut,b-shut)!=Count);
        assert(obstruction(s,doors[0],a-open,b-open)==Count);
    }
    const auto gear=mechanism(s,Car::Lead);
    assert(gear.size()==6);
    for(int i=0;i<6;i++){
        assert(gear[i].radius==.56);
        assert(std::abs(gear[i].x+3.7+(i/2)*5.4+(i%2?1.25:-1.25))<1.e-6);
    }
    std::array<int,3> used{};
    for(int i=1;i<s.cars;i++){
        auto role=roleOf(s,i);
        assert(!drivingCab(s,role,true) && controllerCount(s,role)==0);
        const auto axles=mechanism(s,role,i);
        assert(axles.size()==4 && axles.front().radius==.405);
        assert(std::abs(axles.front().x-axles.back().x-16.3)<1.e-7);
        assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-.8)<1.e-7);
        const auto empty=buildCar(s,role,{.oneWay=true,.carIndex=i,.separateFreight=true});
        const auto full=buildCar(s,role,{.oneWay=true,.carIndex=i});
        assert(full.lamps.empty());
        checkMesh(full);
        size_t expected=empty.triangles()+koki::number(i).triangles();
        for(int j=0;j<5;j++){
            assert(koki::bay(j)>koki::boxLength*.5 && koki::bay(j)+koki::boxLength*.5<19.);
            if(j)assert(koki::bay(j)-koki::bay(j-1)>koki::boxLength);
            const int c=koki::color(i,j);
            used.at(c)++;
            expected+=loads.at(c);
        }
        assert(full.triangles()==expected);
    }
    for(int n:used)assert(n>0);
}
