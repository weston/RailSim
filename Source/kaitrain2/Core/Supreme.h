#pragma once
#include "Geometry.h"

namespace rail {
// Stationary base, moving cushion and tilting back of a J1 seat.
// All three share one local origin at the top of the seat pan.
using ComfortSeat=std::array<Model,3>;
ComfortSeat comfortSeat(bool green);
ComfortSeat seat200(bool green, bool sage=false);
Model fixed200Seat(bool green,bool sage=false);
void trim200(Model&,const RowPlan&,int car);
ComfortSeat seat300(bool green);
Model fixed300Seat(bool green);
void trim300(Model&,const RowPlan&,int car);
Model kiosk300();
ComfortSeat seat700(bool green);
ComfortSeat railStarChair(bool paired);
Model fixedRailStarChair(bool paired);
void privateRooms(Model&,const RowPlan&,Seating*);
void railStarVents(Model&,const RowPlan&,int car);
void interior700(Model&,const RowPlan&,int car);
Model booth700();
std::array<Frame,3> comfortFrames(bool green,double fraction);
Model fixedComfortSeat(bool green,bool c37=false);
Model kamomeSeat(int car);
void supremeSaloon(Model&,const Spec&,const RowPlan&,int car,Seating*,bool drawSeats);
}
