#pragma once
// Exercise the shared renderer without Three.js or the browser bridge.
// Cross a sloping curve where a lake feeds a canal. Even with different
// local origins the bridge water must share its vertices with each bank.
static void checkWaterfront(){
    for(int returning:{0,1}){
        Corridor line;
        line.distance=1920;
        line.tracks=2;
        line.returning=returning;
        line.course={{132,0,0},{470,.17,.018},{800,-.16,-.013},{1330,.13,.009},{1788,0,0}};
        line.terrain.resize(13);
        const int bridge=returning?6:5;
        for(int i=bridge-1;i<=bridge+1;i++){
            auto& sample=line.terrain[i];
            sample.leftBank=sample.rightBank=i==bridge?Land::Grass:i<bridge?Land::Coast:Land::Canal;
            if(i==bridge)sample.structure=1;
        }
        line.prepare();
        const auto height=line.terrain[bridge].water;
        assert(height&&!line.terrain[bridge+2].water);
        auto patch=[&](int id){
            line.base=id*160.;
            assert(line.terrain[id].water==height);
            Model m;
            if(id==bridge)buildOpenBridge(m,line,id);
            else buildWayside(m,line,id);
            checkMesh(m);
            auto& water=m.meshes.at(Water);
            for(auto& v:water.vertices){
                assert(std::abs(v.z-*height)<.00002);
                v.x+=float(line.base);
            }
            return water.vertices;
        };
        const auto crossing=patch(bridge);
        for(int i:{bridge-1,bridge+1}){
            const auto bank=patch(i);
            int joined=0;
            for(const auto& v:bank){
                for(const auto& w:crossing)
                    if(std::abs(v.x-w.x)<.00012&&std::abs(v.y-w.y)<.00012){joined++;break;}
            }
            assert(joined>=(i<bridge?30:8));
        }
    }
}
// Between the Rokko high line and Himeji, the street below the viaduct
// and the canal retain each other. At the middle of the canal there is
// just one face, from the street to the lower lip of the quay.
static void checkRetainingWall(){
    for(bool back:{false,true}){
        Corridor line;
        line.distance=1600;
        line.tracks=2;
        line.returning=back;
        line.course={{132,0,0},{1468,0,0}};
        line.terrain.resize(11);
        for(int i=0;i<=10;i++){
            auto& cell=line.terrain[i];
            cell.leftBank=cell.rightBank=(i<5)!=back?Land::Elevated:Land::Canal;
        }
        line.prepare();
        int faces=0;
        for(int cell:{4,5}){
            line.base=cell*160.;
            Model model;
            buildWayside(model,line,cell);
            checkMesh(model);
            for(auto material:{Bank,Pier}){
                const auto& vertices=model.meshes[material].vertices;
                for(size_t i=0;i<vertices.size();i+=4){
                    double low=0,high=-100;
                    bool inside=true;
                    for(int j=0;j<4;j++){
                        const auto& v=vertices[i+j];
                        if(std::abs(v.x+line.base-800.)>.001||v.y> -16.||v.y< -23.)inside=false;
                        low=std::min(low,double(v.z));
                        high=std::max(high,double(v.z));
                    }
                    if(!inside)continue;
                    ++faces;
                    assert(std::abs(low+9.94)<.001 && std::abs(high+4.74)<.001);
                }
            }
        }
        assert(faces==1);
    }
}

static void checkRouteScenery(){
    checkWaterfront();
    checkRetainingWall();
    // The water in each rice paddy is level even on a falling curve.
    for(bool back:{false,true}){
        Corridor line;
        line.distance=1920;
        line.tracks=2;
        line.returning=back;
        line.course={{132,0,0},{750,.12,-.024},{1510,-.22,-.019},{1788,0,0}};
        line.terrain.resize(13);
        for(auto& sample:line.terrain)sample.leftBank=sample.rightBank=Land::Paddies;
        line.prepare();
        Model field;
        buildWayside(field,line,back?5:6);
        checkMesh(field);
        const auto& water=field.meshes.at(Water);
        assert(water.indices.size()>=120*6);
        for(size_t j=0;j<water.indices.size();j+=3){
            double z=water.vertices[water.indices[j]].z;
            for(int k=1;k<3;k++)assert(water.vertices[water.indices[j+k]].z==z);
        }
    }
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
    // Splitting an extended platform across the streaming grid must
    // neither omit nor duplicate a bay, a door marker or an end gate.
    for(int reach:{110,190,318,430}){
        Corridor line;
        line.distance=1920;
        line.tracks=2;
        line.halls={Hall::Branches,Hall::Ironwork};
        line.platformReach=reach;
        line.course={{442,0,0},{940,.18,.01},{1478,0,0}};
        line.prepare();
        Model whole;
        buildPlatform(whole,0.,0.,Midori,&line);
        buildPlatform(whole,line.distance,0.,Hinode,&line);
        size_t total=0;
        for(int j=-3;j<=12;j++){
            Model cell;
            buildPlatformCell(cell,line,j);
            if(cell.meshes.empty())continue;
            checkMesh(cell);
            total+=cell.triangles();
            for(const auto& part:cell.meshes)
                for(const auto& v:part.second.vertices)assert(v.x>=j*160-24 && v.x<=(j+1)*160+24);
        }
        assert(total==whole.triangles());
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
