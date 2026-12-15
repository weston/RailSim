#pragma once
#include "Hinotori.h"

static void checkHinotori(){
    const auto s=ridePreset(Series::Hinotori);
    assert(!preset(s.series).hinotori() && s.hinotori() && s.cars==8);
    assert(s.speedKmh==130 && std::abs(s.trainLength()-166.2)<1.e-6);
    for(bool premium:{false,true}){
        const auto parts=hino::chair(premium);
        for(auto& mesh:parts)checkMesh(mesh);
        checkMesh(hino::upright(parts,premium));
        for(int i=0;i<=40;i++){
            const auto frames=hino::position(premium,i*.025);
            // The tray is the rear-most fitting at -.46. Maintain
            // clearance from the permanent shell and the next row.
            const double pitch=premium?1.3:1.16;
            for(int q=0;q<3;q++)for(auto& [id,mesh]:parts[q+1].meshes)
                for(auto& v:mesh.vertices){
                    auto p=frames[q].point({v.x,v.y,v.z});
                    assert(p.x>-.361 && p.x<pitch-.468 && p.z>-.47);
                }
        }
        auto up=hino::position(premium,0.),down=hino::position(premium,1.);
        assert(down[0].origin.x>up[0].origin.x+.112);
        assert(down[1].up.x<up[1].up.x-.176);
        assert(down[2].forward.z>(premium?.82:.16));
    }
    constexpr int tickets[]={21,52,52,40,48,41,52,21};
    int count=0;
    for(int i=0;i<s.cars;i++){
        const auto role=roleOf(s,i);
        const auto p=hino::plan(i);
        assert(shellHeight(s,role,i)==(p.premium()?4.135:3.74));
        Seating seats;
        Doors doors;
        Model arm,gear;
        auto car=buildCar(s,role,{.seats=&seats,.separateChairs=true,.trucks=&gear,
            .doors=&doors,.pantograph=&arm,.carIndex=i});
        checkMesh(car);checkMesh(gear);checkMesh(doors[0]);
        assert(!doors[1].triangles() && seats.size()==size_t(tickets[i]));
        assert(car.lamps.size()==(i==0?20:i==7?2:0));
        assert(collectorOn(s,i)==p.motor());
        if(p.motor())checkMesh(arm);
        else assert(!arm.triangles());
        for(auto& seat:seats){
            assert(!seat.facing);
            auto v=seat.position;
            const double d=i==7?s.length(i)+v.x:-v.x;
            assert(std::abs(v.z-p.floor()-.47)<1.e-6 && d>p.begin() && d<p.end());
            assert(std::abs(v.y)<s.halfWidth()-.3);
            ++count;
        }
        auto axes=axles(s,role);
        for(int j:{0,2})assert(std::abs(axes[j]-axes[j+1]-2.2)<1.e-6);
        const auto gate=entryCenter(s,role,0,i);
        auto slide=doorPosition(s,1.,0,role,i);
        assert(std::abs(std::abs(slide.x)-.926)<1.e-6 && slide.y<-.096 && (slide.x>0)==(i==0));
        for(double z:{1.461,2.486})for(double d:{-.291,0.,.291}){
            const V a{gate+d-.002,1.147,z},b{gate+d+.002,1.55,z};
            assert(obstruction(s,car,a,b)==Count);
            assert((obstruction(s,doors[0],a,b)==Count)==(d==0. && z>2.));
        }
        if(i==0){
            const auto eye=driverEye(s,false,true);
            assert(obstruction(s,car,eye,{eye.x+85.,0.,0.})==Count);
            assert(obstruction(s,car,eye,speedDial(s)-V{.021,0,0})==Count);
        }
    }
    assert(count==327 && estimate(s).capacity==count);
}
