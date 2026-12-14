#pragma once
#include <string_view>

namespace rail {
struct Model;
struct Frame;
enum class Hall { Standard, Ironwork, Sloping, Branches, Cedar, Twin, Covered, Shelter };
Hall stationHall(std::string_view city);
void hallBay(Model&,const Frame&,Hall,int bay);
void platformEnd(Model&,const Frame&,int outward);
}
