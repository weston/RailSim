#pragma once
#include "Umekoji.h"
#include "SteamLayout.h"

static void checkUmekoji(){
    const Spec s=ridePreset(Series::Mogul);
    assert(s.umekoji() && !preset(s.series).umekoji() && s.cars==3 && !valid(s));
    assert(s.speedKmh==95 && std::abs(s.trainLength()-52.929)<1.e-6 && estimate(s).capacity==208);
    assert(steamLayout(s.series).tenderX(s).axles==3);
    for(int i=1;i<=2;i++){
        const Car role=roleOf(s,i);
        Seating seats;
        Doors doors;
        Model trucks;
        Model m=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,
                                .carIndex=i,.separateInterior=true});
        checkMesh(m);checkMesh(trucks);checkLampPositions(s,m,role,true);
        assert(seats.size()==size_t(i==1?108:100));
        for(auto [pos,dir]:seats){
            assert(std::abs(pos.y)<1.282 && pos.z>1.643 && pos.z<1.737);
            assert(pos.x<-.116 && pos.x> -s.length(i)+.114 && std::isfinite(dir));
        }
        int n=doorGroups(s,role,i);
        assert(n==9);
        size_t tris=m.triangles()+trucks.triangles();
        for(int j=0;j<n;j++){
            double x=entryCenter(s,role,j,i);
            assert(j==8 || std::abs(x+kyoto::opening(j))<.001);
            checkMesh(doors[j]);
            auto open=kyoto::swing(s,i,j,1.);
            Model held;
            held.mount(doors[j],open);
            for(double dx:{-.301,0.,.301}){
                V lo{x+dx,1.13,1.592},hi{x+dx+.002,1.762,1.612};
                assert(obstruction(s,m,lo,hi)==Count);
                assert(obstruction(s,doors[j],lo,hi)!=Count);
                assert(obstruction(s,held,lo,hi)==Count);
            }
            // No glazing between a seated child and the passing scenery.
            if(j<kyoto::bays(i))
                assert(obstruction(s,m,{x,-1.073,2.549},{x+.001,-1.748,2.552})==Count);
            const V pin{x+kyoto::hingeOffset,kyoto::hingeY,1.558};
            for(double t:{0.,.37,.75,1.}){
                auto f=kyoto::swing(s,i,j,t);
                assert((f.point(pin)-pin).norm()<1.e-8);
                for(auto& [surface,mesh]:doors[j].meshes)
                    for(auto& v:mesh.vertices){
                        auto p=f.point({v.x,v.y,v.z});
                        assert(p.x<0 && p.x>-kyoto::body && p.y<1.449 && p.y>.541);
                    }
            }
            tris+=doors[j].triangles();
        }
        if(i==2)for(int side:{-1,1}){
            auto seat=kyoto::tipSeat(side);
            checkMesh(seat);
            tris+=seat.triangles();
        }
        assert(buildCar(s,role,{.oneWay=true,.carIndex=i}).triangles()==tris);
    }
}
