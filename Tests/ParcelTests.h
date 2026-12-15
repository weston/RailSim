#pragma once
#include "Parcels.h"

static void checkParcels(){
    const auto s=ridePreset(Series::M250);
    assert(s.railCargo() && s.cars==16 && s.speedKmh==130 && estimate(s).capacity==322);
    assert(std::abs(s.trainLength()-327.2)<1.e-8 && s.installedKW()==3520 && s.tareTonnes()==406);
    auto workshop=preset(s.series);
    Spec copy;
    assert(!workshop.railCargo() && valid(workshop) && decode(encode(workshop),copy) && copy==workshop);
    const auto load=parcel::container();
    checkMesh(load);
    assert(load.triangles()>650 && load.triangles()<18000);
    int boxes=0,collectors=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const bool motor=i<2 || i>=14;
        assert(s.parcelMotor(i)==motor);
        if(i)assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-s.gap())<1.e-7);
        if(motor)collectors++;
        for(int j=0;j<parcel::count(i);j++){
            double d=parcel::bay(i,j);
            assert(d>parcel::half && d+parcel::half<s.length(i));
            if(j)assert(d-parcel::bay(i,0)>parcel::length);
            if(motor)assert(std::abs(d-parcel::pan(i))>parcel::half+1.5);
            boxes++;
        }
        auto wheels=mechanism(s,role,i);
        assert(wheels.size()==4 && wheels[0].radius==(motor?.43:.405));
        assert(std::abs(wheels[0].x-wheels[1].x-2.1)<1.e-8);
        assert(std::abs(wheels[0].x-wheels[2].x-13.6)<1.e-8);
        if(parcel::copyOf(i)!=i)continue;
        Doors doors;
        auto empty=buildCar(s,role,{.oneWay=true,.doors=&doors,.carIndex=i,.separateFreight=true});
        auto full=buildCar(s,role,{.oneWay=true,.doors=&doors,.carIndex=i});
        checkMesh(full);
        checkLampPositions(s,full,role,true);
        assert(full.lamps.size()==(i==15?2:i?0:4));
        assert(full.triangles()==empty.triangles()+parcel::count(i)*load.triangles());
        assert(full.triangles()<128000);
        assert(doorGroups(s,role,i)==(i?0:1));
        if(!i){
            checkMesh(doors[0]);
            const V closed=doorPosition(s,0.),open=doorPosition(s,1.);
            assert(closed.x==s.door() && closed.y==0. && open.x<s.door()-.747 && open.y>.1);
            for(double y:{-.261,0.,.261}){
                V a={s.door()+y,1.127,1.673},b={s.door()+y+.001,1.635,1.673};
                assert(obstruction(s,full,a,b)==Count);
                assert(obstruction(s,doors[0],a-closed,b-closed)!=Count);
                assert(obstruction(s,doors[0],a-open,b-open)==Count);
            }
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,full,eye,speedDial(s)-V{.027,0,.09})==Count);
            assert(obstruction(s,full,eye,{80.,0.,0.})==Count);
        }
    }
    assert(boxes==28 && collectors==4);
}
