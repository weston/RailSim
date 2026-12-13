#pragma once
#include "Design.h"
#include <algorithm>
#include <cmath>
namespace rail {
struct Stroke { int x0, y0, x1, y1; unsigned color; };
struct SketchPad {
    static constexpr int width=768, height=274;
    std::vector<Stroke> lines;
    Finish brush=Finish::Blue;
    int px=-1,py=0;
    void lift(){px=-1;}
    void clear(){lines.clear();lift();}
    void draw(int x,int y){
        if(x<0||x>=width||y<0||y>=height){lift();return;}
        if(px<0){px=x;py=y;}
        if(lines.size()<12000)lines.push_back({px,py,x,y,colors[int(brush)]});
        px=x;py=y;
    }
    Proposal read(Spec s)const{
        std::vector<uint32_t> image(width*height,0xffffff);
        for(auto line:lines){
            int dx=line.x1-line.x0,dy=line.y1-line.y0;
            int steps=std::max({1,std::abs(dx),std::abs(dy)});
            for(int i=0;i<=steps;i++){
                int x=line.x0+i*dx/steps,y=line.y0+i*dy/steps;
                for(int a=-3;a<=3;a++)for(int b=-3;b<=3;b++)
                    if(a*a+b*b<=10 && x+a>=0 && x+a<width && y+b>=0 && y+b<height)
                        image[(y+b)*width+x+a]=line.color;
            }
        }
        return LocalDesigner{}.sketch(image,width,height,s);
    }
};
}
