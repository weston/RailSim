#pragma once
#include "Journey.h"
#include <map>
namespace rail {
enum Surface {
    Paint, Shell, Stripe, Glazing, Seal, Silver, Alloy, Iron, Rubber, Light, RedLight,
    Linen, Fabric, Carpet, Oak, Console, Display, Concrete, Gravel, Grass, Tile, Yellow, Rust,
    Roof, Zinc, Blue, Moss, Pine, Leaf, SunLeaf, Field, Water, Timber, Plaster, Shadow, Needles, Board, Body, Midori, Hinode, Count
};
struct PBR { const char* name; unsigned rgb; float metal,rough,alpha=1,glow=0; const char* map=""; };
PBR material(Surface id,const Spec& spec);
inline constexpr Surface livery[]={Paint,Stripe,Body,Fabric};
struct Vertex {float x,y,z,nx,ny,nz,u,v;};
struct Mesh { std::vector<Vertex> vertices; std::vector<uint32_t> indices; };
struct Model {
    std::map<Surface,Mesh> meshes;
    void quad(Surface,V a,V b,V c,V d);
    void smooth(Surface,V a,V b,V c,V d,V na,V nb,V nc,V nd);
    void box(Surface,V center,V size);
    void tube(Surface,V from,V to,double radius,int steps=10);
    void beam(Surface,V from,V to,double width,double depth);
    size_t triangles()const;
};
enum class Car { Lead, Coach, Tail };
Model buildCar(Spec,Car);
Model buildDoor(Spec spec);
void buildPanorama(Model&,const Spec&,bool rear);
void buildNose(Model& m, const Spec& spec, bool rear);
Model buildAxle();
Model buildPointer();
inline V speedDial(Spec s,bool rear=false){
    if(s.steam() && !rear)return {-s.nose()-.212,1.041,2.659};
    return {-(rear?s.rearNose():s.nose())+.937,.22*s.halfWidth()/1.65,2.736+s.cabRise()};
}
inline double speedAngle(double mps){return (124.-248.*(mps*3.6/200.))*pi/180.;}
Model buildRoadCar(bool van);
Model buildTraveller(bool luggage);
Model buildStation();
inline constexpr int lineSections=4;
Model buildServiceSection(int index,int section);
Model buildDistrict(int town,int level);
Model buildLandscape(int segment);
Model buildCorridor(const Corridor& path,int segment);
inline std::array<double,4> axles(const Spec& s){
    double offset=s.conventional()?3.15:4.7;
    return {-offset+1.15,-offset-1.15,offset+1.15-s.length(),offset-1.15-s.length()};
}
inline V doorPosition(const Spec& s,double fraction){
    return {s.door()-1.33*fraction,.103*std::min(fraction*7.,1.),0};
}
}
