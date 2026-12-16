#include "Parcels.h"
#include "NumberPlate.h"

namespace rail::parcel {
namespace {
// A 31-foot, single-end-opening dry box. Skin, corner castings and
// locking gear have a common origin at the centre of the deck pads.
constexpr double yWall=width*.5-.037;
void label(Model& m,int k){
    const V right={-double(k),0,0},out={0,double(k),0};
    auto mark=[&](double d,double z,double lift){return V{0,k*yWall,z}+right*d+out*lift;};
    // Two printed curves sweep across the pressed aluminium sheets.
    auto boundary=[](double v){return .114-1.356*(1.-std::pow(2.*v-1.,2))+.436*v;};
    for(int j=0;j<32;j++){
        double t=j/32.,u=(j+1)/32.;
        auto side=[&](double v,double x,double lift){return mark(x,.096+v*(height-.183),lift);};
        auto blade=[&](Surface tint,double inset,double span,double depth){
            auto edge=[&](double v){return boundary(v)+inset;};
            m.quad(tint,side(t,span<0.?-half+.119:edge(t),depth),side(t,edge(t)+std::abs(span),depth),
                   side(u,edge(u)+std::abs(span),depth),side(u,span<0.?-half+.119:edge(u),depth));
        };
        blade(CabBlue,0.,-.393,.009);
        blade(Body,.396,.133,.013);
        blade(Paint,.617,.209,.012);
        blade(Stripe,.862,.056,.011);
    }
    numberPlate(m,mark(-2.726,1.21,.018),out,right,"KAI",.531,Shell,Body,false);
    numberPlate(m,mark(-2.726,.681,.018),out,right,"EXPRESS",.169,Shell,Body,false);
    // The narrow bay has a raised yellow overheight patch and the
    // handling label used by the carrier.
    V top=mark(3.928,2.177,.014);
    auto offset=[&](double a,double b){return top+right*a+V{0,0,b};};
    m.triangle(Yellow,offset(-.193,0),offset(.193,0),offset(0,.215));
    m.triangle(Seal,offset(.193,0),offset(-.193,0),offset(0,-.215));
    numberPlate(m,mark(3.67,1.673,.017),out,right,"U54A",.131,Iron,Alloy,false);
    m.box(Shell,mark(4.372,.614,.016),{.316,.019,.327});
    for(int n=0;n<4;n++)m.box(CabSlate,mark(4.367,.531+.048*n,.026),{n%3?.213:.174,.009,.014});
    for(double x:{-4.351,4.351}){
        m.box(CabSlate,mark(x,.209,.019),{.233,.022,.063});
        m.box(Yellow,mark(x,.209,.035),{.187,.014,.047});
    }
}
void doors(Model& m){
    constexpr double face=half-.091;
    m.box(Iron,{face-.013,0,1.312},{.059,width-.156,height-.253});
    for(int k:{-1,1}){
        V p={face+.026,k*.569,1.319};
        m.box(Alloy,p,{.045,1.089,height-.342});
        for(int j=0;j<5;j++){
            const double y=k*(.143+j*.221);
            m.box(Zinc,{face+.052,y,1.314},{.017,.119,2.181});
        }
        for(double y:{.231,.862}){
            V foot={face+.083,y*k,.238},head={foot.x,foot.y,height-.231};
            m.tube(Iron,foot,head,.021,8);
            for(double z:{.261,.585,1.656,2.317}){
                m.box(Iron,{face+.059,y*k,z},{.066,.078,.059});
                m.box(Zinc,{face+.095,y*k,z},{.032,.058,.052});
            }
            for(double z:{.159,2.479})
                m.box(Iron,{face+.087,y*k,z},{.058,.109,.092});
            double dir=y>.4?-k:k;
            m.beam(Silver,{face+.087,y*k,.823},{face+.124,y*k+dir*.245,.836},.033,.049);
            m.box(Iron,{face+.107,y*k+dir*.221,.833},{.069,.069,.112});
        }
        for(double z:{.315,1.341,2.311}){
            m.box(Iron,{face+.059,k*1.091,z},{.038,.212,.061});
            V pivot{face+.078,k*1.171,z};
            m.tube(Zinc,pivot-V{0,0,.068},pivot+V{0,0,.068},.031,8);
        }
    }
}
}

Model container(bool blue){
    Model m;
    m.box(Alloy,{-.025,0,height*.5},{length-.158,2*yWall,height-.104});
    // Fine seams sit above the graphic layer. Separate each roof
    // panel by a rolled bead rather than a painted shadow.
    for(int i=-11;i<=11;i++){
        double x=i*.391;
        m.box(Zinc,{x,0,height-.036},{.086,2.238,.041});
        if(i%2==0)m.box(Silver,{x-.046,0,height-.026},{.011,2.171,.021});
    }
    for(int k:{-1,1}){
        if(blue){
            // A simpler livery for the EH500's 31-foot U54As.
            V n={0,double(k),0},r={-double(k),0,0};
            auto at=[&](double d,double z,double h=.015){return r*d+n*(yWall+h)+V{0,0,z};};
            m.box(CabBlue,at(0,height*.5,.006),{length-.231,.009,height-.194});
            m.box(Yellow,at(0,1.667),{length-.238,.008,.407});
            numberPlate(m,at(-3.139,1.677,.022),n,r,"KAI",.272,CabBlue,Yellow,false);
            numberPlate(m,at(-3.069,2.303,.018),n,r,"U54A",.155,Shell,CabBlue,false);
            numberPlate(m,at(2.879,.616,.019),n,r,"NORTH",.352,Shell,CabBlue,false);
            for(double x:{-4.36,4.36}){
                m.box(Shell,at(x,.33),{.232,.008,.287});
                for(int j=0;j<4;j++)m.box(CabSlate,at(x,.23+j*.053,.021),{.188,.007,.019});
            }
        }else label(m,k);
        for(int i=-5;i<=5;i++){
            V seam={i*.782,(yWall+(blue?.023:.016))*k,height*.5};
            m.box(blue?CabBlue:Zinc,seam,{.009,.008,height-.189});
        }
        for(double z:{.055,height-.049}){
            m.box(Zinc,{0,k*(yWall-.021),z},{length-.196,.102,.098});
            m.box(Silver,{0,k*(yWall+.029),z+.024},{length-.197,.008,.012});
            m.box(Alloy,{(half-.043)*k,0,z},{.081,width-.144,.102});
        }
        for(int e:{-1,1}){
            m.box(Zinc,{e*(half-.059),k*(yWall-.022),height*.5},{.117,.112,height-.168});
            for(double z:{.069,height-.069}){
                V p={e*(half-.081),k*(yWall-.028),z};
                m.box(Iron,p,{.162,.129,.136});
                m.box(CabSlate,p+V{0,k*.066,0},{.084,.009,.047});
                if(z>1)m.box(Shadow,p+V{0,0,.069},{.056,.084,.005});
            }
        }
    }
    for(int k=-5;k<=5;k++)m.box(Zinc,{-half+.033,.201*k,height*.5},{.052,.108,height-.256});
    doors(m);
    return m;
}
}
