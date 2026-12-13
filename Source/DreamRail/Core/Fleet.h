#pragma once
#include <array>
#include <string_view>

namespace rail {
// Persisted IDs. Add new entries at the end to keep previous saves readable.
enum class Series { E5, E6, E7, N700S, Doctor, Zero, Jet500, MaxE4, E235, E233, E259, KiHa40, Sunrise, Count };
enum class Finish { Jade, Blue, Ruby, Gold, Pearl, Violet, Graphite, Lime, Orange, Wine, Navy, Count };
inline constexpr std::array<const char*,11> names{"Jade","Blue","Ruby","Gold","Pearl","Violet","Graphite","Lime","Orange","Wine","Navy"};
inline constexpr std::array<unsigned,11> colors{0x079d99,0x126bcc,0xd81d40,0xffcf19,0xe5edf0,0x6944ad,0x293746,0x89c943,0xf05a21,0xa21e3a,0x163f80};
static_assert(colors.size()==int(Finish::Count) && names.size()==colors.size());

struct Profile {
    const char* code;
    const char* title;
    Finish finish;
    unsigned shell,trim,seats;
    int noseCm,cars,speed;
    double length,halfWidth,tonnes,forceKN,powerKW;
};
// Gameplay tuning for the short test line. These are original interpretations.
inline constexpr std::array<Profile,13> fleet{{
    {"E5",   "E5   Hayabusa",       Finish::Jade,   0xeff2ed,0xf24468,0x2b526d,1080,3,320,25,1.65,42,52,1550},
    {"E6",   "E6   Komachi",        Finish::Ruby,   0xe2e6eb,0x999da9,0x905455,1300,3,320,23,1.51,41,51,1480},
    {"E7",   "E7   Kagayaki",       Finish::Blue,   0xf6f3e9,0xc68252,0x374572,925,4,260,25,1.65,44,55,1470},
    {"N700S","N700S   Nozomi",      Finish::Pearl,  0xf5f6ff,0x163480,0x275992,1100,4,300,25,1.65,41,54,1580},
    {"923",  "923   Doctor Yellow", Finish::Gold,   0xffce0f,0x172d66,0x484b52,950,3,270,25,1.65,45,49,1350},
    {"0",    "0 Series   Hikari",   Finish::Navy,   0xf1eedd,0x205d98,0x805641,515,4,210,25,1.65,54,38,740},
    {"500",  "500 Series   Kodama", Finish::Navy,   0xc8d0d9,0x536686,0x4b5374,1450,4,300,25,1.61,43,51,1560},
    {"E4",   "E4   Max",            Finish::Navy,   0xeeeeda,0xef6b9c,0x625388,1150,3,240,25,1.65,54,47,1160},
    {"E235", "E235   Yamanote",     Finish::Lime,   0xbcc3c5,0x385035,0x5d945c,240,4,120,20,1.48,32,40,690},
    {"E233", "E233   Chuo",         Finish::Orange, 0xc3cbcd,0xffb92b,0x315575,270,4,120,20,1.48,34,39,720},
    {"E259", "E259   Narita",       Finish::Ruby,   0xf3f2eb,0x18212b,0x69363e,365,3,130,20,1.48,39,35,760},
    {"KiHa40","KiHa 40   Local",    Finish::Orange, 0xe94e1a,0xf6dcc2,0x416581,235,2,95,21,1.47,39,23,300},
    {"285",  "285   Sunrise",       Finish::Wine,   0xf2d9ae,0xb58955,0x8c593f,345,3,130,21,1.49,43,33,680}
}};
static_assert(fleet.size()==int(Series::Count));
inline constexpr int fleetSize=int(fleet.size());
inline constexpr bool known(Series series){return int(series)>=0 && series<Series::Count;}
inline constexpr const Profile& profile(Series series){return fleet[known(series)?int(series):0];}
struct Spec {
    int version=2;
    Finish paint=Finish::Jade;
    int noseCm=1080, cars=3, speedKmh=320;
    Series series=Series::E5;
    const Profile& type()const{return profile(series);}
    bool conventional()const{return series>=Series::E235;}
    bool commuter()const{return series==Series::E235 || series==Series::E233;}
    bool splitLevel()const{return series==Series::MaxE4 || series==Series::Sunrise;}
    int minNose()const{return conventional()?220:series==Series::Zero?435:600;}
    int maxNose()const{return conventional()?420:series==Series::Zero?750:1450;}
    double nose()const{return noseCm*.01;}
    double door()const{return -nose()-1.6;}
    double cabRise()const{return series==Series::Sunrise?.53:series==Series::E259?.36:0.;}
    double halfWidth()const{return type().halfWidth;}
    double length()const{return type().length;}
    bool operator==(const Spec&)const=default;
};
inline Spec preset(Series id){
    auto& p=profile(id);
    return {2,p.finish,p.noseCm,p.cars,p.speed,id};
}
}
