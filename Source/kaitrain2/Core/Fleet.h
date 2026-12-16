#pragma once
#include <algorithm>
#include <array>
#include <string_view>

namespace rail {
inline constexpr double lseGate(int car){
    if(car==0 || car==10)return 5.838;
    if(car==2)return 3.281;
    if(car==8)return 8.617;
    return car<5?.539:11.561;
}
// Persisted IDs. Add new entries at the end to keep previous saves readable.
enum class Series { E5, E6, E7, N700S, Doctor, Zero, Jet500, MaxE4, E235, E233, E259, KiHa40, Sunrise,
    Bullet100, Bullet200, Bullet700, Bullet800, E8, E3, E2,
    D51, C62, C11, C57, C58, Mogul, Consolidation,
    JNR103, JNR201, JR205, Ginza, Osaka,
    Rapit, GSE, VSE, Hinotori, Shimakaze, Spacia, Laview, Skyliner, Saphir,
    SevenStars, ShikiShima, Mizukaze, EF210, EH500, DD51, M250, Bullet300, MaxE1, E956, Nozomi500, H5,
    Kamome, Chuo, Gunma, Loop323, LSE, E926, GinzaRetro, Annaka, Yamaguchi, Ginga, Hitoyoshi, RailStar, Tsubasa400, Paleo, MaxTwin, E353, WhiteSonic, Count };
enum class Finish { Jade, Blue, Ruby, Gold, Pearl, Violet, Graphite, Lime, Orange, Wine, Navy, Count };
inline constexpr std::array<const char*,11> names{"Jade","Blue","Ruby","Gold","Pearl","Violet","Graphite","Lime","Orange","Wine","Navy"};
inline constexpr std::array<unsigned,11> colors{0x079d99,0x126bcc,0xd81d40,0xffcf19,0xe5edf0,0x6944ad,0x293746,0x89c943,0xf05a21,0xa21e3a,0x163f80};
static_assert(colors.size()==int(Finish::Count) && names.size()==colors.size());

enum class Group { Bullet, Steam, Local, Express, Luxury, Freight, Count };
inline constexpr std::array<const char*,int(Group::Count)> groups{
    "Shinkansen","Steam","City & local","Express","Luxury","Freight"};
inline constexpr Group group(Series id){
    if(id<=Series::MaxE4 || (id>=Series::Bullet100 && id<=Series::E2) ||
       id==Series::Bullet300 || id==Series::MaxE1 || id==Series::E956 || id==Series::Nozomi500 ||
       id==Series::Tsubasa400 || id==Series::RailStar || id==Series::H5 || id==Series::Kamome || id==Series::E926 ||
       id==Series::MaxTwin)return Group::Bullet;
    if(id==Series::Paleo || id==Series::Gunma || id==Series::Yamaguchi || id==Series::Ginga || id==Series::Hitoyoshi || (id>=Series::D51 && id<=Series::Consolidation))return Group::Steam;
    if(id==Series::WhiteSonic || id==Series::E259 || id==Series::E353 || id==Series::LSE || (id>=Series::Rapit && id<=Series::Saphir))return Group::Express;
    if(id==Series::Sunrise || (id>=Series::SevenStars && id<=Series::Mizukaze))return Group::Luxury;
    if(id==Series::Annaka || (id>=Series::EF210 && id<=Series::M250))return Group::Freight;
    return Group::Local;
}
struct Profile {
    const char* code;
    const char* title;
    Finish finish;
    unsigned shell,trim,seats;
    int noseCm,cars,speed;
    double length,halfWidth,tonnes,forceKN,powerKW;
};
// Gameplay tuning for the short test line. These are original interpretations.
inline constexpr std::array<Profile,int(Series::Count)> fleet{{
    {"E5",   "E5   Hayabusa",       Finish::Jade,   0xeff2ed,0xf24468,0x2b526d,1080,3,320,25,1.65,42,52,1550},
    {"E6",   "E6   Komachi",        Finish::Ruby,   0xe2e6eb,0x999da9,0x905455,1300,3,320,23,1.51,41,51,1480},
    {"E7",   "E7   Kagayaki",       Finish::Blue,   0xf6f3e9,0xc68252,0x374572,910,4,275,25,1.65,44,55,1470},
    {"N700S","N700S   Nozomi",      Finish::Pearl,  0xf5f6ff,0x163480,0x275992,1100,4,300,25,1.68,41,54,1580},
    {"923",  "923   Doctor Yellow", Finish::Gold,   0xffce0f,0x172d66,0x484b52,950,3,270,25,1.65,45,49,1350},
    {"0",    "0 Series   Hikari",   Finish::Navy,   0xf1eedd,0x205d98,0x805641,515,4,210,25,1.65,54,38,740},
    {"500",  "500 Series   Kodama", Finish::Navy,   0xc8d0d9,0x536686,0x4b5374,1450,4,285,25,1.61,43,51,1560},
    {"E4",   "E4   Max",            Finish::Navy,   0xeeeeda,0xef6b9c,0x625388,1150,3,240,25,1.65,54,47,1160},
    {"E235", "E235   Yamanote",     Finish::Lime,   0xbcc3c5,0x385035,0x5d945c,240,4,120,20,1.48,32,40,690},
    {"E233", "E233   Shonan",       Finish::Orange, 0xc3cbcd,0x18723e,0x315575,270,4,120,20,1.48,34,39,720},
    {"E259", "E259   Narita",       Finish::Ruby,   0xf3f2eb,0x18212b,0x69363e,365,3,130,20,1.48,39,35,760},
    {"KiHa40","KiHa 40   Local",    Finish::Orange, 0xe94e1a,0xf6dcc2,0x416581,235,2,95,21,1.47,39,23,300},
    {"285",  "285   Sunrise",       Finish::Wine,   0xf2d9ae,0xb58955,0x8c593f,345,3,130,21,1.49,43,33,680},
    {"100", "100 Series",          Finish::Blue,    0xf5f3e9,0x164585,0x745243,685,4,230,25,1.65,52,41,850},
    {"200", "200 Series",          Finish::Jade,    0xf1eddb,0x268163,0x406455,556,3,240,25,1.65,55,43,920},
    {"700", "700 Series",          Finish::Pearl,   0xf7f8f8,0x154380,0x525d90,940,4,285,25,1.65,43,49,1190},
    {"800", "800   Tsubame",       Finish::Pearl,   0xfdfbf5,0x9c202c,0x9a5832,950,3,260,25,1.65,45,52,1360},
    {"E8",  "E8   Tsubasa",        Finish::Violet,  0xf5f6f4,0xf59921,0x826448,900,3,300,23,1.48,40,53,1440},
    {"E3",  "E3   Tsubasa",        Finish::Violet,  0xf9f9f6,0xf69923,0x6b618d,600,3,275,23,1.48,42,48,1110},
    {"E2",  "E2   Yamabiko",       Finish::Blue,    0xf2f3f6,0xd63778,0x565689,872,4,275,25,1.65,46,50,1320},
    {"D51", "D51 1   Degoichi",      Finish::Graphite,0x392f2d,0xb08648,0x6d3035,1020,4,85,21,1.45,63,40,465},
    {"C62", "C62 2   Tsubame",        Finish::Graphite,0x293c54,0xd0ab65,0x31516d,1150,4,110,22,1.47,66,41,565},
    {"C11", "C11 171   Winter",          Finish::Graphite,0x5c3932,0xcbab6c,0x804541,812,3,75,12.75,1.42,51,32,320},
    {"C57", "C57   Lady",          Finish::Graphite,0x63353b,0xb99860,0x783d41,1074,3,100,21,1.43,55,36,495},
    {"C58", "C58 1   Prairie",     Finish::Graphite,0x501227,0xe7bb64,0x653114,923,3,85,18.275,1.44,49,34,396},
    {"8620","8620   8630 Kyoto",        Finish::Graphite,0x51372b,0xbf9652,0x80543e,866,3,95,18,1.39,48,29,320},
    {"9600","9600   Kyoto 9633",   Finish::Graphite,0x462a29,0xcdad7b,0x1b3983,948,3,65,19,1.41,53,38,345},
    {"103", "JNR   103",           Finish::Lime,    0x87ac40,0xa7b78f,0x346352,229,4,100,20,1.42,38,32,490},
    {"201", "JNR   201",           Finish::Orange,  0xed6b1f,0x343940,0x893934,251,4,100,20,1.43,39,35,600},
    {"205", "JR   205",            Finish::Lime,    0xc6cbcb,0x315545,0x408572,268,4,100,20,1.44,34,37,615},
    {"G1000","1000   Ginza",       Finish::Gold,    0xf3bd19,0x8b4d32,0x9b4525,241,3,65,16,1.30,27,35,570},
    {"OM400","400   Osaka",        Finish::Lime,    0xc2cbcb,0x517323,0x47775b,320,4,95,19,1.45,32,39,665},
    {"Rapit", "50000   Rapi:t",    Finish::Navy,    0x243b72,0xadb9c5,0x893b35,489,3,120,21,1.425,41,36,760},
    {"GSE",  "70000   GSE",        Finish::Ruby,    0xb02924,0xe59248,0x98413d,620,4,110,21,1.439,38,38,840},
    {"VSE",  "50000   VSE",        Finish::Pearl,   0xf3f0e9,0xe55835,0xb95b32,560,4,110,19,1.40,35,39,780},
    {"K80000","80000   Hinotori",  Finish::Wine,    0x781324,0xc29649,0x763030,518,3,130,21,1.40,43,40,845},
    {"K50000","50000   Shimakaze", Finish::Blue,    0xefefea,0xc39b57,0x8c6850,512,4,130,21,1.40,44,36,850},
    {"N100", "N100   Spacia X",    Finish::Pearl,   0xf2eee6,0xb6ab98,0x746049,447,3,120,20,1.415,38.65,38,800},
    {"001",  "001   Laview",       Finish::Pearl,   0xb0b6bb,0x636c70,0xf4bc33,316,4,105,20,1.42,35.4,37,340},
    {"AE",   "AE   Skyliner",      Finish::Navy,    0xf4f2ec,0x233b65,0x334f83,575,4,160,20,1.40,41,41,1000},
    {"E261", "E261   Saphir",      Finish::Navy,    0xced5db,0x46a6bd,0x8c5735,408,3,120,21,1.473,39.125,35,745},
    {"Stars","Seven Stars",        Finish::Wine,    0x402224,0xd4ad58,0x8a4d35,303,4,100,21,1.46,52,35,575},
    {"E001", "Shiki-shima",        Finish::Gold,    0xc8ba97,0x736947,0x795342,531,4,110,21,1.45,50,35,630},
    {"87",   "Mizukaze",           Finish::Jade,    0x184a3d,0xd3b16b,0x8f4b33,492,4,110,21,1.44,49,33,550},
    {"EF210","EF210   Momotaro",   Finish::Blue,    0x737d89,0xf3ede0,0x364865,282,4,110,20,1.44,62,54,1120},
    {"EH500","EH500   Kintaro",    Finish::Ruby,    0x656875,0xeddcd3,0x733237,262,4,110,23,1.46,71,62,1290},
    {"DD51", "DD51   Diesel",      Finish::Orange,  0x767b7c,0xf1efe5,0x544539,728,3,95,19,1.43,60,46,600},
    {"M250", "M250   Rail Cargo",  Finish::Blue,    0xb6c3ce,0xf1f5fa,0x2d5776,375,4,130,21,1.45,54,49,870},
    {"300",  "300 Series Nozomi",  Finish::Pearl,   0xeaecec,0x143b7f,0x755047,666,4,270,25,1.65,44,44,1060},
    {"E1",   "E1 Max",             Finish::Blue,    0xe1e6e6,0x13bba8,0x534768,759,4,240,25,1.65,57,48,1040},
    {"E956", "E956   ALFA-X",      Finish::Pearl,   0x153858,0x21e4be,0x23505e,1600,4,360,26.25,1.65,44,61,1900},
    {"500W", "500 Series   Nozomi",Finish::Navy,    0xd1d8e2,0x566893,0x674974,1450,4,300,25,1.61,43,51,1824},
    {"H5",   "H5   Hayabusa",      Finish::Jade,    0xe2e5ef,0x993cc3,0x524a4d,1080,3,320,25,1.65,42,52,1550},
    {"Kamome","N700S-8000   Kamome",Finish::Pearl,  0xb51525,0xad1224,0x8c722c,768,3,260,25,1.68,41,55,1600},
    {"Chuo","E233-0   Chuo Rapid",  Finish::Orange, 0xc4cbd0,0xfb7316,0xa74538,270,4,120,20,1.48,34,40,735},
    {"Gunma","D51 498   SL Gunma",   Finish::Graphite,0x114b98,0xc99450,0x1a4d82,1020,4,85,20.75,1.472,63,40,465},
    {"323","323 Series   Osaka Loop",Finish::Orange, 0xc0c5c9,0xff5a21,0x304346,230,4,100,19.5,1.475,37,41,680},
    {"LSE",  "7000   LSE",          Finish::Orange, 0xaaa9a0,0xfff4d9,0x465779,422,4,110,18,1.45,24.31,17,204},
    {"E926", "E926   East i",       Finish::Ruby, 0xf6f6f5,0xb30423,0x246a52,613,3,275,22.725,1.4725,275./6,32,1000},
    {"G1140","Ginza   Retro",       Finish::Gold, 0xffc122,0xa1392d,0x23684d,241,3,65,16,1.275,164.5/6,35,570},
    {"Annaka","EH500-21   Annaka",  Finish::Ruby, 0x676877,0xf6f1e9,0x90423d,262,4,95,23,1.46,70,62,1290},
    {"Yama","D51 200   Yamaguchi", Finish::Graphite,0x422f30,0xd6ad63,0x853d37,1028,4,85,19.73,1.468,60,39,465},
    {"Ginga","C58 239   SL Ginga",Finish::Graphite,0x224c91,0xd8ad57,0xc43625,923,3,85,18.275,1.468,49,36,396},
    {"Hito","58654   SL Hitoyoshi",Finish::Graphite,0x242328,0xeac27c,0xa23132,866,3,85,18,1.39,48,34,312},
    {"RailStar","700   Hikari Rail Star",Finish::Pearl,0xc7c9cc,0xf5ad28,0x3a435f,940,4,285,25,1.69,349./8,33,825},
    {"400L","400 Series   Tsubasa",Finish::Graphite,0xb5c0cb,0x15ba87,0xb05273,600,3,240,22.8,1.4736,45,36,720},
    {"Paleo","C58 363   Paleo Express",Finish::Graphite,0x742331,0xf6d59d,0xb83166,923,3,85,18.275,1.472,49,36,396},
    {"Max16","E4   Max Toki + Tanigawa",Finish::Navy,0xeeeeda,0xffc534,0x625388,1150,3,240,25,1.65,54,47,1160},
    {"E353","E353   Azusa",Finish::Violet,0xf0f1f1,0x282c39,0x7898b1,353,3,130,20,1.46,37.6,21.5,2800./9},
    {"885","885 White Sonic",Finish::Blue,0xf5f5f5,0x172537,0x392724,415,3,130,20,1.455,228.4/6,24.,380.}
}};
static_assert(fleet.size()==int(Series::Count));
inline constexpr int fleetSize=int(fleet.size());
inline constexpr bool known(Series series){return int(series)>=0 && series<Series::Count;}
inline constexpr const Profile& profile(Series series){return fleet[known(series)?int(series):0];}
// Each E4 drawbar face sits 20 cm behind the closed nose tip. Keep
// this distance common to track placement and the opening animation.
inline constexpr double maxRecess=.2;
struct Spec {
    int version=2;
    Finish paint=Finish::Jade;
    int noseCm=1080, cars=3, speedKmh=320;
    Series series=Series::E5;
    const Profile& type()const{return profile(series);}
    // Variants share a shell while retaining their own fittings, colours and save ID.
    Series bodySeries()const{
        if(series==Series::MaxTwin)return Series::MaxE4;
        if(series==Series::RailStar)return Series::Bullet700;
        if(series==Series::Nozomi500)return Series::Jet500;
        if(series==Series::H5)return Series::E5;
        if(series==Series::Kamome)return Series::N700S;
        if(series==Series::Chuo)return Series::E233;
        if(series==Series::Gunma || series==Series::Yamaguchi)return Series::D51;
        if(series==Series::Hitoyoshi)return Series::Mogul;
        if(series==Series::Ginga || series==Series::Paleo)return Series::C58;
        if(series==Series::GinzaRetro)return Series::Ginza;
        if(series==Series::Annaka)return Series::EH500;
        return series;
    }
    Group category()const{return group(series);}
    bool conventional()const{return category()!=Group::Bullet;}
    bool commuter()const{return category()==Group::Local && series!=Series::KiHa40;}
    bool yate70()const{return series==Series::JNR103 && cars==10;}
    bool t101()const{return series==Series::JNR201 && cars==10;}
    bool yate25()const{return series==Series::JR205 && cars==11;}
    bool sixDoor(int car)const{return yate25() && car==9;}
    bool jnrLocal()const{return yate70() || t101() || yate25();}
    bool localMotor(int car)const{
        // Two motor cars per block, with a trailer between blocks.
        return jnrLocal() && car>0 && car<9 && car%3!=0;
    }
    bool osakaLoop()const{return series==Series::Loop323;}
    bool suburban()const{return osakaLoop() || bodySeries()==Series::E233 || series==Series::E235;}
    // The production 2000 pair has a short crew compartment and another
    // cab at the gangway. Workshop saves start at 2.20 m.
    bool kihaPair()const{return series==Series::KiHa40 && cars==2 && noseCm<220;}
    bool osaka400()const{return series==Series::Osaka && cars==6;}
    bool metroSet()const{return metro() && cars==6;}
    bool ginzaRetro()const{return series==Series::GinzaRetro;}
    bool metro()const{return bodySeries()==Series::Ginza || series==Series::Osaka;}
    bool ginzaSet()const{return bodySeries()==Series::Ginza && cars==6;}
    bool steam()const{return category()==Group::Steam;}
    bool freight()const{return category()==Group::Freight;}
    bool railCargo()const{return series==Series::M250 && cars==16;}
    bool momotaro()const{return series==Series::EF210 && cars==13;}
    bool aichi()const{return series==Series::DD51 && cars==13;}
    bool kintaro()const{return bodySeries()==Series::EH500 && cars==14;}
    bool annaka()const{return kintaro() && series==Series::Annaka;}
    bool hauledGoods()const{return momotaro() || kintaro() || aichi();}
    bool koki()const{return momotaro() || (kintaro() && !annaka());}
    int firstWagon()const{return kintaro()?2:1;}
    bool parcelMotor(int car)const{return railCargo() && (car<2 || car>=14);}
    // The full M250 has four powered vehicles. Ten more trailers
    // change the empty weight and load without adding traction motors.
    double tareTonnes()const{
        // Running mass of the engine and its coaches, before boarding.
        if(maxSet())return maxPair()?856.:e1()?692.5:428.;
        if(k47())return 60.5+4*58.+3*56.5+57.5+62.5;
        if(j21())return 637.;
        if(railStar())return 349.;
        if(umekoji())return 83.33+2.*30.;
        if(kyuroku())return 94.85+32.7+33.2;
        if(azusa())return 338.4;
        if(imperial())return 100.2+38.8+38.4+44.+38.1+51.6;
        if(degoichi())return 123.5+34.2+3.*33.7+36.3+35.5;
        if(swallow())return 145.17+34.5+5.*33.2+5.*35.1+39.2+44.3;
        if(hitoyoshi())return 83.33+3.*34.;
        if(ginga())return 100.2+42.1+33.3+32.5+38.7;
        if(paleo())return 100.2+2*36.1+2*29.9;
        if(shitsugen())return 66.05+2*40.+2*33.+37.;
        if(tandem())return 125.8+115.5+5*36.5;
        if(aichi())return 81.+12*17.2;
        if(annaka())return 134.4+12*16.;
        if(kintaro())return 134.4+12*(18.6+2*3.7);
        // Use a 1.95 t container tare for the mixed 12-foot load.
        if(momotaro())return 100.8+12*(18.6+5*1.95);
        return railCargo()?4*38.5+12*21.:type().tonnes*cars+8.;
    }
    double installedKW()const{
        if(azusa())return 20.*140.;
        if(maxSet())return maxPair()?13440.:e1()?9840.:6720.;
        if(j21())return 40*300.;
        if(c37())return 48*275.;
        // KiHa 142 carries two engines. KiHa 143 adds a third at the tail.
        if(umekoji())return 810.;
        if(kyuroku())return 724.;
        if(degoichi())return 1100.;
        if(swallow())return 1610.;
        if(hitoyoshi())return 895.;
        if(ginga())return 1010.+2*220.+331.;
        if(paleo() || imperial())return 1010.;
        if(shitsugen())return 960.;
        if(tandem())return 1880.;
        if(aichi())return 2*809.;
        if(kintaro())return 4000.;
        if(momotaro())return 6*565.;
        return railCargo()?16*220.:type().powerKW*cars;
    }
    bool powerDesk()const{return series==Series::EF210 || bodySeries()==Series::EH500 ||
                                 series==Series::M250 || series==Series::SevenStars;}
    bool expressDesk()const{return category()==Group::Express ||
                                   (category()==Group::Luxury && series!=Series::SevenStars);}
    bool loft()const{return series==Series::GSE || series==Series::VSE || series==Series::LSE;}
    bool olderDesk()const{return series==Series::JNR103 || series==Series::JNR201 ||
                                 series==Series::JR205 || series==Series::KiHa40 || series==Series::DD51;}
    bool twinLevers()const{return !conventional() || osakaLoop() || olderDesk() || (powerDesk() && series!=Series::M250) ||
                                 series==Series::Rapit || series==Series::Sunrise ||
                                 series==Series::Hinotori || series==Series::Shimakaze;}
    bool rotaryHandle(int index)const{
        if(!conventional())return index==1;
        return olderDesk() && (index==0?series!=Series::JR205:series!=Series::DD51);
    }
    bool locomotive()const{return steam() || freight() || series==Series::SevenStars;}
    bool maxSeries()const{return series==Series::MaxE4 || series==Series::MaxE1 || series==Series::MaxTwin;}
    bool maxPair()const{return series==Series::MaxTwin && cars==16 && noseCm==1150;}
    int maxIndex(int i)const{return maxPair()?i%8:i;}
    bool e1()const{return series==Series::MaxE1;}
    bool maxSet()const{return maxPair() || (e1() && cars==12 && noseCm==940) ||
                               (series==Series::MaxE4 && cars==8 && noseCm==1150);}
    bool splitLevel()const{return maxSeries() || series==Series::Sunrise || series==Series::Bullet100;}
    bool fiveAcross()const{return bodySeries()==Series::N700S || series==Series::Bullet300 || bodySeries()==Series::Bullet700;}
    bool classic()const{return series==Series::Zero || series==Series::Bullet200;}
    bool scenic()const{return series==Series::WhiteSonic || series==Series::E353 || (series>=Series::Rapit && series<=Series::Mizukaze && !locomotive()) || series==Series::LSE;}
    int minNose()const{
        if(aichi())return 848;
        if(kintaro())return 225;
        if(momotaro())return 239;
        if(railCargo())return 249;
        if(kihaPair())return 204;
        if(osaka400())return 203;
        if(ginzaSet())return 213;
        if(jnrLocal())return 220;
        if(nanatsu())return 250;
        if(mizukaze())return 305;
        if(shiki())return 229;
        if(saphir())return 258;
        if(spacia())return 295;
        if(laview())return 220;
        if(series==Series::E926)return 598;
        if(skyliner())return 338;
        if(series==Series::WhiteSonic)return 380;
        if(azusa())return 250;
        if(narita())return 241;
        if(hinotori())return 366;
        if(shima())return 290;
        if(lse())return 471;
        if(vse())return 549;
        if(gse())return 463;
        if(kansai())return 307;
        if(series==Series::E956)return 1450;
        if(steam() || series==Series::DD51)return type().noseCm-60;
        return scenic()?250:conventional()?220:classic()?435:600;
    }
    int maxNose()const{
        if(aichi())return 894;
        if(kintaro())return 250;
        if(momotaro())return 265;
        if(railCargo())return 282;
        if(kihaPair())return 215;
        if(osaka400())return 218;
        if(ginzaSet())return 233;
        if(jnrLocal())return 239;
        if(nanatsu())return 287;
        if(mizukaze())return 333;
        if(shiki())return 254;
        if(saphir())return 296;
        if(spacia())return 320;
        if(laview())return 240;
        if(series==Series::E926)return 640;
        if(skyliner())return 365;
        if(series==Series::WhiteSonic)return 421;
        if(azusa())return 281;
        if(narita())return 271;
        if(hinotori())return 396;
        if(shima())return 323;
        if(lse())return 489;
        if(vse())return 579;
        if(gse())return 491;
        if(kansai())return 364;
        if(series==Series::E956)return 1750;
        if(osakaLoop() || seto())return 260;
        if(steam() || series==Series::DD51)return type().noseCm+60;
        return scenic()?700:conventional()?420:classic()?750:1450;
    }
    double nose()const{return noseCm*.01;}
    // Position the seat and console together under the windscreen. Long
    // fairings have room for the driver ahead of the cylindrical saloon.
    double deskAdvance(bool rear=false)const{
        // The Hayabusa's canopy sits well ahead of its crew door, on
        // top of the long spine. Keep the instrument desk under the glass.
        if(bodySeries()==Series::E5)return nose()*.286;
        if(kihaPair())return .211;
        // Leave a recess behind the cab for car 8's children's desk.
        if(kodama() && rear)return 1.594;
        if(conventional() || classic() || series==Series::Bullet100)return 0.;
        return std::clamp((nose()-6.75)*.112,-.1,.574);
    }
    // U001 has a crew hatch behind the cab. Passengers board by the gangway.
    bool tsubame()const{return series==Series::Bullet800 && cars==6;}
    bool railStar()const{return series==Series::RailStar && cars==8;}
    bool k47()const{return series==Series::Bullet200 && cars==10;}
    bool j21()const{return series==Series::Bullet300 && cars==16;}
    bool c37()const{return series==Series::Bullet700 && cars==16;}
    bool supreme()const{return series==Series::N700S && cars==16;}
    // C37 and J1 carry the same 16-car seat count and door order.
    bool tokaidoSeats()const{return supreme() || c37() || j21();}
    bool comfortSeries()const{return tokaidoSeats() || railStar() || k47();}
    bool kamome()const{return series==Series::Kamome && cars==6;}
    bool hayabusa()const{return bodySeries()==Series::E5 && cars==10;}
    bool kodama()const{return series==Series::Jet500 && cars==8;}
    bool nozomi500()const{return series==Series::Nozomi500 && cars==16;}
    bool set500()const{return kodama() || nozomi500();}
    bool seto()const{return series==Series::Sunrise && cars==7;}
    bool gse()const{return series==Series::GSE && cars==7;}
    bool vse()const{return series==Series::VSE && cars==10;}
    bool lse()const{return series==Series::LSE && cars==11;}
    bool articulated()const{return vse() || lse();}
    bool kansai()const{return series==Series::Rapit && cars==6;}
    bool shima()const{return series==Series::Shimakaze && cars==6;}
    bool hinotori()const{return series==Series::Hinotori && cars==8;}
    bool kintetsu()const{return shima() || hinotori();}
    bool sonic()const{return series==Series::WhiteSonic && cars==6;}
    bool azusa()const{return series==Series::E353 && cars==9;}
    bool narita()const{return series==Series::E259 && cars==6;}
    bool skyliner()const{return series==Series::Skyliner && cars==8;}
    bool laview()const{return series==Series::Laview && cars==8;}
    bool nanatsu()const{return series==Series::SevenStars && cars==8;}
    bool mizukaze()const{return series==Series::Mizukaze && cars==10 && noseCm<400;}
    bool shiki()const{return series==Series::ShikiShima && cars==10 && noseCm<300;}
    bool saphir()const{return series==Series::Saphir && cars==8;}
    bool spacia()const{return series==Series::Spacia && cars==6;}
    // Each coach has its own floor plan, boarding position and equipment.
    bool fittedExpress()const{return kansai() || gse() || articulated() || kintetsu() ||
                                    sonic() || azusa() || narita() || skyliner() || laview() || spacia() || saphir() || shiki() || mizukaze();}
    bool shitsugen()const{return series==Series::C11 && cars==6;}
    bool ginga()const{return series==Series::Ginga && cars==5;}
    // The short boiler of 58654 with its three-axle tender is exclusive to the service formation.
    bool hitoyoshi()const{return series==Series::Hitoyoshi && cars==4 && noseCm==800;}
    bool swallow()const{return series==Series::C62 && cars==14;}
    // The short boiler distinguishes the two museum coaches from old saved drafts.
    bool umekoji()const{return series==Series::Mogul && cars==3 && noseCm==800;}
    bool kyuroku()const{return series==Series::Consolidation && cars==3 && noseCm==846;}
    bool imperial()const{return series==Series::C58 && cars==6;}
    bool sixAxleCoach(int car)const{return (swallow() && car==13) || (imperial() && (car==1 || car==5));}
    bool degoichi()const{return series==Series::D51 && cars==7;}
    bool parcels(int car)const{return degoichi() && car==1;}
    bool vintageCoaches()const{return kyuroku() || degoichi();}
    bool heritage()const{return vintageCoaches() || imperial() || umekoji() || swallow() || hitoyoshi() || yamaguchi() || shitsugen() || ginga();}
    bool tandem()const{return series==Series::Yamaguchi && cars==7;}
    bool helper(int car)const{return tandem() && car==1;}
    bool yamaguchi()const{return (series==Series::C57 && cars==6) || tandem();}
    // D51 200 leads the return working. Car 1 is beside the C57's
    // tender and the raised roof of car 5 is at the rear.
    int number35(int car)const{
        if(!yamaguchi() || car<cars-5 || car>=cars)return 0;
        return tandem()?car-1:cars-car;
    }
    bool takasaki()const{return series==Series::Gunma && cars==7;}
    bool paleo()const{return series==Series::Paleo && cars==5;}
    bool series12()const{return takasaki() || paleo();}
    bool l3()const{return series==Series::Tsubasa400 && cars==7;}
    bool mini()const{return cars==7 && (series==Series::Tsubasa400 || series==Series::E3 || series==Series::E6 || series==Series::E8);}
    bool eastI()const{return series==Series::E926 && cars==6;}
    bool rearBoarding()const{return tsubame() || set500() || (mini() && series!=Series::E8);}
    // The Seto's single passenger entrance is well behind the raised cab.
    double door()const{
        if(aichi())return -10.064;
        if(kintaro())return -2.652;
        if(momotaro())return -3.103;
        if(railCargo())return -3.394;
        if(kihaPair())return -2.718;
        if(osaka400())return -2.894;
        if(ginzaSet())return -3.055;
        if(jnrLocal())return -3.098;
        if(mizukaze())return -4.531;
        if(shiki())return -2.081; // The driver's hatch. Passengers enter in car 5.
        if(saphir())return -20.256;
        if(spacia())return -18.544;
        if(laview())return -17.232;
        if(eastI())return -nose()-.502;
        if(skyliner())return -5.97;
        if(sonic())return -12.595;
        if(azusa())return -3.563;
        if(narita())return -3.782;
        if(hinotori())return -length()+3.532;
        if(shima())return -length()+2.854;
        if(lse())return -lseGate(0);
        if(vse())return -7.384;
        if(gse())return -length()+2.103;
        if(kansai())return -length()+1.271;
        if(seto())return -length()+2.602;
        if(l3())return -length()+4.167;
        if(mini() && series==Series::E3)return -length()+4.338;
        return rearBoarding()?-length()+1.48:-nose()-1.6;
    }
    double cabRise()const{
        if(mizukaze())return .585;
        if(shiki())return -.062;
        if(saphir())return -.089;
        if(spacia())return -.216;
        if(laview())return -.253;
        if(skyliner())return -.386;
        if(series==Series::WhiteSonic)return -.263;
        if(azusa())return .486;
        if(narita())return .447;
        if(kintetsu())return -.186;
        if(lse())return .548;
        if(vse())return .601;
        if(gse())return .672;
        if(kansai())return .016;
        if(seto())return .28;
        if(series==Series::MaxE1)return .467;
        if(loft())return .71;
        if(series==Series::Sunrise || series==Series::Mizukaze)return .53;
        if(series==Series::E353 || series==Series::E259 || series==Series::Shimakaze || series==Series::Saphir)return .36;
        if(series==Series::DD51 || series==Series::Hinotori || series==Series::Rapit || series==Series::ShikiShima)return .23;
        return 0.;
    }
    // Locomotive-hauled sets have a short driving trailer. The M250 has
    // a matching powered cab at both ends, including on the shuttle.
    int rearNoseCm()const{
        if(series==Series::E956)return 2200;
        return locomotive() && series!=Series::M250?260:noseCm;
    }
    double rearNose()const{return rearNoseCm()*.01;}
    double roof()const{
        if(k47())return 4.;
        if(aichi())return 3.8;
        if(kintaro())return 3.711;
        if(momotaro())return 3.98;
        if(railCargo())return 3.792;
        if(kihaPair())return 3.65;
        if(nanatsu())return 3.905;
        if(mizukaze())return 4.07;
        if(shiki())return 4.001;
        if(saphir())return 3.85;
        if(spacia())return 3.58;
        if(laview())return 3.752;
        if(skyliner())return 3.64;
        if(series==Series::WhiteSonic)return 3.704;
        if(azusa())return 4.045;
        if(narita())return 4.0525;
        if(hinotori())return 4.135;
        if(shima())return 4.15;
        if(lse())return 4.06;
        if(vse())return 3.915;
        if(gse())return 4.057;
        if(maxSet())return 4.485;
        if(series==Series::MaxE1)return 4.46;
        if(bodySeries()==Series::MaxE4)return 4.37;
        return 3.81+cabRise();
    }
    double halfWidth()const{return c37() || j21() || k47() || maxSet()?1.69:aichi()?1.459:kintaro()?1.404:momotaro()?1.4435:railCargo()?1.4:kihaPair()?1.45:ginzaSet()?1.275:t101() || yate25() || osaka400()?1.4:yate70()?1.4025:nanatsu()?1.468:mizukaze()?1.45:laview()?1.4:skyliner()?1.38:narita()?1.473:seto()?1.4675:type().halfWidth;}
    // A body stops at the gangway. The LSE uses a 400 mm joint.
    double gap()const{return heritage()?.5:hauledGoods() || railCargo()?.8:osaka400()?.7:lse()?.4:hinotori() || sonic() || azusa() || narita() || skyliner() || laview() || spacia() || saphir() || shiki() || mizukaze() || nanatsu() || jnrLocal() || ginzaSet() || kihaPair()?.5:.55;}
    double length(int car=0)const{
        // Keep both extreme coupler faces in the envelope. The intermediate
        // joints split a half metre between the two adjoining bodies.
        if(umekoji())return !car?16.679:car==1?17.5:17.75;
        if(vintageCoaches() || imperial())return !car?(imperial()?18.025:degoichi()?19.25:16.313):car==cars-1?19.75:19.5;
        if(swallow())return !car?21.225:car==13?19.75:19.5;
        if(hitoyoshi())return !car?16.515:car==3?19.75:19.5;
        if(ginga())return !car?18.025:car==4?19.75:19.5;
        if(paleo())return !car?18.:car==4?21.025:20.75;
        if(shitsugen())return !car?12.4:car==2?19.5:car==5?21.05:20.8;
        if(tandem() && car<2)return car==0?19.23:20.03;
        if(yamaguchi())return !car?20.03:car==cars-1?21.05:20.8;
        if(aichi())return car==0?17.6:car==cars-1?13.17:12.77;
        if(kintaro()){
            if(car<2)return car?11.7:12.1;
            return (annaka()?10.5:19.6)+(car==cars-1?.4:0.);
        }
        if(momotaro())return car==0?17.8:car==cars-1?20.:19.6;
        if(railCargo())return car==0 || car==15?19.9:parcelMotor(car)?19.5:19.7;
        if(kihaPair())return 21.05;
        if(osaka400())return car==0 || car==cars-1?18.55:18.;
        if(ginzaSet())return car==0 || car==cars-1?15.75:15.5;
        if(jnrLocal())return car==0 || car==cars-1?19.75:19.5;
        if(nanatsu())return !car?19.75:car==7?20.25:20.;
        if(mizukaze())return car==0 || car==9?20.55:20.3;
        if(shiki())return car==0 || car==9?21.115:20.8;
        if(saphir())return car==0 || car==7?20.935:20.;
        if(spacia())return car==0 || car==5?21.08:19.50;
        if(laview())return car==0 || car==7?20.05:19.50;
        if(eastI())return car==0 || car==5?22.725:19.95;
        if(skyliner())return car==0 || car==7?19.25:18.5;
        if(sonic())return car==0 || car==5?21.4:20.;
        if(azusa())return car==0 || car==8?21.18:20.;
        if(narita())return car==0 || car==5?21.:20.;
        if(hinotori())return car==0 || car==7?21.35:20.;
        if(shima())return car==0 || car==5?21.325:19.95;
        if(lse())return car==0 || car==10?16.15:12.1;
        if(vse())return car==0 || car==9?17.925:13.25;
        if(gse())return car==0 || car==6?21.025:19.45;
        if(kansai())return car==0 || car==5?21.475:19.95;
        if(seto())return car==0 || car==6?21.395:20.75;
        if(osakaLoop() && (car==0 || car==cars-1))return 19.57;
        if(l3())return !car || car==6?22.8:19.95;
        if(k47())return !car || car==9?24.875:24.45;
        if(maxSet() && !e1())return !maxIndex(car) || maxIndex(car)==7?25.425:24.45;
        if(j21() || maxSet())return car==0 || car==cars-1?25.775:24.45;
        if(comfortSeries() || kamome())return car==0 || car==cars-1?27.075:24.45;
        if(hayabusa())return car==0 || car==cars-1?26.225:24.45;
        if(set500())return car==0 || car==cars-1?26.65:24.45;
        return type().length;
    }
    double carOffset(int car)const{
        if(!car)return 0.;
        if(maxPair() && car>=8){
            const double coupled=carOffset(7)+length(7)-2.*maxRecess;
            return coupled+carOffset(car-8);
        }
        if(umekoji())return 17.179+18.*(car-1);
        if(vintageCoaches() || imperial())return length()+.5+20.*(car-1);
        if(swallow())return 21.725+20.*(car-1);
        if(hitoyoshi())return 17.015+20.*(car-1);
        if(ginga())return 18.525+20.*(car-1);
        if(paleo())return 18.55+21.3*(car-1);
        if(shitsugen())return 12.9+21.3*(car-1)-(car>2?1.3:0.);
        if(tandem())return car==1?19.73:40.26+21.3*(car-2);
        if(kintaro())return car==1?12.9:25.4+(car-2)*(annaka()?11.3:20.4);
        if(railCargo()){
            // Coupler pitches of 20.30 m under power and 20.50 m
            // between trailers. Include the first coupler allowance.
            int motors=std::min(car,2)+std::max(0,car-14);
            return .4+20.3*motors+20.5*(car-motors);
        }
        return length()+gap()+(car-1)*(length(1)+gap());
    }
    double bogieInset()const{
        if(maxSet())return length()-20.975;
        if(aichi())return 3.43;
        if(kintaro())return 2.875;
        if(momotaro())return 3.7;
        if(railCargo())return 3.35;
        if(kihaPair())return 3.45;
        if(osaka400())return 3.25;
        if(ginzaSet())return 2.55;
        if(jnrLocal())return 3.10;
        if(nanatsu())return 3.675;
        if(mizukaze())return 3.55;
        if(shiki())return 3.765;
        if(saphir())return 3.835;
        if(spacia())return 3.53;
        if(laview())return 3.4;
        if(eastI())return 5.45;
        if(skyliner())return 3.75;
        if(sonic())return 4.425;
        if(azusa())return 4.18;
        if(narita())return 3.925;
        if(kintetsu())return 4.35;
        if(lse())return 3.79;
        if(vse())return 4.4;
        // Keep the suspension and journal covers clear of long closed skirts.
        if(gse())return 4.358;
        if(series==Series::Rapit)return 4.59;
        if(series==Series::Skyliner || loft())return 3.88;
        return conventional()?3.15:4.7;
    }
    // The airport express has more overhang under its visor than at
    // the gangway. Work in the finished car's direction at both ends.
    double truckInset(int car,bool back)const{
        if(maxSet())return maxIndex(car)==(back?maxIndex(cars-1):0)?bogieInset():3.475;
        if(umekoji() && car)return 2.4+(back && car==2?.25:0.);
        if((vintageCoaches() || imperial()) && car)return (sixAxleCoach(car)?3.25:2.75)+(back && car==cars-1?.25:0.);
        if(swallow() && car)return car==13?3.25+(back?.25:0.):2.75;
        if(hitoyoshi() && car)return 2.75+(back && car==3?.25:0.);
        if(ginga() && car)return 2.75+(back && car==4?.25:0.);
        if(paleo() && car)return 3.125+(back && car==4?.275:0.);
        if(shitsugen() && car)return car==2?2.75:3.2+(back && car==5?.25:0.);
        if(number35(car))return 3.2+(back && car==cars-1?.25:0.);
        if(aichi())return !car?(back?3.03:3.43):1.7+(back && car==cars-1?.4:0.);
        if(kintaro()){
            if(car<2)return car==0 && !back?2.875:2.475;
            return (annaka()?1.75:2.7)+(back && car==cars-1?.4:0.);
        }
        if(momotaro())return car?2.7+(back && car==cars-1?.4:0.):back?3.3:3.7;
        if(railCargo())return car==(back?15:0)?bogieInset():parcelMotor(car)?2.95:3.05;
        if(kihaPair())return car==int(back)?bogieInset():3.2;
        if(osaka400())return car==(back?cars-1:0)?bogieInset():2.7;
        if(ginzaSet())return car==(back?cars-1:0)?bogieInset():2.3;
        if(jnrLocal())return car==(back?cars-1:0)?bogieInset():2.85;
        if(nanatsu())return car?3.+(car==7 && back?.25:0.):bogieInset();
        if(mizukaze())return car==(back?9:0)?bogieInset():3.05;
        if(shiki())return car==(back?9:0)?bogieInset():3.2;
        if(saphir())return car==(back?7:0)?bogieInset():2.9;
        if(spacia())return car==(back?5:0)?bogieInset():2.95;
        if(laview())return car==(back?7:0)?bogieInset():2.85;
        if(eastI())return car==(back?5:0)?bogieInset():2.675;
        if(skyliner())return car==(back?7:0)?bogieInset():3.;
        if(sonic())return car==(back?5:0)?bogieInset():3.025;
        if(azusa())return car==(back?8:0)?bogieInset():3.;
        if(narita())return car==(back?5:0)?bogieInset():2.925;
        if(kintetsu())return car==(back?cars-1:0)?bogieInset():hinotori()?3.:2.975;
        // A shared truck sits midway through the gap, beyond the shell.
        if(articulated())return car==(back?cars-1:0)?bogieInset():-gap()/2;
        if(gse())return car==(back?6:0)?bogieInset():2.857;
        return kansai() && car!=(back?cars-1:0)?3.146:bogieInset();
    }
    double trainLength()const{return carOffset(cars-1)+length(cars-1);}
    bool operator==(const Spec&)const=default;
};
inline Spec preset(Series id){
    auto& p=profile(id);
    return {2,p.finish,p.noseCm,p.cars,p.speed,id};
}

// Choose service formations for rides and the shop. Keep workshop batches,
// company orders and saved custom designs on their existing contract.
inline Spec ridePreset(Series id){
    auto train=preset(id);
    switch(id){
        case Series::E233:train.cars=10;break;
        case Series::JNR103:train.cars=10;break;
        case Series::JNR201:train.noseCm=229;train.cars=10;break;
        case Series::Ginza:case Series::GinzaRetro:train.noseCm=224;train.cars=6;break;
        case Series::M250:train.cars=16;train.noseCm=269;break;
        case Series::DD51:train.cars=13;train.noseCm=874;break;
        case Series::Annaka:case Series::EH500:train.cars=14;train.noseCm=237;break;
        case Series::EF210:train.cars=13;train.noseCm=251;break;
        case Series::KiHa40:train.noseCm=209;break;
        case Series::Osaka:train.noseCm=211;train.cars=6;break;
        case Series::JR205:train.noseCm=229;train.cars=11;break;
        case Series::Chuo:train.cars=12;break;
        case Series::E235:train.cars=11;break;
        // On the N700S this loft ends at the crew hatch. The shoulder
        // and the lower fairing continue aft past the passenger door.
        case Series::N700S:train.noseCm=768;train.cars=16;break;
        case Series::RailStar:train.noseCm=920;train.cars=8;break;
        case Series::Bullet700:train.noseCm=920;train.cars=16;break;
        case Series::Nozomi500: case Series::Bullet100: case Series::Bullet300:train.cars=16;break;
        case Series::MaxE1:train.noseCm=940;train.cars=12;break;
        case Series::Zero: case Series::E7:train.cars=12;break;
        // Twelve metres from the coupler to the cab door. The roof
        // continues to rise for three more metres over the vestibule.
        case Series::H5: case Series::E5:train.noseCm=1200;train.cars=10;break;
        case Series::Bullet200: case Series::E2: case Series::E956:train.cars=10;break;
        case Series::Loop323: case Series::Jet500: case Series::MaxE4:train.cars=8;break;
        case Series::Sunrise:train.noseCm=236;train.cars=7;break;
        case Series::GSE:train.noseCm=477;train.cars=7;break;
        case Series::LSE:train.noseCm=480;train.cars=11;break;
        case Series::VSE:train.noseCm=564;train.cars=10;break;
        case Series::Rapit:train.noseCm=327;train.cars=6;break;
        case Series::Shimakaze:train.noseCm=304;train.cars=6;break;
        case Series::Hinotori:train.noseCm=381;train.cars=8;break;
        case Series::WhiteSonic:train.noseCm=390;train.cars=6;break;
        case Series::E353:train.noseCm=262;train.cars=9;break;
        case Series::E259:train.noseCm=253;train.cars=6;break;
        case Series::Skyliner:train.noseCm=349;train.cars=8;break;
        case Series::Laview:train.noseCm=232;train.cars=8;break;
        case Series::SevenStars:train.noseCm=269;train.cars=8;break;
        case Series::Mizukaze:train.noseCm=321;train.cars=10;break;
        case Series::ShikiShima:train.noseCm=242;train.cars=10;break;
        case Series::Saphir:train.noseCm=278;train.cars=8;break;
        case Series::Spacia:train.noseCm=308;train.cars=6;break;
        case Series::Tsubasa400:train.noseCm=589;train.cars=7;break;
        case Series::MaxTwin:train.cars=16;break;
        case Series::E3: case Series::E6: case Series::E8: case Series::Doctor:
        case Series::Gunma:train.cars=7;break;
        case Series::C11:case Series::C57:train.cars=6;break;
        case Series::C62:train.cars=14;break;
        case Series::Mogul:train.noseCm=800;break;
        case Series::Consolidation:train.noseCm=846;break;
        case Series::C58:train.cars=6;break;
        case Series::D51:train.cars=7;break;
        case Series::Hitoyoshi:train.noseCm=800;train.cars=4;break;
        case Series::Paleo:case Series::Ginga:train.cars=5;break;
        case Series::Yamaguchi:train.cars=7;break;
        case Series::E926: case Series::Kamome: case Series::Bullet800:train.cars=6;break;
        default:break;
    }
    return train;
}
}
