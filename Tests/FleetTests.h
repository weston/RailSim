#pragma once
#include <set>
#include "Sound.h"

// Exercise all profile-dependent behavior, including coupled frames at a curve.
static void checkFleet(){
    Spec migrated;
    assert(decode(R"({"version":1,"paint":4,"noseCm":1300,"cars":4,"speedKmh":480})",migrated));
    assert(migrated.series==Series::E5 && migrated.version==2 && migrated.noseCm==1300 && migrated.paint==Finish::Pearl);
    assert(!decode(R"({"version":1,"series":1,"paint":0,"noseCm":1080,"cars":3,"speedKmh":320})",migrated));
    assert(!decode(R"({"version":2,"series":99,"paint":0,"noseCm":1080,"cars":3,"speedKmh":320})",migrated));
    assert(!decode(R"({"version":2,"series":8,"paint":0,"noseCm":1080,"cars":3,"speedKmh":320})",migrated));
    assert(!decode(R"({"version":2,"series":8,"paint":0,"noseCm":240,"cars":3,"speedKmh":320,"extra":1})",migrated));
    const char* cases[]={"Hayabusa","Komachi","Kagayaki","Nozomi","Doctor Yellow","0 series","500 series",
                         "Double-decker","Yamanote","Chuo","Narita Express","KiHa 40","Sunrise Express"};
    static_assert(sizeof(cases)/sizeof(*cases)==fleetSize);
    Studio gallery;assert(gallery.begin());
    gallery.next(-1);assert(gallery.game.train.series==Series::Sunrise);
    gallery.next(1);assert(gallery.game.train==Spec{});
    std::set<size_t> unique;
    LocalDesigner ai;
    for(int i=0;i<fleetSize;i++){
        auto id=Series(i);auto s=preset(id);assert(valid(s));Spec read;
        assert(decode(encode(s),read) && read==s);
        assert(ai.interpret(cases[i],{}).spec==s && ai.interpret(cases[i],{}));
        auto fromCode=ai.interpret(s.type().code,{});
        assert(fromCode && fromCode.spec==s);
        gallery.select(id);assert(gallery.game.train==s);
        gallery.cycle(1);assert(valid(gallery.game.train));gallery.undo();assert(gallery.game.train==s);
        for(int cm:{s.minNose(),s.noseCm,s.maxNose()}){
            auto variation=s;variation.noseCm=cm;
            assert(valid(variation) && decode(encode(variation),read) && read==variation);
            auto body=buildCar(variation,Car::Lead);checkMesh(body);
            if(cm==s.noseCm){
                size_t hash=0;
                for(auto& pair:body.meshes)for(auto& v:pair.second.vertices)
                    for(float coord:{v.x,v.y,v.z})hash=hash*16777619u+size_t(100000+coord*1000);
                unique.insert(hash);
            }
            assert(!body.meshes[Glazing].indices.empty());
            Journey j;j.train=variation;j.action();
            for(int step=0;step<540;step++)j.tick(1./60,{});
            assert(j.onboard && std::abs(j.foot.x-variation.door())<.04 && std::abs(j.foot.y)<.04);
            j.action();assert(j.view==View::Driver);
            j.tick(.1,{0,0,true});assert(j.run.speed==0 && !j.run.open);
            for(int step=0;step<420;step++)j.tick(1./60,{0,0,true});
            assert(j.run.speed>2 && j.run.door==0);
            for(auto view:{View::Driver,View::Seat,View::Chase,View::Trackside,View::Walk}){
                j.change(view);auto camera=j.camera();
                assert((camera.eye-camera.target).norm()>.5 && std::isfinite(camera.eye.norm()));
            }
            for(int step=0;step<650;step++)j.tick(1./60,{0,0,false,true});
            assert(j.run.speed==0);
            j.run.automatic=true;
            for(int step=0;step<1650;step++)j.tick(.1,{});
            assert(j.run.position>endOfLine-2 && j.run.speed==0);
            j.home();assert(j.train==variation && !j.onboard);
        }
        for(auto kind:{Car::Coach,Car::Tail})checkMesh(buildCar(s,kind));
        checkMesh(buildDoor(s));
        rail::Sound sound;
        double energy=0;
        for(int step=0;step<12000;step++){
            double sample=sound.sample(48000,35.,step>2000,s.series);
            assert(std::isfinite(sample) && std::abs(sample)<1.);
            energy+=sample*sample;
        }
        assert(energy>1.);
        if(s.splitLevel()){
            Journey ride;ride.train=s;ride.onboard=true;ride.change(View::Seat);
            auto upper=ride.camera();assert(ride.deck==1 && ride.interiorCar()==1);
            ride.change(View::Seat);auto lower=ride.camera();assert(ride.deck==2 && ride.interiorCar()==1);
            assert(upper.eye.z-lower.eye.z>1.5 && lower.eye.x<-s.length());
            ride.change(View::Seat);assert(!ride.deck && ride.interiorCar()==0);
            ride.train.cars=2;ride.change(View::Seat);assert(!ride.deck);
        }
        auto wheels=axles(s);
        assert(std::abs(wheels[0]+wheels[3]+s.length())<.001);
        for(double distance:{0.,350.,790.,1230.}){
            auto lead=carriage(distance,0,s),coach=carriage(distance,1,s);
            auto gap=(lead.point({-s.length(),0,0})-coach.origin).norm();
            assert(std::abs(gap-.55)<.01);
            assert(std::abs((track(distance+1).origin-track(distance).origin).norm()-1.)<.0001);
        }
        std::cout<<s.type().code<<"  "<<s.length()<<" m  design, mesh and ride passed\n";
    }
    assert(unique.size()==fleetSize);
    assert(ai.interpret("make it go 500 km/h",{}).spec.series==Series::E5);
    auto custom=ai.interpret("a purple yamanote with two cars",{});
    assert(custom && custom.spec.series==Series::E235 && custom.spec.paint==Finish::Violet && custom.spec.cars==2);
    gallery.finish(false);assert(gallery.game.train==Spec{});
}
