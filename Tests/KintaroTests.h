#pragma once
#include "Kintaro.h"
#include "JanneyTests.h"
#include "Parcels.h"
#include "Koki.h"

static void checkKintaro(){
    auto pieces=kintaro::links();
    size_t linked=0;
    for(const auto& link:pieces){
        checkMesh(link);
        linked+=link.triangles();
    }
    for(bool rear:{true,false}){
        double last=0;
        for(int j=0;j<=40;j++){
            auto pose=kintaro::pose(rear,j/40.);
            V head=pose[4].origin;
            assert(head.z>last && head.z+.151<=5.288001);
            assert(std::abs(head.x+(rear?8.57:3.53))<1.e-6);
            if(j==40)assert(std::abs(head.z+.151-5.288)<1.e-6);
            for(int arm:{0,2}){
                auto a=pose[arm],b=pose[arm+1];
                assert(std::abs(a.forward.norm()-1.)<1.e-7 && std::abs(b.forward.norm()-1.)<1.e-7);
                assert((b.origin-a.point({1.172,0,0})).norm()<1.e-7);
                assert((head-b.point({.919,0,0})).norm()<1.e-7);
            }
            last=head.z;
        }
    }
    for(auto id:{Series::EH500,Series::Annaka}){
        auto s=ridePreset(id),legacy=preset(id);
        Spec copy;
        bool tank=id==Series::Annaka;
        assert(s.cars==14 && s.kintaro() && s.annaka()==tank);
        assert(!legacy.kintaro() && valid(legacy) && decode(encode(legacy),copy) && copy==legacy);
        assert(std::abs(s.trainLength()-(tank?160.6:269.8))<1.e-7);
        assert(s.installedKW()==4000 && std::abs(s.tareTonnes()-(tank?326.4:446.4))<1.e-7);
        assert(s.speedKmh==(tank?95:110) && estimate(s).capacity==(tank?483:256));
        for(int i=0;i<s.cars;i++){
            auto role=roleOf(s,i);
            if(i)assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-s.gap())<1.e-6);
            auto gear=mechanism(s,role,i);
            assert(gear.size()==4 && gear.front().radius==(i<2?.56:.405));
            assert(std::abs(gear[0].x-gear[2].x-(i<2?6.75:tank?7.:14.2))<1.e-6);
            assert(std::abs(gear[0].x-gear[1].x-(i<2?2.5:tank?1.9:2.1))<1.e-6);
            assert(controllerCount(s,role)==(i?0:2) && drivingCab(s,role,true)==(i==0));
            auto shell=buildCar(s,role,{.oneWay=true,.carIndex=i});
            checkMesh(shell);
            if(i<2){
                Doors doors;
                Model arm,trucks;
                auto fixed=buildCar(s,role,{.trucks=&trucks,.oneWay=true,.doors=&doors,.pantograph=&arm,.carIndex=i});
                checkMesh(trucks);
                assert(fixed.triangles()+trucks.triangles()+linked==shell.triangles());
                assert(shell.lamps.size()==(i?0:4));
                assert(shell.meshes.contains(Panel));
                if(i==0){
                    checkLampPositions(s,shell,role,true);
                    checkMesh(doors[0]);
                    for(double dx:{-.229,0.,.237}){
                        V a={s.door()+dx,1.09,1.677},b={s.door()+dx+.001,1.791,1.677};
                        assert(obstruction(s,shell,a,b)==Count);
                        for(double t:{0.,1.}){
                            auto p=doorPosition(s,t);
                            assert((obstruction(s,doors[0],a-p,b-p)==Count)==(t==1.));
                        }
                    }
                }
            }else{
                assert(shell.lamps.empty());
                auto bare=buildCar(s,role,{.oneWay=true,.carIndex=i,.separateFreight=true});
                auto extra=tank?taki::number(i).triangles():koki::number(i).triangles()+2*parcel::container(true).triangles();
                assert(shell.triangles()==bare.triangles()+extra);
                assert(shell.meshes.contains(Beacon)==(i==13));
                if(tank)for(const auto& [surface,mesh]:shell.meshes)for(auto v:mesh.vertices){
                    assert(hookClearance(v,10.9) && std::abs(v.y)<1.295);
                    assert(v.z>0 && v.z<3.387);
                }
            }
        }
    }
}
