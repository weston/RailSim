#pragma once
#include "Janney.h"

// Only the hook and the tip of the guard extend past the nominal face.
static bool hookClearance(Vertex v,double back){
    double out=std::max(double(v.x)-.4,-v.x-back);
    if(out<.0001)return true;
    return out<=.0441 && std::abs(v.y)<.22 && v.z>.719 && v.z<1.043;
}
static void checkCouplers(){
    for(bool fine:{false,true}){
        Model fore,aft;
        knuckle(fore,0,1,fine);
        knuckle(aft,0,-1,fine);
        checkMesh(fore);
        checkMesh(aft);
        assert(fore.triangles()==aft.triangles());
        bool hasJaw=false,hasGuard=false;
        for(auto& [id,mesh]:fore.meshes){
            const auto& other=aft.meshes.at(id).vertices;
            assert(other.size()==mesh.vertices.size());
            for(auto v:mesh.vertices){
                if(v.x>.04 && v.y<-.061)hasJaw=true;
                if(v.y>.2 && v.x>-.014)hasGuard=true;
                if(v.x>-.0441){
                    // The two tongues overlap in x but not in y. Beyond
                    // the pin, the guard wraps around the other casting.
                    assert(v.y<-.002 || v.y>.157);
                }
                assert(v.x>-.6 && v.x<.045 && std::abs(v.y)<.22 && v.z>.719 && v.z<1.084);
            }
        }
        assert(hasJaw && hasGuard);
    }
}
