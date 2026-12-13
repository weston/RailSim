#pragma once
#include "Journey.h"
#include <map>
namespace rail {
enum Surface {
    Paint, Shell, Stripe, Glazing, Seal, Silver, Alloy, Iron, Rubber, Light, RedLight,
    Linen, Fabric, Carpet, Oak, Console, Display, Concrete, Gravel, Grass, Tile, Yellow, Rust,
    Roof, Zinc, Blue, Moss, Pine, Leaf, SunLeaf, Field, Water, Timber, Plaster, Shadow, Needles, Board, Count
};
struct PBR { const char* name; unsigned rgb; float metal,rough,alpha=1,glow=0; const char* map=""; };
PBR material(Surface id,Finish finish);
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
Model buildDoor();
Model buildAxle();
Model buildPointer();
inline V speedDial(Spec s){return {-s.nose()+.937,.22,2.736};}
inline double speedAngle(double mps){return (124.-248.*(mps*3.6/200.))*pi/180.;}
Model buildStation();
Model buildLandscape(int segment);
inline constexpr double axleX[]={-3.55,-5.85,-19.15,-21.45};
}
