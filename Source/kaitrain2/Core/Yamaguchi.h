#pragma once
#include "Geometry.h"

namespace rail::yama {
// All five 35-4000 bodies are 20.8 m long. The last 25 cm of car
// 1 in the simulation is the coupler beyond the observation deck.
inline constexpr double span=20.8,half=1.4,floor=1.136,sill=1.973,head=2.936;
inline constexpr double balcony=1.603,pitch=1.7;
struct Plan {
    int no;
    bool green()const{return no==1;}
    bool wood()const{return no==5;}
    bool museum()const{return no==3;}
    bool generator()const{return no==2 || no==5;}
    double front()const{return wood()?balcony:0.;}
    double rear()const{return green()?span-balcony:span;}
    double start()const{return no==5?2.538:no==4?2.648:no==3?2.208:2.201;}
    int bays()const{return no==5?6:no==4?9:no==3?5:no==2?8:0;}
    double window(int j)const{return start()+(j+.5)*pitch;}
    Surface cloth()const{return wood()?MossFabric:green()?PlumWeave:IndigoWeave;}
};
inline constexpr double greenPitch=1.252,greenFirst=6.489,partition=15.028,booth=4.539;
inline constexpr double greenSeat(int row){return greenFirst+row*greenPitch;}
Model coach(const Spec&,int car,Seating*,Model* trucks,Doors*,bool separateInterior);
void trim(Model&,Plan,Seating*,bool separateInterior);
Model deckDoor();
void nameboard(Model&,bool tail);
void decorate(Model&,const Spec&,double height,bool helper);
void d51(Model&,const Spec&);
}
