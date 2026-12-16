#include "Design.h"
#include "SketchWeights.h"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <map>
#include <sstream>
#include <utility>

namespace rail {
bool valid(const Spec& s) {
    return s.version==2 && known(s.series) && !s.kihaPair() && int(s.paint)>=0 && s.paint<Finish::Count && s.noseCm>=s.minNose() &&
        s.noseCm<=s.maxNose() && s.cars>=2 && s.cars<=4 && s.speedKmh>=60 && s.speedKmh<=500;
}
std::string encode(const Spec& s) {
    if (!valid(s)) return {};
    return "{\"version\":2,\"series\":"+std::to_string(int(s.series))+",\"paint\":"+std::to_string(int(s.paint))+",\"noseCm\":"+std::to_string(s.noseCm)+
           ",\"cars\":"+std::to_string(s.cars)+",\"speedKmh\":"+std::to_string(s.speedKmh)+"}\n";
}
// Closed JSON subset. Reject unknown/duplicate fields, floats, leading zeros and trailing bytes.
bool decode(std::string_view input, Spec& out) {
    if(input.size()>512) return false;
    auto skip=[&] { while (!input.empty() && std::string_view(" \r\t\n").find(input.front())!=std::string_view::npos) input.remove_prefix(1); };
    auto take=[&](char c) { skip(); if(input.empty()||input.front()!=c) return false; input.remove_prefix(1);return true; };
    if(!take('{')) return false;
    std::map<std::string,int> fields;
    for(int i=0;i<6;++i) {
        skip();
        if(!input.empty()&&input.front()=='}') break;
        if((i && !take(',')) || !take('"')) return false;
        auto end=input.find('"');
        if(end==input.npos) return false;
        std::string key(input.substr(0,end));input.remove_prefix(end+1);
        if (!take(':')) return false;
        skip();
        if(input.empty()||input.front()<'0'||input.front()>'9') return false;
        int value=0;
        auto number=std::from_chars(input.data(),input.data()+input.size(),value);
        if(number.ec!=std::errc{} || (input.front()=='0' && number.ptr!=input.data()+1)) return false;
        input.remove_prefix(number.ptr-input.data());
        if(!fields.emplace(key,value).second) return false;
    }
    if(!take('}')) return false;
    skip();
    if(!input.empty()||!fields.count("paint")) return false;
    for(auto key:{"version","noseCm","cars","speedKmh"})if(!fields.count(key))return false;
    bool legacy=fields["version"]==1;
    if(legacy){
        if(fields.size()!=5 || fields["paint"]>6)return false;
    }else if(fields["version"]!=2 || fields.size()!=6 || !fields.count("series"))return false;
    Spec candidate{2,Finish(fields["paint"]),fields["noseCm"],fields["cars"],fields["speedKmh"],
                   legacy?Series::E5:Series(fields["series"])};
    if(!valid(candidate)) return false;
    out=candidate; return true;
}
namespace {
struct Example { const char* sample; int label; };
constexpr Example examples[]={
    {"jade",0},{"green",0},{"teal",0},{"turquoise",0},{"emerald",0},{"aqua",0},{"mint",0},
    {"blue",1},{"navy",15},{"sapphire",1},{"ocean",1},{"sky",1},{"cobalt",1},
    {"red",2},{"crimson",2},{"ruby",2},{"scarlet",2},{"cherry",2},
    {"yellow",3},{"gold",3},{"golden",3},{"sunshine",3},{"orange",8},{"lime",7},{"wine",9},
    {"white",4},{"pearl",4},{"snow",4},{"silver",4},{"ivory",4},
    {"purple",5},{"violet",5},{"lavender",5},{"grape",5},
    {"black",6},{"graphite",6},{"gray",6},{"grey",6},{"charcoal",6},
    {"long",10},{"longer",10},{"stretched",10},{"pointy",10},{"sleek",10},{"sharp",10},{"needle",10},
    {"short",11},{"shorter",11},{"round",11},{"rounded",11},{"snub",11},{"blunt",11},
    {"normal",12},{"medium",12},{"standard",12},{"fast",13},{"faster",13},{"speedy",13},{"slow",14},{"slower",14}
};
// Instance-based classifier. Use Damerau edit similarity with a margin for ambiguous labels.
int predict(const std::string& word) {
    int best=10, label=-1;
    if(word.empty()||word.size()>16) return -1;
    for(auto sample:examples) {
        std::string_view x=sample.sample;
        int d[17][17]{};
        for(int i=0;i<=int(word.size());++i) d[i][0]=i;
        for(int j=0;j<=int(x.size());++j) d[0][j]=j;
        for(int i=1;i<=int(word.size());++i) for(int j=1;j<=int(x.size());++j) {
            int cost=word[i-1]!=x[j-1];
            d[i][j]=std::min({d[i-1][j]+1,d[i][j-1]+1,d[i-1][j-1]+cost});
            if(i>1 && j>1 && word[i-1]==x[j-2] && word[i-2]==x[j-1]) d[i][j]=std::min(d[i][j],1+d[i-2][j-2]);
        }
        int dist=d[word.size()][x.size()];
        if(dist<best){best=dist;label=sample.label;}
        else if(dist==best && label!=sample.label) label=-1;
    }
    return best==0 || (word.size()>=4 && best==1) ? label : -1;
}
}
Proposal LocalDesigner::interpret(std::string_view prompt,Spec s) const {
    const Proposal miss{s,"Try blue, a long nose, or four cars."};
    if(prompt.empty()||prompt.size()>256||!valid(s)) return miss;
    std::string raw;
    for(unsigned char c:prompt) raw+=c>='A'&&c<='Z'?char(c+32):((c>='a'&&c<='z')||(c>='0'&&c<='9'))?char(c):' ';
    std::istringstream stream(raw);
    std::vector<std::string> words;
    for(std::string token; stream>>token;) words.push_back(token);
    // Match a known series before applying any overrides, regardless of word order.
    bool hit=false;
    const std::pair<std::string_view,Series> aliases[]={
        {"nankai 50000",Series::Rapit},{"rapi t",Series::Rapit},{"rapit",Series::Rapit},
        {"odakyu 7000",Series::LSE},{"lse",Series::LSE},
        {"east i",Series::E926},{"e926",Series::E926},
        {"odakyu 50000",Series::VSE},{"vse",Series::VSE},{"odakyu 70000",Series::GSE},{"gse",Series::GSE},
        {"kintetsu 50000",Series::Shimakaze},{"shimakaze",Series::Shimakaze},{"hinotori",Series::Hinotori},
        {"80000",Series::Hinotori},{"spacia x",Series::Spacia},{"spacia",Series::Spacia},
        {"laview",Series::Laview},{"skyliner",Series::Skyliner},{"saphir",Series::Saphir},{"odoriko",Series::Saphir},
        {"seven stars",Series::SevenStars},{"shiki shima",Series::ShikiShima},{"shikishima",Series::ShikiShima},{"mizukaze",Series::Mizukaze},
        {"annaka",Series::Annaka},{"eh500 21",Series::Annaka},{"momotaro",Series::EF210},{"kintaro",Series::EH500},{"dd51",Series::DD51},{"super rail cargo",Series::M250},
        {"58654",Series::Hitoyoshi},{"hitoyoshi",Series::Hitoyoshi},
        {"c58 363",Series::Paleo},{"c58363",Series::Paleo},{"paleo",Series::Paleo},
        {"c58 239",Series::Ginga},{"c58239",Series::Ginga},{"ginga",Series::Ginga},
        {"d51 200",Series::Yamaguchi},{"d51200",Series::Yamaguchi},{"yamaguchi",Series::Yamaguchi},
        {"d51 498",Series::Gunma},{"d51498",Series::Gunma},
        {"degoichi",Series::D51},{"ginza retro",Series::GinzaRetro},{"ginza",Series::Ginza},{"metro 1000",Series::Ginza},
        {"osaka loop",Series::Loop323},{"osaka",Series::Osaka},
        {"400 series tsubasa",Series::Tsubasa400},{"400 shinkansen",Series::Tsubasa400},
        {"400 tsubasa",Series::Tsubasa400},{"tsubasa 400",Series::Tsubasa400},
        {"tsubame",Series::Bullet800},{"e3",Series::E3},{"tsubasa",Series::E8},
        {"yamabiko",Series::E2},{"asama",Series::E2},
        {"hayabusa",Series::E5},{"e5",Series::E5},{"komachi",Series::E6},{"e6",Series::E6},
        {"rail star",Series::RailStar},{"700 7000",Series::RailStar},{"n700s 8000",Series::Kamome},
        {"kagayaki",Series::E7},{"e7",Series::E7},{"nozomi",Series::N700S},{"n700s",Series::N700S},
        {"n700",Series::N700S},{"dr yellow",Series::Doctor},{"doctor yellow",Series::Doctor},{"923 series",Series::Doctor},
        {"0 shinkansen",Series::Zero},{"zero series",Series::Zero},{"series 0",Series::Zero},{"0 series",Series::Zero},{"hikari",Series::Zero},
        {"500 shinkansen",Series::Jet500},{"500 series",Series::Jet500},{"series 500",Series::Jet500},{"kodama",Series::Jet500},
        {"max16",Series::MaxTwin},{"max toki tanigawa",Series::MaxTwin},{"toki",Series::MaxTwin},{"tanigawa",Series::MaxTwin},
        {"e4",Series::MaxE4},{"double decker",Series::MaxE4},{"max",Series::MaxE4},
        {"yamanote",Series::E235},{"e235",Series::E235},{"commuter",Series::E235},
        {"e233 0",Series::Chuo},{"shonan",Series::E233},{"e233",Series::E233},{"e353",Series::E353},{"azusa",Series::E353},{"kaiji",Series::E353},{"narita",Series::E259},{"airport",Series::E259},
        {"white sonic",Series::WhiteSonic},{"sonic",Series::WhiteSonic},
        {"e259",Series::E259},{"nex",Series::E259},{"kiha40",Series::KiHa40},{"kiha 40",Series::KiHa40},{"diesel",Series::KiHa40},
        {"sunrise",Series::Sunrise},{"sleeper",Series::Sunrise},{"steam",Series::D51},{"freight",Series::EF210}
    };
    std::string sentence=" ";
    for(const auto& token:words)sentence+=token+" ";
    // Exact model codes take precedence over broad words such as "diesel".
    // A number followed by a unit is a requested speed or length.
    for(int i=0;i<fleetSize && !hit;i++){
        // Hyphenated subseries names are split during tokenization.
        if(Series(i)==Series::EH500 && (sentence.find(" eh500 21 ")!=std::string::npos ||
                                      sentence.find(" annaka ")!=std::string::npos))continue;
        if(Series(i)==Series::Bullet700 && (sentence.find(" 700 7000 ")!=std::string::npos ||
                                         sentence.find(" rail star ")!=std::string::npos))continue;
        if(Series(i)==Series::N700S && (sentence.find(" n700s 8000 ")!=std::string::npos ||
                                      sentence.find(" kamome ")!=std::string::npos))continue;
        if(Series(i)==Series::C58 && (sentence.find(" c58 239 ")!=std::string::npos ||
                                      sentence.find(" c58 363 ")!=std::string::npos ||
                                      sentence.find(" paleo ")!=std::string::npos ||
                                      sentence.find(" ginga ")!=std::string::npos))continue;
        if(Series(i)==Series::D51 && (sentence.find(" d51 200 ")!=std::string::npos ||
                                    sentence.find(" d51 498 ")!=std::string::npos ||
                                    sentence.find(" gunma ")!=std::string::npos))continue;
        if(Series(i)==Series::E233 && (sentence.find(" e233 0 ")!=std::string::npos ||
                                     sentence.find(" chuo rapid ")!=std::string::npos))continue;
        std::string code=profile(Series(i)).code;
        for(char& ch:code)if(ch>='A' && ch<='Z')ch+=32;
        for(size_t k=0;k<words.size();k++){
            if(words[k]!=code)continue;
            if(code.find_first_not_of("0123456789")==std::string::npos && words.size()>1){
                auto before=k?words[k-1]:"",after=k+1<words.size()?words[k+1]:"";
                if(after!="series" && before!="series" && after!="class" && before!="class" &&
                   after!="shinkansen" && before!="jnr" && before!="jr" && after!="express")continue;
            }
            if(s.series!=Series(i))s=preset(Series(i));
            hit=true;break;
        }
    }
    if(!hit)for(auto [term,id]:aliases){
        std::string pattern=" "+std::string(term)+" ";
        if(sentence.find(pattern)==std::string::npos)continue;
        if(s.series!=id)s=preset(id);
        hit=true;
        break;
    }
    for(size_t i=0;i<words.size();++i) {
        auto& word=words[i];
        std::string next=i+1<words.size()?words[i+1]:"";
        if(word=="no" || word=="not" || word=="without") return {s,"Tell me what to add instead."};
        if(word=="double" && next=="decker")continue;
        if(word=="white" && next=="sonic")continue;
        if(word=="twice" || word=="double"){s.cars=std::min(4,s.cars*2);hit=true;continue;}
        int n=word=="two"?2:word=="three"?3:word=="four"?4:0;
        if(word.front()>='0' && word.front()<='9') {
            auto result=std::from_chars(word.data(),word.data()+word.size(),n);
            if(result.ec!=std::errc{}) return miss;
            if(result.ptr!=word.data()+word.size()) next=word.substr(size_t(result.ptr-word.data()));
        }
        if(n || word=="0") {
            if(next=="cars"||next=="coaches"||next=="carriages"||next=="car"){s.cars=n;hit=true;}
            else if(next=="km"||next=="kmh"||next=="kph"||next=="kilometers"){s.speedKmh=n;hit=true;}
            else if(next=="m"||next=="meter"||next=="meters"){if(n>14) return miss;s.noseCm=n*100;hit=true;}
            continue;
        }
        // The inspection train's name is one letter away from "fast".
        if(s.series==Series::E926 && word=="east" && next=="i")continue;
        int label=predict(word);
        if(label<0) continue;
        hit=true;
        if(label==15) s.paint=Finish::Navy;
        else if(label<10) s.paint=Finish(label);
        else if(label==10) s.noseCm=i && (words[i-1]=="really" || words[i-1]=="very") ? s.maxNose():s.maxNose()-(s.maxNose()-s.minNose())/6;
        else if(label==11) s.noseCm=s.minNose()+25;
        else if(label==12) s.noseCm=s.type().noseCm;
        else if(label==13) s.speedKmh=450;
        else if(label==14) s.speedKmh=100;
    }
    if(!hit) return miss;
    if(!valid(s)) return {s,"Check this model’s nose length, car count (2–4) and speed (60–500)."};
    return {s,{}};
}
Proposal LocalDesigner::sketch(const std::vector<uint32_t>& pixels,int w,int h,Spec base) const {
    const Proposal miss{base,"Draw one wide train on white paper, facing right."};
    if(w<32||h<16||w>4096||h>4096||pixels.size()!=size_t(w*h)||!valid(base)) return miss;
    std::vector<int> top(w,h);
    int left=w,right=0,low=0,high=h,ink=0;
    double r=0,g=0,b=0,num=0;
    for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
        unsigned p=pixels[y*w+x]; int red=(p>>16)&255, green=(p>>8)&255, blue=p&255;
        int bright=std::max({red,green,blue}), chroma=bright-std::min({red,green,blue});
        if(bright>155 && chroma<55) continue;
        ++ink; top[x]=std::min(top[x],y);
        left=std::min(left,x);right=std::max(right,x);low=std::max(low,y);high=std::min(high,y);
        if(chroma>55){r+=red;g+=green;b+=blue;num++;}
    }
    const int width=right-left+1,height=low-high+1;
    if(width<32 || height<6 || width<height*1.5 || ink<width) return miss;
    // Pool the leading 62% of the silhouette into the same 16 bins used in training.
    double features[17]={1.};
    int counts[17]={};
    int coverage=0;
    for(int x=right;x>=left;--x){
        int bucket=1+int((right-x)*16/(.62*width));
        if(bucket>16)break;
        if(top[x]<h){
            features[bucket]+=double(top[x]-high)/height;
            counts[bucket]++;coverage++;
        }
    }
    if(coverage<.34*width)return miss;
    for(int i=1;i<=16;i++)features[i]=counts[i]?features[i]/counts[i]:i==1?0.:features[i-1];
    double estimate=sketch_model::output[0];
    for(int k=0;k<10;k++){
        double activation=0;
        for(int i=0;i<17;i++)activation+=features[i]*sketch_model::hidden[k][i];
        estimate+=std::tanh(activation)*sketch_model::output[k+1];
    }
    double fraction=std::clamp(.5+.5*estimate,0.,1.);
    base.noseCm=std::clamp(int(std::lround((base.minNose()+(base.maxNose()-base.minNose())*fraction)/25.))*25,
                           base.minNose(),base.maxNose());
    if(num>ink*.015) {
        double best=1e10;
        for(size_t i=0;i<colors.size();i++) {
            auto c=colors[i];
            double error=std::pow((c>>16)-r/num,2)+std::pow(((c>>8)&255)-g/num,2)+std::pow((c&255)-b/num,2);
            if(error<best){best=error;base.paint=Finish(i);}
        }
    }
    return {base,{}};
}
}
