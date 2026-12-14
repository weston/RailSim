export const inland = {
  42: { // Yosan. Tadotsu junction, Minoura coast, paper works, Ehime mikan.
    focus:.56, bearing:169,
    bends:[[12,-7,4],[25,4,-9],[39,-10,6],[48,3,1],[56,9,14],[67,8,-4],[78,-8,5],[88,6,-5]],
    places:[[0,'town'],[8,'tadotsu'],[17,'fields'],[24,'iyoSea'],[39,'paper'],[54,'tunnel'],[61,'citrus'],[69,'river'],[78,'katsuyama'],[92,'town']],
    sights:[[13,'turntable',-1],[29,'pineRock',-1],[35,'inlandShip',-1],[47,'mill',-1],[66,'mikanHut',-1],[87,'matsuKeep',-1]],
    // The locomotive emerges from the tunnel and passes the mill as the line straightens.
    meet:[48,'EF210'],
  },
  43: { // Dosan. Climb from Tadotsu to the constricted Yoshino and over the divide.
    focus:.53, single:true, unwired:[18,100],
    bends:[[14,-4,6],[22,-12,19],[33,4,8],[44,-16,-12],[56,12,9],[64,14,21],[72,-3,24],[83,-12,-21],[90,-2,-11]],
    places:[[0,'town'],[9,'tadotsu'],[18,'forest'],[26,'tunnel'],[35,'oboke'],[54,'yoshino'],[62,'leftGorge'],[69,'tunnel'],[79,'terraces'],[90,'town']],
    sights:[[13,'turntable',-1],[23,'rockNet',1],[39,'rapids',-1],[44,'gorgeBoat',-1],[50,'vineWalk',-1],[58,'carpStreamers',1],[65,'granite',1],[85,'paddyHut',-1]],
  },
  44: { // Hakubi. The Yakumo crosses and recrosses the Takahashi before Daisen.
    focus:.989, bearing:3, peak:'daisen',
    bends:[[14,7,-4],[27,-11,7],[36,2,11],[48,16,-7],[58,-5,22],[68,-2,18],[78,-6,6],[89,6,-12]],
    places:[[0,'town'],[9,'canal'],[16,'hakubi'],[24,'limestone'],[44,'hakubi'],[51,'quarry'],[62,'tunnel'],[72,'fields'],[82,'hinogawa'],[90,'town']],
    sights:[[12,'barge',-1],[29,'gorgeBoat',-1],[36,'cave',-1],[55,'conveyor',1],[76,'windbreak',1],[86,'fujiSpan',1]],
    meet:[79,'285'],
  },
  45: { // Sanin. Daisen to the right, then windmills and dunes on the Japan Sea.
    focus:.001, bearing:1, peak:'daisen', single:true, unwired:[8,100],
    crossing:[40,'hokuei','bus',1],
    bends:[[17,-6,9],[29,-4,-4],[42,9,-6],[53,3,12],[63,7,7],[70,12,4],[79,-1,4],[89,-12,-6]],
    places:[[0,'town'],[8,'fields'],[19,'river'],[26,'sanin'],[37,'hokuei'],[50,'pears'],[62,'cut'],[66,'dunes'],[84,'river'],[90,'town']],
    sights:[[16,'polyhouse',1],[23,'fishingSkiff',1],[32,'seaRocks',1],[44,'windTurbines',-1],[56,'pearStand',-1],[81,'strand',1],[77,'sandLift',1]],
  },
  46: { // Super Hakuto. Shared Yodo and Suma views, then north through Chizu.
    focus:.81, bearing:83, unwired:[36,100],
    bends:[[12,4,5],[21,12,-5],[33,-20,2],[42,5,15],[53,13,23],[61,-8,14],[72,-13,-9],[81,6,-19],[90,-2,-11]],
    places:[[0,'city'],[10,'yodo'],[15,'highTown'],[19,'suma'],[32,'cut'],[39,'tunnel'],[47,'chizuPiers'],[58,'loveStation'],[69,'tunnel'],[77,'cedarTown'],[85,'river'],[90,'town']],
    sights:[[12,'fujiSpan',1],[18,'flyover'],[28,'akashi',1],[36,'boreHood'],[53,'hillVillage',-1],[64,'koiShelters',-1],[81,'timberStacks',-1],[81.8,'ishitani',1]],
  },
  47: { // Tokaido. Sagami Bay and Fuji, the racing parallel main at Hamana, Nagoya.
    focus:.18, bearing:189,
    bends:[[11,-3,7],[19,4,13],[30,-6,-10],[40,6,1],[49,0,0],[64,0,0],[72,-5,6],[83,6,-6],[91,1,2]],
    places:[[0,'city'],[8,'lakeside'],[15,'tunnel'],[24,'fujiMills'],[33,'river'],[39,'hamamatsu'],[48,'benten'],[64,'fields'],[71,'nagoya'],[79,'meieki'],[93,'city']],
    sights:[[12,'regatta',1],[29,'fujiStacks',1],[36,'fujiSpan',-1],[44,'hoist',-1],[55,'distantGate',1],[56,'localService',1],[58,'rafts',-1],[74,'flyover'],[89,'centralTowers',-1]],
    meet:[60,'700'],
  },
};
