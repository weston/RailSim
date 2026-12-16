#pragma once
#include "Kushiro.h"

static void checkKushiro(){
    auto s=ridePreset(Series::C11);
    assert(s.shitsugen() && s.cars==6 && s.speedKmh==75 && s.installedKW()==960.);
    assert(!preset(s.series).shitsugen());
    assert(std::abs(s.tareTonnes()-249.05)<1.e-6 && std::abs(s.trainLength()-117.85)<1.e-7);
    const int counts[]={0,36,40,64,64,36};
    const double starts[]={0,12.9,34.2,54.2,75.5,96.8};
    size_t total=0;
    int river=0,gates=0;
    for(int i=1;i<=5;i++){
        auto role=roleOf(s,i);
        assert(!drivingCab(s,role,true));
        assert(std::abs(s.carOffset(i)-starts[i])<1.e-6);
        assert(std::abs(s.carOffset(i)-s.carOffset(i-1)-s.length(i-1)-s.gap())<1.e-6);
        kushiro::Plan plan{i};
        auto gear=mechanism(s,role,i);
        assert(gear.size()==4 && std::abs(gear[0].x-gear[1].x-(plan.cafe()?2.45:2.1))<1.e-7);
        assert(std::abs(gear[0].x-gear[2].x-(plan.cafe()?14.:14.4))<1.e-7);
        Seating seats;
        Model trucks;
        Doors doors;
        Model shell=buildCar(s,role,{.seats=&seats,.trucks=&trucks,.oneWay=true,.doors=&doors,.carIndex=i});
        checkMesh(shell);checkMesh(trucks);
        checkLampPositions(s,shell,role,true);
        assert(shell.lamps.size()==(i==5?2:0));
        assert(seats.size()==size_t(counts[i]));
        total+=seats.size();
        for(auto [p,a]:seats){
            assert(p.x<0 && p.x>-plan.length() && std::abs(p.y)<1.25);
            if(plan.crane() && p.y>0){
                river++;
                assert(a==pi*.5 && p.z>1.61 && p.z<1.69);
                V eye={p.x,p.y,p.z+.734};
                assert(obstruction(s,shell,eye,eye+V{.01,1.,0})==Count);
            }else{
                assert(std::abs(p.z-(plan.crane()?1.758:1.608))<1.e-6);
                assert(a==0 || a==pi);
                double mid=-p.x-std::cos(a)*(plan.pitch()*.5-.333);
                int j=int((mid-plan.start())/plan.pitch());
                assert(j>=0 && j<plan.bays() && std::abs(plan.window(j)-mid)<1.e-6);
            }
        }
        if(plan.crane()){
            for(double d:{2.643,4.167}){
                double x=i==1?-d:d-plan.length();
                for(double h:{1.559,2.413})
                    assert(obstruction(s,shell,{x,.658,h},{x+.01,1.832,h})==Count);
                assert(obstruction(s,shell,{x,.658,1.879},{x+.01,1.832,1.879})!=Count);
            }
        }else{
            V o=plan.grill();
            // Rack visible and room for food on the top, below the flue.
            assert(obstruction(s,shell,o+V{.01,.01,.004},o+V{.011,.01,.27})==Count);
            assert(obstruction(s,shell,o-V{.006,.001,.029},o+V{.008,.001,.004})!=Count);
        }
        auto triangles=trucks.triangles()+shell.triangles();
        for(int j=0;j<doorGroups(s,role,i);j++){
            ++gates;
            checkMesh(doors[j]);
            double x=entryCenter(s,role,j,i);
            triangles+=doors[j].triangles();
            for(double dx:{-.318,0.,.318}){
                V a={x+dx,1.058,1.716},b={x+dx+.001,1.626,1.716};
                assert(obstruction(s,shell,a,b)==Count);
                for(double t:{0.,1.}){
                    V p=doorPosition(s,t,j,role,i);
                    assert((obstruction(s,doors[j],a-p,b-p)==Count)==(t==1.));
                }
            }
        }
        assert(buildCar(s,role,{.oneWay=true,.carIndex=i}).triangles()==triangles);
    }
    assert(total==240 && total==size_t(estimate(s).capacity) && river==24 && gates==8);
}
