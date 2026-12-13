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
    return s.version==1 && int(s.paint)>=0 && s.paint<Finish::Count && s.noseCm>=600 &&
        s.noseCm<=1450 && s.cars>=2 && s.cars<=4 && s.speedKmh>=60 && s.speedKmh<=500;
}
std::string encode(const Spec& s) {
    if (!valid(s)) return {};
    return "{\"version\":1,\"paint\":"+std::to_string(int(s.paint))+",\"noseCm\":"+std::to_string(s.noseCm)+
           ",\"cars\":"+std::to_string(s.cars)+",\"speedKmh\":"+std::to_string(s.speedKmh)+"}\n";
}
// Closed JSON subset. Reject unknown/duplicate fields, floats, leading zeros and trailing bytes.
bool decode(std::string_view input, Spec& out) {
    if(input.size()>512) return false;
    auto skip=[&] { while (!input.empty() && std::string_view(" \r\t\n").find(input.front())!=std::string_view::npos) input.remove_prefix(1); };
    auto take=[&](char c) { skip(); if(input.empty()||input.front()!=c) return false; input.remove_prefix(1);return true; };
    if(!take('{')) return false;
    std::map<std::string,int> fields;
    for(int i=0;i<5;++i) {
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
    Spec candidate{fields["version"],Finish(fields["paint"]),fields["noseCm"],fields["cars"],fields["speedKmh"]};
    if(!valid(candidate)) return false;
    out=candidate; return true;
}
namespace {
struct Example { const char* sample; int label; };
constexpr Example examples[]={
    {"jade",0},{"green",0},{"teal",0},{"turquoise",0},{"emerald",0},{"aqua",0},{"mint",0},
    {"blue",1},{"navy",1},{"sapphire",1},{"ocean",1},{"sky",1},{"cobalt",1},
    {"red",2},{"crimson",2},{"ruby",2},{"scarlet",2},{"cherry",2},
    {"yellow",3},{"gold",3},{"golden",3},{"sunshine",3},{"orange",3},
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
    bool hit=false;
    for(size_t i=0;i<words.size();++i) {
        auto& word=words[i];
        std::string next=i+1<words.size()?words[i+1]:"";
        if(word=="no" || word=="not" || word=="without") return {s,"Tell me what to add instead."};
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
        int label=predict(word);
        if(label<0) continue;
        hit=true;
        if(label<7) s.paint=Finish(label);
        else if(label==10) s.noseCm=i && (words[i-1]=="really" || words[i-1]=="very") ? 1450:1300;
        else if(label==11) s.noseCm=650;
        else if(label==12) s.noseCm=1050;
        else if(label==13) s.speedKmh=450;
        else if(label==14) s.speedKmh=100;
    }
    if(!hit) return miss;
    if(!valid(s)) return {s,"Try 2–4 cars, a 6–14 m nose and 60–500 km/h."};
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
    base.noseCm=std::clamp(int(std::lround((1025+425*estimate)/25.))*25,600,1450);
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
