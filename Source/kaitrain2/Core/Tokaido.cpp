#include "Swallow.h"
#include "NumberPlate.h"

namespace rail::swallow {
namespace {
// Swept crescents in the enamel and stainless steel reliefs.
struct Sign {
    Model& m;
    V c,n,r;
    double scale;
    V above=up;
    V at(double x,double z,double h=0)const{return c+(r*x+above*z)*scale+n*h;}
    void curve(Surface color,V a,V b,V d,double root,double tip)const{
        auto edge=[&](int j,double sign){
            double t=j/9.;
            V dir=((b-a)*(1.-t)+(d-b)*t).unit();
            return a*((1.-t)*(1.-t))+b*(2*t*(1.-t))+d*(t*t)+n.cross(dir)*(sign*std::lerp(root,tip,t)*scale);
        };
        for(int i=0;i<9;i++)m.quad(color,edge(i,-1.),edge(i+1,-1.),edge(i+1,1.),edge(i,1.));
    }
    void feather(Surface s)const{
        m.triangle(s,at(.76,.062),at(.512,.16),at(.416,-.076));
        m.quad(s,at(.572,.148),at(.134,.103),at(-.31,-.082),at(.473,-.15));
        curve(s,at(.171,.024),at(.22,.398),at(-.69,.512),.114,.009);
        curve(s,at(.033,-.025),at(.532,-.561),at(-.61,-.482),.132,.009);
        curve(s,at(-.152,-.019),at(-.51,.121),at(-.942,.186),.068,.006);
        curve(s,at(-.182,-.068),at(-.61,-.202),at(-.973,-.23),.064,.008);
    }
    void kana(bool back)const{
        // A rising angle on the front and a vertical column on the deck.
        Surface s=back?Carmine:Stripe;
        auto letter=[&](int j){
            double x=back?.021:j*.404;
            double z=back?.058-j*.427:.033-j*.244;
            return Sign{m,at(x,z,.016),n,r,scale*(back?.436:.421)};
        };
        auto a=letter(-1);
        a.curve(s,a.at(-.48,.122),a.at(.51,.516),a.at(.369,-.027),.082,.084);
        a.curve(s,a.at(.369,-.027),a.at(.316,-.294),a.at(-.098,-.348),.084,.047);
        auto b=letter(0);
        b.curve(s,b.at(-.296,.373),b.at(-.382,.064),b.at(-.288,-.389),.091,.062);
        b.curve(s,b.at(-.141,.15),b.at(.066,.148),b.at(.342,.185),.066,.076);
        b.curve(s,b.at(.151,.39),b.at(.124,.079),b.at(.161,-.243),.07,.064);
        b.curve(s,b.at(.161,-.225),b.at(.171,-.476),b.at(-.132,-.298),.064,.058);
        b.curve(s,b.at(-.132,-.298),b.at(-.201,-.028),b.at(.428,-.341),.058,.051);
        for(double x:{.268,.392})b.curve(s,b.at(x,.51),b.at(x+.038,.458),b.at(x+.076,.347),.04,.039);
        auto third=letter(1);
        third.curve(s,third.at(-.257,.306),third.at(-.197,.054),third.at(.015,-.248),.063,.054);
        third.curve(s,third.at(.167,.42),third.at(.013,-.253),third.at(-.277,-.374),.081,.059);
        third.curve(s,third.at(-.277,-.374),third.at(-.691,-.09),third.at(-.042,.175),.059,.069);
        third.curve(s,third.at(-.042,.175),third.at(.759,.206),third.at(.082,-.404),.071,.061);
    }
};
}

void emblem(Model& m,int side,double y){
    V n{0,double(side),0};
    V center{-2.421,y+side*.056,2.995};
    for(auto [z,id]:{std::pair{-.011,Iron},std::pair{.002,Silver}}){
        Sign{m,center+n*z,n,{1,0,0},.572}.feather(id);
    }
    // The handrail follows the raised section of the board just below
    // the rectangular maintenance hatch.
    m.box(Paint,{-3.745,y+side*.022,2.643},{.893,.044,.51});
    m.box(BoilerBlack,{-3.745,y+side*.048,2.643},{.799,.017,.423});
    m.tube(Iron,{-4.054,y+side*.063,2.794},{-3.456,y+side*.063,2.794},.022,8);
    for(double x:{-4.133,-3.347})
        m.box(Iron,{x,y+side*.077,2.637},{.043,.15,.459});
    V points[]={{-4.315,y,2.283},{-3.24,y,2.283},{-2.348,y,1.789},{-1.435,y,1.789}};
    for(int i=0;i<3;i++){
        m.beam(Iron,points[i]+n*.032,points[i+1]+n*.032,.074,.094);
        m.beam(Silver,points[i]+n*.071,points[i+1]+n*.071,.02,.039);
    }
}

void headboard(Model& m,V c,bool tail){
    double k=tail?-1.:1.;
    V n{k,0,0},r{0,k,0};
    m.box(Iron,c-n*.078,{.179,.214,.241});
    m.tube(Iron,c-n*.048,c,.374,56);
    m.tube(tail?Stripe:Silver,c,c+n*.019,.366,56);
    m.tube(CabBlue,c+n*.019,c+n*.024,.344,56);
    m.tube(Linen,c+n*.024,c+n*.025,.327,52);
    m.tube(CabBlue,c+n*.025,c+n*.026,.321,52);
    auto at=[&](double u,double z){return c+n*.033+r*u+up*z;};
    if(tail){
        Sign{m,at(-.166,.124),n,r*(-.565)+up*(-.825),.108,r*.825-up*.565}.feather(Linen);
        Sign{m,at(.162,-.039),n,r*(-.92)+up*(-.392),.104,r*.392-up*.92}.feather(Linen);
    }else{
        Sign{m,at(-.008,.029),n,r*.689+up*.721,.324,up*.689-r*.721}.feather(Linen);
    }
    Sign{m,c+n*.036,n,r,.357}.kana(tail);
    constexpr char word[]="TSUBAME";
    for(int j=0;j<7;j++){
        double x=(j-3)*.043;
        numberPlate(m,at(x,-.278+1.935*x*x),n,r,std::string_view(word+j,1),
                    .044,tail?Stripe:Linen,CabBlue,false);
    }
    for(int i=0;i<8;i++){
        V o=c+n*.018+(r*std::cos(i*pi/4)+up*std::sin(i*pi/4))*.355;
        m.tube(Alloy,o,o+n*.009,.006,7);
    }
}

Model numbers(int car){
    Model m;
    Plan p{car};
    const char* lettering=p.guard()?"SUHANI35 3":p.dining()?"MASHI35 3":p.first()?"MAITE39 1":
                           p.second()?"SURO60 ":"SUHA44 ";
    std::string serial=lettering;
    if(p.second() || (p.third()&&!p.guard()))serial+=std::to_string(p.second()?car+2:car-1);
    for(int k:{-1,1}){
        V n{0,double(k),0},r{-double(k),0,0};
        double y=k*(half+.009);
        double signX=p.dining()?-8.537:-9.748;
        numberPlate(m,{signX,y,1.588},n,r,"NAGOYA  OSAKA",.072,Linen,CabBlue);
        numberPlate(m,{signX,y,1.32},n,r,serial,.085,Linen,Body,false);
        double x=p.guard()?-18.052:p.dining()?-1.02:p.first()?-1.588:-1.233;
        numberPlate(m,{x,y,1.689},n,r,std::to_string(car),.114,Linen,Body);
        if(p.dining())numberPlate(m,{-13.616,y,1.659},n,r,"DINING CAR",.112,Linen,Body,false);
        else{
            int cls=p.first()?1:p.second()?2:3;
            for(int j=0;j<cls;j++){
                m.box(Linen,{x+(j-(cls-1)*.5)*.065,y,2.797},{.04,.024,.117});
            }
        }
    }
    return m;
}
}
