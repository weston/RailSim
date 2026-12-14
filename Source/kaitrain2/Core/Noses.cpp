#include "Geometry.h"
#include "CabDetail.h"
#include "Express.h"
#include <algorithm>

namespace rail {
// Original five-row light matrix. A short route name stays readable from the platform.
void destination(Model& m,const char* text,double x,double z,double cell,double y){
    static constexpr int glyphs[][5]={
        {2,5,7,5,5},{6,5,6,5,6},{3,4,4,4,3},{6,5,5,5,6},{7,4,6,4,7},{7,4,6,4,4},
        {3,4,5,5,3},{5,5,7,5,5},{7,2,2,2,7},{1,1,1,5,2},{5,5,6,5,5},{4,4,4,4,7},
        {5,7,7,5,5},{5,7,7,7,5},{2,5,5,5,2},{6,5,6,4,4},{2,5,5,7,3},{6,5,6,5,5},
        {3,4,2,1,6},{7,2,2,2,2},{5,5,5,5,7},{5,5,5,5,2},{5,5,7,7,5},{5,5,2,5,5},
        {5,5,2,2,2},{7,1,2,4,7}};
    int count=int(std::string_view(text).size());
    m.box(Seal,{x,y,z},{.046,cell*(count*4+3),cell*7.6});
    for(int i=0;i<count;i++)for(int row=0;row<5;row++)for(int col=0;col<3;col++)
        if(glyphs[text[i]-'A'][row] & (4>>col))
            m.box(Light,{x+.024,y+cell*(i*4+col-count*2+1),z+(2-row)*cell},{.004,cell*.76,cell*.76});
}
namespace {
// The return-facing driving trailer on steam excursions uses a timber
// coach body with brass lamps and a guarded end platform.
void heritage(Model& m,const Spec& s,bool rear){
    const express::Hull h(s);
    const express::Window pane{1.416,2.273,3.233,0.,0.,.092,.045};
    h.shell(m,pane,Body,Iron);
    h.visor(m,pane);
    h.pilot(m,.475,Iron,.474,.365,.175);
    for(int side:{-1,1}){
        double k=side;
        h.projector(m,k*1.169,1.789,.128,rear?RedLight:Light,.021,Stripe);
        for(double z:{1.329,2.134})h.line(m,Stripe,0,z,1.627*k,z,.018,.008);
        h.line(m,Stripe,.54*k,1.305,.54*k,3.35,.016,.029);
        for(int i=0;i<4;i++)h.line(m,Iron,.158*k,1.522+i*.091,.388*k,1.522+i*.091,.018,.026,2);
        V v=h.point(1.425*k,1.247,.085);
        m.tube(Stripe,v,v+V{0,0,.695},.022,8);
        for(double z:{1.247,1.942})m.tube(Stripe,h.point(1.425*k,z),h.point(1.425*k,z,.085),.024,8);
        h.line(m,Seal,.682*k,2.251,1.305*k,2.497,.021,.026);
        h.line(m,Rubber,1.304*k,2.349,1.295*k,3.019,.019,.034,5);
    }
    drawgear(m,s);
}
}
void buildNose(Model& m,const Spec& spec,bool rear,bool animatedWiper){
    if(spec.series==Series::E233 || spec.series==Series::E235)commuterFront(m,spec,rear);
    else if(spec.category()==Group::Local)localFront(m,spec,rear);
    else if(spec.locomotive() && !spec.steam())powerCab(m,spec,rear);
    else if(spec.series==Series::E259 || spec.series==Series::Sunrise)expressFront(m,spec,rear);
    else if(spec.scenic())buildPanorama(m,spec,rear);
    else if(spec.steam())heritage(m,spec,rear);
    else shinkansen(m,spec,rear);
    if(!animatedWiper)buildWiper(m,spec,-1);
}
}
