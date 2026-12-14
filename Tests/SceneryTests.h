#pragma once
// Exercise the shared renderer without Three.js or the browser bridge.
static void checkRouteScenery(){
    for(double metres:{1280.,10240.}){
        Corridor out;
        out.distance=metres;
        out.course={{132,0,0},{.37*metres,.22,.016},{.71*metres,-.16,-.018},{metres-132,0,0}};
        out.prepare();
        Corridor back=out;
        back.returning=true;
        back.prepare();
        for(int s=-120;s<=metres+120;++s){
            auto a=out.point(s), b=back.point(metres-s);
            assert((a+b-V{metres,0,2*a.z}).norm()<1.e-8);
            // One 2 m sample either side of each knot participates in
            // Hermite easing. All 130 m inside it must be exactly level.
            if(s<130 || s>=metres-130)assert((out.point(s+1)-a-V{1,0,0}).norm()<1.e-8);
        }
    }
    assert(stationHall("Kofu")==Hall::Standard);
    assert(stationHall("Shibecha")==Hall::Shelter);
    for(int direction:{-1,1}){
        Model end;
        platformEnd(end,Frame{},direction);
        checkMesh(end);
        for(const auto& part:end.meshes)
            for(const auto& v:part.second.vertices){
                assert(v.y>2.1 && v.y<6.5 && v.z<2.6);
                assert(v.x*direction>-.2 && v.x*direction<3.61);
            }
    }
    for(auto city:{"Tokyo","Osaka","Asahikawa","Sapporo","Kochi","Nagasaki"}){
        auto hall=stationHall(city);
        assert(hall!=Hall::Standard && hall!=Hall::Shelter);
        for(int bay:{0,1,13}){
            Model part;
            hallBay(part,Frame{},hall,bay);
            checkMesh(part);
            for(const auto& surface:part.meshes)
                for(const auto& v:surface.second.vertices){
                    // Inside the fences. All cross members clear even
                    // the tops of the overhead wire supports.
                    assert(v.y>-8.46 && v.y<20.46);
                    assert(v.z>8.36 || v.y<-7.56 || v.y>19.56);
                }
        }
    }
    std::cout<<"Reversed track, flat station throats, platform steps and concourses passed\n";
}
