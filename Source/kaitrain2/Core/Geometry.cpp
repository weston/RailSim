#include "Geometry.h"
#include <algorithm>
namespace rail {
PBR material(Surface id,const Spec& spec) {
    static constexpr PBR table[]={
        {"Paint",0, .66,.19},{"Porcelain",0xeff2ed,.29,.24},{"Ribbon",0xf24468,.34,.22},
        {"Glass",0x426476,.38,.095,.37},{"Seal",0x15212c,.4,.29},{"Bright",0xc6cdd0,.87,.21},
        {"Alloy",0x899599,.78,.36},{"Iron",0x424a50,.64,.48},{"Tyre",0x1c2228,.08,.7},
        {"Lamp",0xffefcc,0,.23,1,2.5},{"Tail",0xff3929,.12,.2,1,1.8},
        {"Linen",0xe9e4d7,.04,.62},{"Fabric",0x2b526d,.03,.88},{"Carpet",0x485566,0,.92},
        {"Oak",0xb77d52,.15,.47},{"Console",0x252f37,.25,.52},{"Display",0x62e5cd,0,.28,1,1.2},
        {"Concrete",0xd0cfc9,0,.78,1,0,"concrete_floor_02"},{"Ballast",0x928581,0,.91,1,0,"gravel_floor_02"},
        {"Grass",0x879466,0,.88,1,0,"grass_path_2"},{"Tile",0xbebeb6,.08,.5},
        {"Tactile",0xe1aa2e,.1,.58},{"Oxide",0x79574a,.51,.63},{"Slate",0x384b5e,.34,.54},
        {"Zinc",0xafbabc,.56,.4},{"Indigo",0x134369,.33,.24},{"Slope",0x435942,0,.91},
        {"Cedar",0x1d3b2f,0,.97},{"Leaf",0x425f32,0,.9},{"LeafTip",0x688141,0,.9},
        {"Rice",0x95a843,0,.86},{"Water",0x688b90,.52,.12},{"Timber",0x6a5040,.01,.81},
        {"Plaster",0xe0d5be,.01,.78},{"Shadow",0x22292d,.01,.99},{"Needles",0xffffff,0,.9},{"Aobane",0xffffff,.05,.37},{"Body",0xffffff,.27,.235},
        {"Midori",0xffffff,.05,.37},{"Hinode",0xffffff,.05,.37},{"Panel",0xffffff,.05,.33},
        {"Paving",0xd8ddec,.01,.8,1,0,"concrete_pavement_02"},
        {"Crown",0xffffff,0,.94},{"Meadow",0xffffff,0,.94},{"Fixtures",0xffffff,.12,.24},
        {"Asphalt",0xdadce2,.03,.91,1,0,"asphalt_02"},
        {"GroveShade",0x0a190e,0,1,.48},
        {"Tea",0x7eac38,0,.81},{"Furrow",0x433920,0,.95},
        {"Lining",0x898781,.02,.76,1,0,"concrete_floor_02"},
        {"Headwall",0xaea99f,0,.84,1,0,"concrete_floor_02"},
        {"Bank",0x47623a,0,.96,1,0,"grass_path_2"},
        {"StripLamp",0xfff9ee,.07,.17,1,3.1},
        {"PortalName",0xffffff,.08,.41},
        {"RailCrown",0xc2c1b9,.88,.243},
        {"RailWeb",0x6b4d3e,.49,.63},
        {"Sleeper",0xaeaba6,.03,.79,1,0,"concrete_floor_02"},
        {"Roadbed",0x897d72,.01,.89,1,0,"gravel_floor_02"},
        {"Siding",0x91a1a4,.35,.59},
        {"DustSteel",0x766861,.53,.58},
        {"MillGlass",0x7e9999,.36,.28},
        {"HotSteel",0xfc5f13,.04,.42,1,3.8},
        {"Hoist",0xe59315,.37,.42},
        {"Brick",0x934334,.26,.64},
        {"MillSign",0xffffff,.055,.49},
        {"Enamel",0xd4dbde,.33,.4},
        {"BeamShadow",0x687882,.46,.58},
        {"Cable",0xd4d7d7,.43,.42},
        {"Pier",0x9b9992,.02,.81,1,0,"concrete_floor_02"},
        {"Catwalk",0x66757a,.58,.56},
        {"Highway",0x70787d,.03,.8,1,0,"asphalt_02"},
        {"Beacon",0xff3424,.02,.28,1,3.8},
        {"DeckLamp",0xffe9c1,.02,.29,1,2.5},
        {"Resin",0x458471,.18,.25,1,0,"concrete_floor_02"},
        {"WebSteel",0x63716f,.47,.58},
        {"Cladding",0xa3b2ae,.38,.63},
        {"Skylight",0xfff8e3,.1,.26,1,4.2},
        {"PlantGlass",0xaaccdb,.26,.32,1,.92},
        {"PlantLight",0xd5f0ff,.18,.26,1,11.},
        {"Crane",0xffb612,.31,.36},
        {"Robot",0xf36a18,.26,.29},
        {"Walkway",0x527377,.43,.52},
        {"ShopSign",0xffffff,.08,.42,1,.44},
        {"BayMark",0xffffff,.07,.47},
        {"Snow",0xe4f2fe,.011,.84,1,0,"snow_01"},
        {"Rime",0xdfeaf4,.04,.64},
        {"Ice",0x788fa5,.16,.24},
        {"River",0x304455,.35,.216},
        {"Reed",0xa78055,.01,.87},
        {"DriftShade",0x8395a9,.02,.91},
        {"Girder",0x67736c,.45,.56},
        {"Carmine",0xb2302e,.24,.39},
        {"CabTurquoise",0x338987,.21,.332},
        {"CabGreen",0x3d665b,.19,.429},
        {"CabSlate",0x546172,.18,.47},
        {"CabBlue",0x245081,.19,.36},
        {"CabMist",0xa2b8ba,.14,.43},
        {"Copper",0xbe704a,.74,.311},
        {"Bronze",0xd09c52,.71,.251},
        {"BoilerBlack",0x282a2d,.49,.283},
        {"Hearth",0xff5b0a,.09,.71,1,2.13},
        {"FireDoor",0x9c9993,.51,.53},
        {"MossFabric",0x405241,0,.89},
        {"VioletFabric",0x3c405e,0,.89},
        {"RedFabric",0x923024,0,.89},
        {"CherryWood",0xb46236,.025,.48},
        {"PersimmonWood",0x803622,.025,.44},
        {"CamphorWood",0xbb7434,.025,.49},
        {"Safflower",0xeb2038,.34,.22},
        {"CharcoalWeave",0x343133,.01,.871},{"PlumWeave",0x8c301a,.01,.867},
        {"GoldWeave",0xbb8527,.01,.83},{"RiverWeave",0x316761,.01,.781},
        {"SafflowerWeave",0xf76b21,.01,.83},{"CocoaWeave",0x715649,.013,.832},
        {"LilacWeave",0x756381,.013,.858},{"IndigoWeave",0x3a3e5b,.016,.815},
        {"IvoryWeave",0xada085,.015,.839},{"SandWeave",0x988063,.012,.916},
        {"SnowflakeCarpet",0x514c53,.01,.875},{"DriftIceCarpet",0x464454,.01,.891},
        {"StraitCarpet",0x302565,.01,.884}
    };
    static_assert(sizeof(table)/sizeof(PBR)==Count);
    PBR result=table[id];
    if(id==Paint)result.rgb=colors[int(spec.paint)];
    if(id==Paint && spec.paint==spec.type().finish){
        if(spec.steam()){result.rgb=0x202325;result.rough=.37;result.metal=.47;}
        switch(spec.series){
            case Series::E2:result.rgb=0x1b3568;break;
            case Series::MaxE1:result.rgb=0x8eaabd;result.metal=.42;break;
            case Series::E956:result.rgb=0xb7c9d4;result.metal=.77;result.rough=.222;break;
            case Series::Bullet300:result.rgb=0xf8f8f4;result.metal=.29;break;
            case Series::H5: case Series::E5:result.rgb=0x00988c;result.metal=.382;result.rough=.198;break;
            case Series::E6:result.rgb=0xc91137;result.metal=.266;result.rough=.214;break;
            case Series::Doctor:result.rgb=0xffde04;result.metal=.346;result.rough=.226;break;
            case Series::E7:result.rgb=0x164bb0;result.metal=.321;result.rough=.212;break;
            case Series::E259:result.rgb=0xe32636;break;
            case Series::E353:result.rgb=0x7862cc;break;
            case Series::Sunrise:result.rgb=0xa21f3b;break;
            case Series::Zero:result.rgb=0x1b438a;result.metal=.243;result.rough=.277;break;
            case Series::Bullet200:result.rgb=0x137955;result.metal=.267;result.rough=.269;break;
            case Series::Bullet100:result.rgb=0x1b3883;result.metal=.278;result.rough=.254;break;
            case Series::Rapit:result.rgb=0x173782;result.rough=.154;break;
            case Series::Saphir:result.rgb=0x114878;break;
            case Series::Skyliner:result.rgb=0x142f68;break;
            case Series::Mizukaze:result.rgb=0x103c31;break;
            case Series::SevenStars:result.rgb=0x401f26;break;
            case Series::ShikiShima:result.rgb=0xc6b28c;break;
            case Series::Laview:result.rgb=0xbfc7cc;result.metal=.83;break;
            case Series::Hinotori:result.rgb=0xa31520;result.rough=.151;break;
            case Series::Shimakaze:result.rgb=0x0877c5;break;
            case Series::Spacia:result.rgb=0xe9eef4;result.metal=.33;break;
            case Series::GSE:result.rgb=0xe3391a;break;
            case Series::JNR103:result.rgb=0x7ea936;break;
            case Series::Osaka:result.rgb=0x08b575;break;
            case Series::GinzaRetro:case Series::Ginza:result.rgb=0xf8b527;break;
            case Series::JNR201:result.rgb=0xf2591b;break;
            case Series::E8:result.rgb=0x302180;result.metal=.37;result.rough=.207;break;
            case Series::Tsubasa400:result.rgb=0x414454;result.metal=.443;result.rough=.203;break;
            case Series::E3:result.rgb=0x33207b;result.metal=.37;result.rough=.207;break;
            case Series::E926:result.rgb=0xda0b34;result.metal=.16;result.rough=.209;break;
            case Series::DD51:result.rgb=0xcd3c22;break;
            case Series::EF210:result.rgb=0x1259aa;break;
            case Series::M250:result.rgb=0x0c9dde;break;
            case Series::Annaka:result.rgb=0xcb142b;break;
            case Series::EH500:result.rgb=0x9e142f;break;
            default:break;
        }
    }
    if(id==Paint && spec.bodySeries()==Series::E5){
        if(spec.paint==Finish::Ruby)result.rgb=0xb61a37;
        if(spec.paint==Finish::Gold)result.rgb=0xe7a826;
    }
    if(id==Stripe)result.rgb=spec.type().trim;
    if(id==Safflower && spec.series==Series::MaxTwin)result.rgb=0xffc534;
    if(id==Stripe && spec.series==Series::E7){result.rgb=0xc48660;result.metal=.583;result.rough=.292;}
    if(id==Stripe && spec.series==Series::E956){result.metal=.13;result.rough=.27;}
    if(id==Body)result.rgb=spec.type().shell;
    if(id==Body && spec.series==Series::Tsubasa400){result.metal=.679;result.rough=.228;}
    if(spec.series==Series::Tsubasa400){
        if(id==CharcoalWeave)result.rgb=0x575462;
        if(id==PlumWeave)result.rgb=0x9a3756;
        if(id==RiverWeave)result.rgb=0x3a9d97;
        if(id==Yellow)result.rgb=0xe8ca58;
    }
    if(spec.bodySeries()==Series::E5 && spec.paint==Finish::Jade){
        if(id==Body){result.rgb=0xe2e5ef;result.metal=.364;result.rough=.22;}
        if(id==Stripe){result.rgb=spec.series==Series::H5?spec.type().trim:0xd61067;result.metal=.176;result.rough=.238;}
    }
    if(id==Body && spec.series==Series::M250)result.rgb=0x134f9a;
    if(id==Body && (spec.suburban() || spec.series==Series::JR205)){
        result.metal=.74;result.rough=.319;
    }
    if(id==Fabric)result.rgb=spec.type().seats;
    if(spec.series==Series::LSE){
        if(id==Paint && spec.paint==Finish::Orange){result.rgb=0xeb4921;result.metal=.164;result.rough=.219;}
        if(id==Body){result.rgb=0xa6a79e;result.metal=.211;result.rough=.296;}
        if(id==Linen)result.rgb=0xede3d0;
        if(id==IndigoWeave)result.rgb=0x435780;
        if(id==Carpet)result.rgb=0x94564c;
        if(id==Oak)result.rgb=0x936041;
    }
    if(spec.vse()){
        if(id==Paint && spec.paint==Finish::Pearl){result.rgb=0xf5f3ed;result.metal=.226;result.rough=.199;}
        if(id==Stripe){result.rgb=0xf14213;result.metal=.274;result.rough=.204;}
        if(id==Body)result.rgb=0x732a17;
        if(id==Linen)result.rgb=0xffe8c7;
        if(id==Carpet)result.rgb=0x323b4a;
        if(id==SafflowerWeave)result.rgb=0xe45920;
        if(id==CharcoalWeave)result.rgb=0x45393b;
        if(id==CherryWood)result.rgb=0x894521;
        if(id==Oak)result.rgb=0xc8824c;
    }
    if(spec.gse()){
        if(id==Paint && spec.paint==Finish::Ruby){result.rgb=0xd93610;result.metal=.247;result.rough=.193;}
        if(id==Body){result.rgb=0x791e2c;result.metal=.311;result.rough=.251;}
        if(id==Stripe){result.rgb=0xfa5c18;result.metal=.284;result.rough=.211;}
        if(id==Linen)result.rgb=0xefe7d9;
        if(id==Carpet)result.rgb=0x503a36;
        if(id==RiverWeave)result.rgb=0x328a92;
        if(id==CharcoalWeave)result.rgb=0x59595c;
        if(id==SandWeave)result.rgb=0xe7ce9d;
    }
    if(spec.umekoji()){
        if(id==Body){result.rgb=0x492626;result.metal=.272;result.rough=.206;}
        if(id==Stripe){result.rgb=0xe3c994;result.metal=.341;result.rough=.273;}
        if(id==CherryWood)result.rgb=0xb56831;
        if(id==CamphorWood)result.rgb=0xe1aa69;
        if(id==PersimmonWood)result.rgb=0x75462f;
        if(id==Plaster)result.rgb=0xfce8c7;
        if(id==CabBlue)result.rgb=0x185994;
    }
    if(spec.swallow()){
        if(id==Body){result.rgb=0x42252b;result.metal=.296;result.rough=.218;}
        if(id==Stripe){result.rgb=0xf1b851;result.metal=.632;result.rough=.248;}
        if(id==CabTurquoise)result.rgb=0x2391a5;
        if(id==CabBlue)result.rgb=0x174790;
        if(id==IndigoWeave)result.rgb=0x1a315e;
        if(id==MossFabric)result.rgb=0x245651;
        if(id==PlumWeave)result.rgb=0x952939;
        if(id==GoldWeave)result.rgb=0xbf8b45;
        if(id==Plaster)result.rgb=0xf0ddb0;
        if(id==Carpet)result.rgb=0x812b32;
        if(id==CherryWood)result.rgb=0xab6337;
        if(id==PersimmonWood)result.rgb=0x643622;
    }
    if(spec.hitoyoshi()){
        if(id==Body){result.rgb=0x28252e;result.metal=.322;result.rough=.182;}
        if(id==Stripe){result.rgb=0xffda8b;result.metal=.705;result.rough=.243;}
        if(id==CherryWood)result.rgb=0xa25427;
        if(id==CamphorWood)result.rgb=0xda9250;
        if(id==PersimmonWood)result.rgb=0x542927;
        if(id==IndigoWeave)result.rgb=0x181719;
        if(id==RiverWeave)result.rgb=0x0f6040;
        if(id==PlumWeave)result.rgb=0x9c2520;
        if(id==GoldWeave)result.rgb=0x96734a;
    }
    if(spec.imperial()){
        if(id==Body){result.rgb=0x601627;result.metal=.262;result.rough=.157;}
        if(id==Stripe){result.rgb=0xf7c660;result.metal=.735;result.rough=.194;}
        if(id==CamphorWood)result.rgb=0x995533;
        if(id==CherryWood)result.rgb=0x672527;
        if(id==Timber)result.rgb=0xbb7641;
        if(id==CabSlate)result.rgb=0x797571;
        if(id==Carpet)result.rgb=0x794441;
        if(id==Linen)result.rgb=0xf8e9d1;
        if(id==SandWeave)result.rgb=0xe8cc9d;
        if(id==IndigoWeave)result.rgb=0x164068;
        if(id==GoldWeave)result.rgb=0xc68c40;
        if(id==PlumWeave)result.rgb=0x892b42;
        if(id==RiverWeave)result.rgb=0x7aafb7;
    }
    if(spec.vintageCoaches()){
        if(id==Body){result.rgb=0x45292d;result.metal=.193;result.rough=.318;}
        if(id==CamphorWood)result.rgb=0x8f502e;
        if(id==CherryWood)result.rgb=0x682f1e;
        if(id==Timber)result.rgb=0xaa5e33;
        if(id==IndigoWeave)result.rgb=0x183779;
        if(id==CabSlate)result.rgb=0x56575a;
        if(id==Carpet)result.rgb=0x584032;
        if(id==Linen)result.rgb=0xe5d6c7;
        if(spec.degoichi()){
            if(id==RiverWeave)result.rgb=0x0a563f;
            if(id==CamphorWood)result.rgb=0x65361f;
            if(id==CherryWood)result.rgb=0x421d17;
            if(id==Timber)result.rgb=0xb57a46;
            if(id==IndigoWeave)result.rgb=0x124379;
        }
    }
    if(spec.paleo()){
        if(id==Body){result.rgb=0x772332;result.metal=.263;result.rough=.217;}
        if(id==Shell){result.rgb=0xe9c89b;result.metal=.29;result.rough=.337;}
        if(id==Linen)result.rgb=0xc69773;
        if(id==CabMist)result.rgb=0x6f4d3c;
        if(id==Fabric)result.rgb=0x922047;
        if(id==PlumWeave)result.rgb=0xa52455;
        if(id==Carpet)result.rgb=0x5a534c;
    }
    if(spec.ginga()){
        if(id==Body || id==Blue || id==CabBlue || id==Safflower){
            result.rgb=id==Body?0x1073c6:id==Blue?0x1457a3:id==CabBlue?0x174181:0x172c59;
            result.metal=.354;result.rough=.209;
        }
        if(id==Stripe){result.rgb=0xf6ca70;result.metal=.762;result.rough=.261;}
        if(id==CherryWood)result.rgb=0x643629;
        if(id==CamphorWood)result.rgb=0x9b5128;
        if(id==PersimmonWood)result.rgb=0x4b2a24;
        if(id==Carpet)result.rgb=0xad3639;
        if(id==PlumWeave)result.rgb=0xa43324;
        if(id==GoldWeave)result.rgb=0xce622e;
        if(id==IndigoWeave)result.rgb=0x1b253e;
    }
    if(spec.shitsugen()){
        if(id==Body){result.rgb=0x39242c;result.metal=.378;result.rough=.218;}
        if(id==Carmine){result.rgb=0xbd223a;result.metal=.312;result.rough=.263;}
        if(id==CherryWood)result.rgb=0x633522;
        if(id==CamphorWood)result.rgb=0xba7b46;
        if(id==PersimmonWood)result.rgb=0x8c442a;
        if(id==Carpet)result.rgb=0x653c39;
        if(id==MossFabric)result.rgb=0x606029;
        if(id==PlumWeave)result.rgb=0x971732;
        if(id==IndigoWeave)result.rgb=0x10435c;
        if(id==SandWeave)result.rgb=0xe5c893;
    }
    if(spec.yamaguchi()){
        if(id==Body){result.rgb=0x422f30;result.metal=.361;result.rough=.251;}
        if(id==Stripe)result.rgb=0xd6ad63;
        if(id==CherryWood)result.rgb=0x965029;
        if(id==CamphorWood)result.rgb=0xb97d46;
        if(id==PersimmonWood)result.rgb=0x6e391e;
        if(id==Carpet)result.rgb=0x673f36;
        if(id==MossFabric)result.rgb=0x16643e;
        if(id==PlumWeave)result.rgb=0x7a1934;
        if(id==IndigoWeave)result.rgb=0x14446b;
        if(id==SandWeave)result.rgb=0xc6ac83;
    }
    if(spec.nanatsu()){
        if(id==Paint && spec.paint==Finish::Wine){result.rgb=0x472029;result.metal=.445;result.rough=.154;}
        if(id==Body){result.rgb=0x31182a;result.metal=.366;result.rough=.187;}
        if(id==Stripe){result.rgb=0xf4c875;result.metal=.72;result.rough=.226;}
        if(id==CherryWood)result.rgb=0x804327;
        if(id==CamphorWood)result.rgb=0xb07141;
        if(id==Carpet)result.rgb=0x6a3427;
        if(id==PlumWeave)result.rgb=0x78392d;
        if(id==GoldWeave)result.rgb=0xb69055;
        if(id==CharcoalWeave)result.rgb=0x473027;
        if(id==DeckLamp){result.rgb=0xffd398;result.glow=1.486;}
    }
    if(spec.mizukaze()){
        if(id==Paint && spec.paint==Finish::Jade){result.rgb=0x105343;result.metal=.463;result.rough=.163;}
        if(id==Body){result.rgb=0x092d28;result.metal=.381;result.rough=.17;}
        if(id==Stripe){result.rgb=0xf6d593;result.metal=.643;result.rough=.21;}
        if(id==Linen)result.rgb=0xf1debc;
        if(id==CherryWood)result.rgb=0x693827;
        if(id==CamphorWood)result.rgb=0xbc9054;
        if(id==Carpet)result.rgb=0x18443b;
        if(id==CocoaWeave)result.rgb=0xb68a4d;
        if(id==MossFabric)result.rgb=0x226961;
        if(id==DeckLamp){result.rgb=0xffdfaa;result.glow=1.357;}
    }
    if(spec.shiki()){
        if(id==Paint && spec.paint==Finish::Gold){result.rgb=0xd9cb9e;result.metal=.587;result.rough=.243;}
        if(id==Body){result.rgb=0x14191d;result.metal=.355;result.rough=.168;}
        if(id==Stripe){result.rgb=0x84622e;result.metal=.639;result.rough=.27;}
        if(id==Linen)result.rgb=0xefe9da;
        if(id==Carpet)result.rgb=0x564f4b;
        if(id==MossFabric)result.rgb=0x718453;
        if(id==RiverWeave)result.rgb=0x17607a;
        if(id==IvoryWeave)result.rgb=0xece3cf;
        if(id==CocoaWeave)result.rgb=0x736158;
        if(id==CherryWood)result.rgb=0x75472b;
        if(id==CamphorWood)result.rgb=0xb07a46;
    }
    if(spec.saphir()){
        if(id==Paint && spec.paint==Finish::Navy){result.rgb=0x105582;result.rough=.193;result.metal=.527;}
        if(id==Body){result.rgb=0x304052;result.rough=.24;result.metal=.56;}
        if(id==Stripe)result.rgb=0xf6f0e2;
        if(id==Linen)result.rgb=0xe7dfcd;
        if(id==Carpet)result.rgb=0x26385a;
        if(id==IvoryWeave)result.rgb=0xe6d7bc;
        if(id==CocoaWeave)result.rgb=0x553b31;
        if(id==CherryWood)result.rgb=0x733a24;
        if(id==CamphorWood)result.rgb=0x9b6842;
        if(id==CharcoalWeave)result.rgb=0x302121;
        if(id==SafflowerWeave)result.rgb=0xbd5924;
        if(id==SandWeave)result.rgb=0xd7a570;
        if(id==DeckLamp){result.rgb=0xffdc9a;result.glow=1.71;}
    }
    if(spec.spacia()){
        if(id==Paint && spec.paint==Finish::Pearl){result.rgb=0xf0eee8;result.rough=.221;result.metal=.234;}
        if(id==Body)result.rgb=0x191e26;
        if(id==Stripe)result.rgb=0x323840;
        if(id==Linen)result.rgb=0xe5d9bd;
        if(id==Carpet)result.rgb=0x463e41;
        if(id==RiverWeave)result.rgb=0x7ca8af;
        if(id==PlumWeave)result.rgb=0x57132d;
        if(id==IvoryWeave)result.rgb=0xe8d3b2;
        if(id==SandWeave)result.rgb=0xcead88;
        if(id==SafflowerWeave)result.rgb=0xb34a2f;
        if(id==IndigoWeave)result.rgb=0x667c8d;
        if(id==CharcoalWeave)result.rgb=0xaeb2a9;
        if(id==GoldWeave)result.rgb=0xcc721e;
        if(id==CocoaWeave)result.rgb=0x5d5551;
        if(id==DeckLamp){result.rgb=0xffdf9c;result.glow=1.36;}
    }
    if(spec.laview()){
        if(id==Paint && spec.paint==Finish::Pearl){result.rgb=0xbec4d1;result.rough=.227;result.metal=.763;}
        if(id==Silver){result.rgb=0xc2c5d0;result.rough=.297;result.metal=.541;}
        if(id==Body)result.rgb=0xdde0e7;
        if(id==Linen)result.rgb=0xfeefda;
        if(id==Carpet)result.rgb=0x776858;
        if(id==GoldWeave)result.rgb=0xffcd05;
        if(id==SandWeave)result.rgb=0xbab270;
        if(id==Yellow)result.rgb=0xffce1a;
        if(id==CabSlate)result.rgb=0x536071;
    }
    if(spec.skyliner()){
        if(id==Paint && spec.paint==Finish::Navy){result.rgb=0x172d67;result.rough=.224;result.metal=.471;}
        if(id==Body){result.rgb=0xf8f8f6;result.rough=.226;result.metal=.292;}
        if(id==Stripe)result.rgb=0x0b1837;
        if(id==Silver){result.metal=.58;result.rough=.279;}
        if(id==Linen)result.rgb=0xf5f5ef;
        if(id==Carpet)result.rgb=0x192b69;
        if(id==IndigoWeave)result.rgb=0x1c2842;
        if(id==RiverWeave)result.rgb=0x1349a3;
        if(id==SandWeave)result.rgb=0x192e61;
        if(id==CabMist)result.rgb=0x9baebb;
    }
    if(spec.series==Series::WhiteSonic){
        if(id==Paint && spec.paint==Finish::Blue){result.rgb=0x1744bc;result.metal=.275;result.rough=.194;}
        if(id==Body){result.rgb=0xf3f4f3;result.metal=.206;result.rough=.218;}
        if(id==Stripe)result.rgb=0x1e2330;
        if(id==CabBlue)result.rgb=0x31363f;
        if(id==CabSlate)result.rgb=0x4f5152;
        if(id==Light)result.rgb=0xffe1bb;
        if(id==Linen)result.rgb=0xffeed7;
        if(id==Plaster)result.rgb=0xe4d6c0;
        if(id==PlumWeave){result.rgb=0x873126;result.rough=.362;}
        if(id==CocoaWeave){result.rgb=0x492d24;result.rough=.403;}
        if(id==CharcoalWeave){result.rgb=0x301d18;result.rough=.332;}
        if(id==CherryWood)result.rgb=0xba6633;
        if(id==CamphorWood)result.rgb=0xce954b;
        if(id==PersimmonWood)result.rgb=0x734221;
        if(id==Zinc)result.rgb=0x51443e;
        if(id==Seal)result.rgb=0x101116;
    }
    if(spec.azusa()){
        if(id==CabBlue){result.rgb=0x434554;result.metal=.357;result.rough=.262;}
        if(id==Zinc){result.rgb=0x494951;result.metal=.396;result.rough=.482;}
        if(id==Paint && spec.paint==Finish::Violet){result.rgb=0x7863c6;result.rough=.194;result.metal=.347;}
        if(id==Body){result.rgb=0xf2f2f0;result.metal=.288;result.rough=.207;}
        if(id==Stripe){result.rgb=0x272c39;result.metal=.484;result.rough=.169;}
        if(id==Seal)result.rgb=0x131720;
        if(id==Linen)result.rgb=0xf9f6ec;
        if(id==Carpet)result.rgb=0x413a3c;
        if(id==IndigoWeave)result.rgb=0x879ebb;
        if(id==CharcoalWeave)result.rgb=0x433b34;
        if(id==IvoryWeave)result.rgb=0xc9dae7;
        if(id==CocoaWeave)result.rgb=0x60353d;
        if(id==PlumWeave)result.rgb=0xe6b2b8;
        if(id==SandWeave)result.rgb=0xa39c98;
        if(id==Carmine)result.rgb=0xac2546;
    }
    if(spec.narita()){
        if(id==Paint && spec.paint==Finish::Ruby){result.rgb=0xe32843;result.metal=.292;result.rough=.223;}
        if(id==Body){result.rgb=0xf5f4f1;result.metal=.287;result.rough=.199;}
        if(id==Stripe){result.rgb=0x171925;result.metal=.361;result.rough=.176;}
        if(id==Zinc){result.rgb=0x454040;result.metal=.468;result.rough=.483;}
        if(id==Linen)result.rgb=0xf7f2ed;
        if(id==Carpet)result.rgb=0x48484a;
        if(id==SandWeave)result.rgb=0x616265;
        if(id==PlumWeave)result.rgb=0xe32142;
        if(id==CharcoalWeave)result.rgb=0x24242b;
        if(id==CocoaWeave){result.rgb=0x332a2a;result.rough=.477;}
        if(id==GoldWeave){result.rgb=0xb99464;result.rough=.661;}
        if(id==IvoryWeave)result.rgb=0xe8dcc0;
    }
    if(spec.hinotori()){
        if(id==Paint && spec.paint==Finish::Wine){result.rgb=0xad0e1d;result.metal=.441;result.rough=.193;}
        if(id==Body){result.rgb=0x4a1522;result.metal=.417;result.rough=.224;}
        if(id==Stripe){result.rgb=0xf3c27a;result.metal=.584;result.rough=.238;}
        if(id==Seal){result.rgb=0x191322;result.metal=.383;result.rough=.211;}
        if(id==Linen)result.rgb=0xf5eadd;
        if(id==Carpet)result.rgb=0x464342;
        if(id==IvoryWeave){result.rgb=0xeab57c;result.rough=.535;}
        if(id==GoldWeave){result.rgb=0xc68248;result.rough=.59;}
        if(id==SandWeave)result.rgb=0xb4c6cb;
        if(id==CocoaWeave)result.rgb=0x472b24;
        if(id==PlumWeave)result.rgb=0x932121;
        if(id==CharcoalWeave)result.rgb=0x413d43;
        if(id==CherryWood)result.rgb=0x653020;
    }
    if(spec.shima()){
        if(id==Paint && spec.paint==Finish::Blue){result.rgb=0x1489ce;result.metal=.259;result.rough=.217;}
        if(id==Body){result.rgb=0xfdfaf0;result.metal=.237;result.rough=.208;}
        if(id==Stripe){result.rgb=0xbd9447;result.metal=.518;result.rough=.285;}
        if(id==CabMist)result.rgb=0x65daee;
        if(id==Linen)result.rgb=0xf9efdd;
        if(id==Carpet)result.rgb=0x234443;
        if(id==RiverWeave)result.rgb=0x137378;
        if(id==IvoryWeave)result.rgb=0xf4deb1;
        if(id==GoldWeave)result.rgb=0xd7bb90;
        if(id==SafflowerWeave)result.rgb=0xec6b28;
        if(id==CherryWood)result.rgb=0x904525;
    }
    if(spec.kansai()){
        if(id==Paint && spec.paint==Finish::Navy){result.rgb=0x2c398a;result.metal=.486;result.rough=.219;}
        if(id==Body){result.rgb=0x172666;result.metal=.384;result.rough=.321;}
        if(id==Linen){result.rgb=0xf5d9bd;result.rough=.781;}
        if(id==Carpet){result.rgb=0x8f7566;result.rough=.872;}
        if(id==SandWeave)result.rgb=0xd89152;
        if(id==CocoaWeave)result.rgb=0x795649;
        if(id==IvoryWeave)result.rgb=0xcfc1b3;
        if(id==GoldWeave)result.rgb=0xa56842;
    }
    if(spec.seto()){
        if(id==Paint && spec.paint==Finish::Wine){result.rgb=0xb74153;result.metal=.331;result.rough=.246;}
        if(id==Body){result.rgb=0xe7cfb1;result.metal=.367;result.rough=.237;}
        if(id==Stripe){result.rgb=0xe0aa69;result.metal=.478;result.rough=.254;}
        if(id==Carpet){result.rgb=0x74554c;result.rough=.817;}
        if(id==Linen){result.rgb=0xf7edd8;result.rough=.818;}
        if(id==Fabric){result.rgb=0xcac7af;result.rough=.856;}
    }
    if(spec.koki()){
        if(id==Carmine){result.rgb=0x822845;result.metal=.205;result.rough=.457;}
        if(id==Copper){result.rgb=0x67283b;result.metal=.253;result.rough=.529;}
        if(id==Beacon){result.rgb=0xb82032;result.metal=.215;result.rough=.247;result.glow=.109;}
        if(id==Alloy){result.rgb=0x888c90;result.metal=.377;result.rough=.538;}
        if(id==CabSlate){result.rgb=0x424851;result.metal=.46;result.rough=.593;}
    }
    if(spec.aichi()){
        if(id==Paint){result.rgb=0xe04c27;result.metal=.189;result.rough=.326;}
        if(id==Stripe){result.rgb=0xf2efdd;result.metal=.241;result.rough=.366;}
        if(id==Shell){result.rgb=0xd5d5c8;result.metal=.363;result.rough=.461;}
        if(id==Body){result.rgb=0x818889;result.metal=.34;result.rough=.494;}
        if(id==CabSlate){result.rgb=0x3d4247;result.metal=.353;result.rough=.53;}
        if(id==CabGreen){result.rgb=0x367367;result.metal=.187;result.rough=.399;}
        if(id==CabTurquoise){result.rgb=0x149c87;result.metal=.231;result.rough=.336;}
        if(id==CabBlue){result.rgb=0x1a5956;result.metal=.26;result.rough=.412;}
        if(id==Alloy){result.rgb=0x9a9b98;result.metal=.344;result.rough=.403;}
        if(id==Zinc){result.rgb=0xa5a7a5;result.metal=.377;result.rough=.44;}
        if(id==Beacon){result.rgb=0xd62b35;result.glow=.141;result.rough=.351;}
    }
    if(spec.kintaro()){
        bool mineral=spec.annaka();
        if(id==Paint){result.rgb=mineral?0xcc142d:0x9e142f;result.metal=.301;result.rough=.297;}
        if(id==Body){result.rgb=0x737883;result.metal=.323;result.rough=.413;}
        if(id==CabBlue){result.rgb=0x1b4285;result.metal=.25;result.rough=.372;}
        if(id==Shell || id==Stripe){result.rgb=0xf2ede3;result.rough=.384;result.metal=.227;}
        if(id==CabSlate){result.rgb=0x4c4b50;result.metal=.427;result.rough=.557;}
        if(id==Beacon){result.rgb=0xe84034;result.glow=.137;result.rough=.303;}
        if(id==CabTurquoise){result.rgb=0x71b1a7;result.rough=.269;result.metal=.14;}
        if(mineral){
            if(id==Carmine){result.rgb=0x994d42;result.metal=.22;result.rough=.478;}
            if(id==Copper){result.rgb=0x753d37;result.metal=.333;result.rough=.553;}
            if(id==Bronze){result.rgb=0xb36d60;result.metal=.266;result.rough=.436;}
            if(id==Zinc){result.rgb=0x9d9993;result.metal=.332;result.rough=.527;}
        }
    }
    if(spec.momotaro()){
        if(id==Paint){result.rgb=0x115cb0;result.metal=.391;result.rough=.272;}
        if(id==Body){result.rgb=0x747b82;result.metal=.281;result.rough=.414;}
        if(id==CabBlue){result.rgb=0x103872;result.metal=.254;result.rough=.31;}
        if(id==Shell || id==Stripe){result.rgb=0xf5f2e7;result.metal=.201;result.rough=.351;}
    }
    if(spec.railCargo()){
        if(id==Paint){result.rgb=0x55b6ed;result.metal=.257;result.rough=.275;}
        if(id==Body){result.rgb=0x223b79;result.metal=.315;result.rough=.38;}
        if(id==Stripe){result.rgb=0x4274b6;result.metal=.22;result.rough=.318;}
        if(id==Alloy){result.rgb=0xb3b6b9;result.metal=.571;result.rough=.399;}
        if(id==CabSlate){result.rgb=0x404b57;result.metal=.491;result.rough=.425;}
        if(id==CabBlue){result.rgb=0x315b99;result.metal=.241;result.rough=.292;}
        if(id==Shell){result.rgb=0xe7e6e1;result.metal=.337;result.rough=.402;}
    }
    if(spec.kihaPair()){
        if(id==Paint && spec.paint==Finish::Orange){result.rgb=0xd8492b;result.metal=.19;result.rough=.362;}
        if(id==Shell){result.rgb=0xe1dfc5;result.rough=.597;}
        if(id==CabGreen){result.rgb=0x477768;result.metal=.219;result.rough=.44;}
        if(id==Carpet){result.rgb=0x928c80;result.rough=.647;}
        if(id==IndigoWeave)result.rgb=0x1a4987;
        if(id==Roof){result.rgb=0x7f7c76;result.metal=.29;result.rough=.617;}
    }
    if(spec.osaka400()){
        if(id==Paint && spec.paint==Finish::Lime){result.rgb=0x12c875;result.metal=.227;result.rough=.244;}
        if(id==Body){result.rgb=0xcfd1d6;result.metal=.612;result.rough=.347;}
        if(id==Shell){result.rgb=0xeeeef2;result.rough=.455;}
        if(id==Carpet){result.rgb=0x9998a0;result.rough=.61;}
        if(id==CabBlue){result.rgb=0x203bc2;result.metal=.212;result.rough=.29;}
        if(id==CabSlate){result.rgb=0x505769;result.metal=.429;result.rough=.349;}
        if(id==CharcoalWeave)result.rgb=0x525865;
        if(id==PlumWeave)result.rgb=0xaaa9b2;
        if(id==RiverWeave)result.rgb=0x36b480;
        if(id==SandWeave)result.rgb=0xa9db32;
        if(id==GoldWeave)result.rgb=0x77bf37;
        if(id==IndigoWeave)result.rgb=0x31599c;
        if(id==LilacWeave)result.rgb=0x6093ec;
    }
    if(spec.bodySeries()==Series::Ginza){
        if(id==Stripe){result.rgb=spec.ginzaRetro()?0xaa3532:0xae2831;result.metal=.252;result.rough=.331;}
        if(id==Paint && spec.paint==Finish::Gold){result.rgb=0xffc01c;result.metal=.216;result.rough=.269;}
        if(id==Body){result.rgb=0x6d615c;result.metal=.443;result.rough=.517;}
        if(id==CabMist){result.rgb=0xf2d7d6;result.rough=.661;}
        if(id==Carpet){result.rgb=spec.ginzaRetro()?0xb15b39:0xe4cca1;result.rough=.596;}
        if(id==Shell){result.rgb=0xfff2de;result.rough=.451;}
        if(id==CamphorWood){result.rgb=0xce8c4e;result.rough=.448;}
        if(id==PersimmonWood){result.rgb=0x844224;result.rough=.386;}
        if(id==Bronze){result.rgb=0xecc479;result.metal=.563;result.rough=.248;}
        if(id==SafflowerWeave)result.rgb=spec.ginzaRetro()?0x922034:0xb61c41;
        if(id==RiverWeave)result.rgb=0x176655;
        if(id==GoldWeave)result.rgb=0xcd7830;
        if(id==DeckLamp){result.rgb=0xc1b19d;result.glow=0.;}
    }
    if(spec.yate25()){
        if(id==Paint && spec.paint==Finish::Lime){result.rgb=0x87bd53;result.metal=.149;result.rough=.316;}
        if(id==Stripe){result.rgb=0xb9c1bf;result.metal=.81;result.rough=.289;}
        if(id==Body){result.rgb=0xbbbdbc;result.metal=.67;result.rough=.351;}
        if(id==Shell){result.rgb=0xe9e4d9;result.metal=.037;result.rough=.557;}
        if(id==Seal){result.rgb=0x202429;result.metal=.147;result.rough=.314;}
        if(id==Linen){result.rgb=0xeae8d9;result.rough=.658;}
        if(id==Carpet){result.rgb=0xa89176;result.rough=.446;}
        if(id==CocoaWeave){result.rgb=0x98253d;result.rough=.86;}
        if(id==GoldWeave){result.rgb=0xc66e55;result.rough=.873;}
        if(id==IndigoWeave){result.rgb=0x494557;result.rough=.867;}
        if(id==SafflowerWeave){result.rgb=0x942444;result.rough=.85;}
    }
    if(spec.t101()){
        if(id==Paint && spec.paint==Finish::Orange){result.rgb=0xec581e;result.metal=.179;result.rough=.301;}
        if(id==Shell){result.rgb=0xded3bb;result.rough=.457;result.metal=.073;}
        if(id==Seal){result.rgb=0x181922;result.metal=.184;result.rough=.431;}
        if(id==Linen){result.rgb=0xeee7d6;result.rough=.611;}
        if(id==Body){result.rgb=0x9b9692;result.rough=.589;result.metal=.217;}
        if(id==Carpet){result.rgb=0x927253;result.rough=.633;}
        if(id==CocoaWeave){result.rgb=0x743e2a;result.rough=.862;}
        if(id==GoldWeave){result.rgb=0xb98c69;result.rough=.862;}
        if(id==IndigoWeave){result.rgb=0x585467;result.rough=.827;}
        if(id==SafflowerWeave){result.rgb=0xb23048;result.rough=.84;}
    }
    if(spec.yate70()){
        if(id==Paint && spec.paint==Finish::Lime){result.rgb=0x87b753;result.metal=.185;result.rough=.337;}
        if(id==Shell){result.rgb=0xb6c8b8;result.rough=.413;result.metal=.081;}
        if(id==Linen){result.rgb=0xebe7ca;result.rough=.614;}
        if(id==Body){result.rgb=0x9da399;result.rough=.651;result.metal=.223;}
        if(id==Carpet){result.rgb=0x946f50;result.rough=.509;}
        if(id==IndigoWeave){result.rgb=0x233858;result.rough=.801;}
        if(id==RiverWeave){result.rgb=0x214385;result.rough=.821;}
        if(id==CabGreen){result.rgb=0x376c61;result.metal=.271;}
    }
    if(spec.osakaLoop()){
        if(id==Paint && spec.paint==Finish::Orange){result.rgb=0xff591e;result.metal=.238;}
        if(id==Enamel){result.rgb=0xd8dbe2;result.metal=.495;result.rough=.257;}
        if(id==Seal){result.rgb=0x1d252e;result.metal=.234;result.rough=.231;}
        if(id==Carmine){result.rgb=0xed7f9e;result.metal=.183;}
        if(id==Carpet){result.rgb=0x636762;result.rough=.757;}
    }
    if(spec.series==Series::Kamome){
        if(id==Body || id==Stripe){result.metal=.279;result.rough=.208;}
        if(id==CharcoalWeave)result.rgb=0x544e48;
        if(id==RiverWeave)result.rgb=0x707449;
        if(id==IvoryWeave)result.rgb=0xc19d78;
        if(id==GoldWeave)result.rgb=0xd4a626;
        if(id==SandWeave)result.rgb=0xbfb3a5;
        if(id==Plaster)result.rgb=0xeee4d8;
        if(id==Oak){result.rgb=0xe2b679;result.rough=.465;}
        if(id==Timber){result.rgb=0xc78946;result.rough=.659;}
        if(id==Carpet)result.rgb=0x4b4540;
    }
    if(spec.series==Series::RailStar){
        if(id==Paint){result.metal=.48;result.rough=.219;}
        if(id==CabSlate){result.rgb=0x30313e;result.metal=.391;result.rough=.231;}
        if(id==IndigoWeave)result.rgb=0x3e4663;
        if(id==CocoaWeave)result.rgb=0x927261;
        if(id==GoldWeave)result.rgb=0xb59b68;
        if(id==SandWeave)result.rgb=0x87745f;
        if(id==Oak){result.rgb=0xc6874f;result.rough=.384;}
        if(id==IvoryWeave)result.rgb=0xfffcf1;
        if(id==Plaster)result.rgb=0xeee6db;
        if(id==CabMist)result.rgb=0xb6b1a1;
        if(id==Console)result.rgb=0x67666a;
    }
    if(spec.maxSet()){
        // P12 still wore the original gold band when P20 turned pink.
        if(id==Safflower)result.rgb=0xffc534;
        if(id==Stripe && spec.maxPair())result.rgb=profile(Series::MaxE4).trim;
        if(id==Paint && spec.e1() && spec.paint==Finish::Blue)result.rgb=0xa6bdc7;
        if(id==RiverWeave)result.rgb=spec.e1()?0x222f58:0x41614f;
        if(id==CharcoalWeave)result.rgb=spec.e1()?0x646e84:0x304b99;
        if(id==IndigoWeave)result.rgb=spec.e1()?0x305b86:0x2a418a;
        if(id==CocoaWeave)result.rgb=spec.e1()?0x8d7867:0xac7967;
        if(id==PlumWeave)result.rgb=spec.e1()?0x954361:0x905a52;
        if(id==IvoryWeave)result.rgb=0xfcf6ea;
        if(id==GoldWeave)result.rgb=0xefcb56;
        if(id==Oak)result.rgb=spec.e1()?0x836044:0xae835c;
        if(id==Carpet)result.rgb=spec.e1()?0x51484b:0x575959;
        if(id==CabMist)result.rgb=0xc4bfb3;
        if(id==Console)result.rgb=0x746865;
        if(id==Plaster)result.rgb=0xece4d6;
        if(id==CabBlue)result.rgb=0x263d84;
        if(id==CabGreen)result.rgb=0x377353;
    }
    if(spec.k47()){
        if(id==IndigoWeave)result.rgb=0x185744;
        if(id==CocoaWeave)result.rgb=0xc39962;
        if(id==GoldWeave)result.rgb=0x88a57a;
        if(id==IvoryWeave)result.rgb=0xf9f5ec;
        if(id==Carpet)result.rgb=0x786058;
        if(id==SandWeave)result.rgb=0x615c55;
        if(id==CabMist)result.rgb=0xb9ae9f;
        if(id==Plaster)result.rgb=0xefe7d6;
        if(id==Console)result.rgb=0x73675e;
    }
    if(spec.j21()){
        if(id==CocoaWeave)result.rgb=0xa98872;
        if(id==GoldWeave)result.rgb=0x614936;
        if(id==Carpet)result.rgb=0x70644a;
        if(id==SandWeave)result.rgb=0x957153;
        if(id==Plaster)result.rgb=0xf0e8d9;
        if(id==Console)result.rgb=0x6b625e;
        if(id==CabMist)result.rgb=0xc7baa5;
        if(id==IvoryWeave)result.rgb=0xfcfcf9;
        if(id==Oak)result.rgb=0xe8b77d;
        if(id==Timber)result.rgb=0xb67c4a;
    }
    if(spec.c37()){
        if(id==IndigoWeave)result.rgb=0x466395;
        if(id==CocoaWeave)result.rgb=0x654b38;
        if(id==Carpet)result.rgb=0x925546;
        if(id==SandWeave)result.rgb=0xb78d5e;
        if(id==Console)result.rgb=0x646269;
        if(id==IvoryWeave)result.rgb=0xfff9e7;
        if(id==CabTurquoise){result.rgb=0x07954a;result.rough=.29;}
        if(id==Plaster)result.rgb=0xece3d8;
        if(id==Timber)result.rgb=0x995f41;
        if(id==CabMist)result.rgb=0xc1bdb9;
    }
    if(spec.supreme()){
        if(id==IndigoWeave)result.rgb=0x174f9e;
        if(id==CocoaWeave)result.rgb=0x483332;
        if(id==Carmine){result.rgb=0x683f4a;result.rough=.687;}
        if(id==Plaster){result.rgb=0xe7e1d9;result.rough=.548;}
        if(id==Linen)result.rgb=0xfffdf8;
        if(id==Carpet)result.rgb=0x564a46;
        if(id==SandWeave)result.rgb=0x8f806d;
        if(id==Timber)result.rgb=0x916c58;
    }
    if(spec.hayabusa()){
        if(id==Plaster){result.rgb=0xe7d8bd;result.rough=.574;}
        if(id==Linen)result.rgb=0xf9f9f5;
        if(id==Carmine){result.rgb=0xab2227;result.rough=.527;}
        if(id==Timber){result.rgb=0x553633;result.rough=.543;}
        if(id==CharcoalWeave)result.rgb=0x54565d;
        if(id==CocoaWeave)result.rgb=0xa88060;
        if(spec.series==Series::H5){
            if(id==Plaster)result.rgb=0xefe5d7;
            if(id==CharcoalWeave)result.rgb=0x544e50;
            if(id==Timber)result.rgb=0x422b27;
        }
    }
    if(id==Carpet && spec.tsubame())result.rgb=0xc7b48f;
    if(id==Fabric && yamanote(spec))result.rgb=0x65a936;
    if(kagayakiSet(spec)){
        if(id==Fabric)result.rgb=0x932c45;
        if(id==Carmine){result.rgb=0x69212f;result.metal=.03;result.rough=.759;}
    }
    if(firstHikari(spec)){
        if(id==Fabric)result.rgb=0x2f537d;
        if(id==Carmine){result.rgb=0xb5232b;result.metal=.08;result.rough=.622;}
    }
    if(spec.series==Series::Chuo){
        if(id==Paint && spec.paint==Finish::Orange)result.rgb=0xf97915;
        if(id==Stripe){result.rgb=0xf97915;result.rough=.351;}
        if(id==Fabric)result.rgb=0xa63c31;
        if(id==Carmine){result.rgb=0x49385d;result.rough=.838;result.metal=.013;}
        if(id==PlumWeave)result.rgb=0x752441;
        if(id==IvoryWeave)result.rgb=0x9d9da9;
        if(id==Carpet){result.rgb=0x853438;result.rough=.339;}
        if(id==Timber)result.rgb=0x533428;
    }
    if(id==Paint && spec.series==Series::E233 && spec.paint==Finish::Orange)result.rgb=0xf2771d;
    if(shonan(spec)){
        if(id==Fabric)result.rgb=0x273e82;
        if(id==Carmine){result.rgb=0x96204f;result.rough=.83;result.metal=.02;}
    }
    if(id==Carmine && grandHikariSet(spec)){
        result.rgb=0x7a2431;
        result.metal=.05;
        result.rough=.72;
    }
    if(id==Stripe && spec.bodySeries()==Series::E5 && spec.paint!=Finish::Jade)
        result.rgb=spec.paint==Finish::Blue?0x79e6f0:0xdaa94e;
    return result;
}
size_t Model::triangles() const {
    size_t total=0;for(auto& pair:meshes)total+=pair.second.indices.size()/3;return total;
}
void Model::smooth(Surface s,V a,V b,V c,V d,V na,V nb,V nc,V nd){
    auto& mesh=meshes[s];auto start=uint32_t(mesh.vertices.size());
    auto add=[&](V v,V n,double u,double w) {mesh.vertices.push_back({float(v.x),float(v.y),float(v.z),
        float(n.x),float(n.y),float(n.z),float(u),float(w)});};
    double u=(b-a).norm()*.5,v=(d-a).norm()*.5;
    add(a,na,0,0);add(b,nb,u,0);add(c,nc,u,v);add(d,nd,0,v);
    mesh.indices.insert(mesh.indices.end(),{start,start+1,start+2,start,start+2,start+3});
}
void Model::triangle(Surface s,V a,V b,V c){
    V n=(b-a).cross(c-a).unit();
    auto& mesh=meshes[s];
    uint32_t start=uint32_t(mesh.vertices.size());
    auto add=[&](V v,float u,float w){
        mesh.vertices.push_back({float(v.x),float(v.y),float(v.z),float(n.x),float(n.y),float(n.z),u,w});
    };
    add(a,0,0);add(b,float((b-a).norm()*.5),0);add(c,0,float((c-a).norm()*.5));
    mesh.indices.insert(mesh.indices.end(),{start,start+1,start+2});
}
// Rigid subassemblies share their parent's material batches. Transform
// normals in the same orthonormal basis without translating them.
// Tangent patches on the six faces of a rounded rectangular cushion.
// The radii can differ so a flat head pillow still has generous corners.
void upholster(Model& m,Surface finish,V center,V half,V radius,bool fine){
    const int steps=fine?2:1;
    const int span=2*steps+1;
    const V inner=half-radius;
    const V axes[]={{1,0,0},{0,1,0},{0,0,1}};
    const double a[]={inner.x,inner.y,inner.z},r[]={radius.x,radius.y,radius.z};
    struct Point {V p,n;};
    for(int j=0;j<3;++j)for(double sign:{-1.,1.}){
        int u=(j+1)%3,v=(j+2)%3;
        if(sign<0)std::swap(u,v);
        auto sample=[&](int b,int c){
            V offset=axes[j]*(sign*a[j])+axes[u]*(b<=steps?-a[u]:a[u])+axes[v]*(c<=steps?-a[v]:a[v]);
            auto t=[&](int i){return (i-steps-int(i>steps))/double(steps);};
            V n=(axes[j]*sign+axes[u]*t(b)+axes[v]*t(c)).unit();
            return Point{center+offset+V{n.x*r[0],n.y*r[1],n.z*r[2]},
                V{n.x/r[0],n.y/r[1],n.z/r[2]}.unit()};
        };
        for(int b=0;b<span;++b)for(int c=0;c<span;++c){
            auto p=sample(b,c),q=sample(b+1,c),s=sample(b+1,c+1),w=sample(b,c+1);
            m.smooth(finish,p.p,q.p,s.p,w.p,p.n,q.n,s.n,w.n);
        }
    }
}

void Model::mount(const Model& part,const Frame& axes){
    for(auto& lamp:part.lamps)
        lamps.push_back({axes.point(lamp.center),lamp.radius,axes.point(lamp.normal)-axes.origin});
    for(auto& [key,source]:part.meshes){
        auto& target=meshes[key];
        uint32_t base=uint32_t(target.vertices.size());
        for(auto& v:source.vertices){
            auto p=axes.point({v.x,v.y,v.z});
            auto n=axes.forward*v.nx+axes.left*v.ny+axes.up*v.nz;
            target.vertices.push_back({float(p.x),float(p.y),float(p.z),
                                       float(n.x),float(n.y),float(n.z),v.u,v.v});
        }
        for(auto index:source.indices)target.indices.push_back(base+index);
    }
}
void Model::quad(Surface s,V a,V b,V c,V d) {
    V n=(b-a).cross(d-a).unit();smooth(s,a,b,c,d,n,n,n,n);
}
// Corners in texture order, starting at top left and moving down first.
void Model::decal(Surface surface,V a,V b,V c,V d,double u0,double v0,double u1,double v1){
    quad(surface,a,b,c,d);
    auto& vertices=meshes[surface].vertices;
    auto* q=vertices.data()+vertices.size()-4;
    q[0].u=q[1].u=float(u0);q[2].u=q[3].u=float(u1);
    q[0].v=q[3].v=float(v0);q[1].v=q[2].v=float(v1);
}
void roundSpeedometer(Model& m,const Spec& spec,V gauge){
    m.tube(Silver,gauge+V{.01,0,0},gauge+V{.07,0,0},.142,64);
    m.tube(Rubber,gauge+V{.007,0,0},gauge+V{.012,0,0},.134,64);
    // A circular dial sits behind the independent physical needle. The
    // fascia and labels share a material with the three LCD cutouts.
    instrumentFace(m,gauge+V{.006,0,0},.133,896,dialRange(spec)==400?128:384,127.49);
    for(int mark=0;mark<=40;mark++){
        double angle=speedAngle(mark*dialRange(spec)/40./3.6,spec);
        V radial{0,std::sin(angle),std::cos(angle)};
        V center=gauge+V{.004,0,0};
        m.beam(mark>33?RedLight:Light,center+radial*(mark%4?.114:.099),center+radial*.126,.003,.003);
    }
}
void instrumentFace(Model& m,V center,double radius,double u,double v,double pixels){
    // Pair the top and bottom halves to keep the printed dial circular and
    // stay inside the selected tile, including at the cardinal points.
    auto point=[&](double a,int side){
        return center+V{0,radius*std::cos(a),side*radius*std::sin(a)};
    };
    for(int k=0;k<48;k++){
        const double a=(k+.001)*pi/48.,b=(k+.999)*pi/48.;
        m.quad(Panel,point(a,1),point(a,-1),point(b,-1),point(b,1));
        auto& vertices=m.meshes[Panel].vertices;
        for(size_t j=vertices.size()-4;j<vertices.size();j++){
            auto& vertex=vertices[j];
            vertex.u=float((u-pixels*(vertex.y-center.y)/radius)/1024.);
            vertex.v=float((v-pixels*(vertex.z-center.z)/radius)/512.);
        }
    }
}
static void block(Model& m,Surface s,V o,V a,V b,V c) {
    auto pair=[&](V x,V y,V z){
        m.quad(s,o+z-x-y,o+z+x-y,o+z+x+y,o+z-x+y);
        m.quad(s,o-z+x-y,o-z-x-y,o-z-x+y,o-z+x+y);
    };
    pair(a,b,c);pair(b,c,a);pair(c,a,b);
}
void Model::box(Surface s,V p,V size){
    block(*this,s,p,{size.x*.5,0,0},{0,size.y*.5,0},{0,0,size.z*.5});
}
void Model::beam(Surface s,V from,V to,double width,double depth) {
    V dir=(to-from).unit(),perp=(std::abs(dir.z)<.999?V{0,0,1}:V{1,0,0}).cross(dir).unit();
    block(*this,s,(from+to)*.5,(to-from)*.5,perp*(width*.5),dir.cross(perp)*(depth*.5));
}
void Model::tube(Surface s,V from,V to,double radius,int steps){
    V dir=(to-from).unit(),a=(std::abs(dir.z)<.999?V{0,0,1}:V{1,0,0}).cross(dir).unit(),b=dir.cross(a);
    auto radial=[&](int i){double angle=2*pi*i/steps;return a*std::cos(angle)+b*std::sin(angle);};
    for(int i=0;i<steps;i++){
        V n=radial(i),k=radial(i+1),p=n*radius,q=k*radius;
        smooth(s,from+p,from+q,to+q,to+p,n,k,k,n);
    }
    // End caps use triangle fans.
    auto& mesh=meshes[s];
    for(int end:{-1,1}){
        V o=end<0?from:to,n=dir*end;
        uint32_t offset=uint32_t(mesh.vertices.size());
        for(int i=-1;i<steps;i++) {
            V p=i<0?o:o+radial(i*end)*radius;
            mesh.vertices.push_back({float(p.x),float(p.y),float(p.z),float(n.x),float(n.y),float(n.z),0,0});
            if(i>=0)mesh.indices.insert(mesh.indices.end(),{offset,offset+i+1,offset+(i+1)%steps+1});
        }
    }
}
}
