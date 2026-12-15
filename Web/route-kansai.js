export const kansai = {
  27: { // Sekigahara. Test jets along the snow-clearing main, then Maibara.
    focus:.27, bearing:170, peak:'ibuki',
    bends:[[16,4,9],[28,-4,17],[42,4,7],[54,-4,-17],[67,-8,1],[78,3,-12],[89,4,-4]],
    places:[[0,'city'],[10,'fields'],[18,'river'],[26,'cut'],[33,'sekigahara'],[50,'snowFence'],[57,'headland'],[70,'fields'],[74,'tunnel'],[82,'temple'],[94,'city']],
    sights:[[22,'fujiSpan',1],[30,'rockNet',-1],[54,'shed'],[65,'regatta',-1],[91,'pagoda',-1]],
    meet:[46,'923'],
  },
  28: { // Yamazaki. Between wooded Tennozan and the rivers, then the Yodo.
    focus:.43, localPair:true,
    bends:[[21,-8,6],[32,4,9],[44,11,1],[54,-6,-11],[62,0,0],[75,0,0]],
    places:[[0,'city'],[12,'highTown'],[20,'homes'],[26,'yamazaki'],[43,'canal'],[52,'depot'],[62,'yodo'],[74,'highTown'],[90,'city']],
    sights:[[18,'flyover'],[30,'kilns',-1],[39,'casks',-1],[47,'barge',-1],[57,'trainshed',-1],[67,'fujiSpan',-1]],
    meet:[76,'EF210'],
  },
  29: { // Tennoji, Yamato River gorge at Kamenose and Nara's park.
    focus:.65,
    bends:[[19,8,13],[30,15,-6],[42,-2,-8],[53,-11,7],[65,-8,12],[81,9,-9]],
    places:[[0,'city'],[10,'osakaLoop'],[29,'homes'],[40,'narrows'],[50,'river'],[60,'leftGorge'],[68,'deerPark'],[89,'town']],
    sights:[[24,'harukas',-1],[34,'footbridge'],[45,'rapids',-1],[65,'granite',1],[71,'deer',-1],[80,'pagoda',1],[79,'deer',-1]],
  },
  30: { // Kyoto's Inari shrine path, Uji River crossing and tea country.
    focus:.33, crossing:[56,'matcha','kuze',-1],
    bends:[[19,10,7],[36,-9,-8],[43,-6,0],[54,-6,0],[65,4,16],[80,-6,-12]],
    places:[[0,'city'],[10,'homes'],[20,'inari'],[39,'river'],[51,'matcha'],[70,'forest'],[79,'temple'],[91,'town']],
    sights:[[17,'footbridge'],[24,'shrineGate',1],[46,'ujiBridge',-1],[65,'dryingHouse',-1],[84,'pagoda',-1]],
  },
  31: { // Hanwa. Part with the airport railway and climb into the Izumi hills.
    focus:.59, crossing:[56,'citrus','mikan',-1],
    bends:[[18,-15,3],[32,6,7],[46,21,22],[57,0,13],[67,9,-21],[78,-9,-9],[84,-4,0]],
    places:[[0,'city'],[11,'homes'],[20,'branch'],[39,'cut'],[44,'tunnel'],[53,'citrus'],[63,'blueSpan'],[72,'citrus'],[88,'town']],
    sights:[[32,'airportSpur'],[41,'boreHood'],[67,'fishingSkiff',-1],[80,'mikanRail',1],[81,'mikanHut',-1]],
  },
  32: { // Rokko on the right, the Kobe waterfront and Meriken Park on the left.
    focus:.78,
    // Approach the middle of the quay on two opposing curves. The dip
    // by the museum keeps the tower in view when leaving Kobe too.
    bends:[[18,-6,9],[30,4,-10],[39,12,12],[56,-8,-10],[68,4,9],[81,-15,-14]],
    places:[[0,'city'],[10,'highTown'],[26,'river'],[36,'freight'],[46,'portApproach'],[56,'kobeQuay'],[82,'highTown'],[92,'city']],
    sights:[[31,'fujiSpan',1],[41,'containerCrane',-1],[50,'kobeFerry',1],[61,'portTower',1],[71,'sails',1],[85,'flyover']],
  },
  33: { // Suma Beach and Maiko. Round the cape and look out to Awaji.
    focus:.22,
    bends:[[15,14,17],[34,0,-16],[48,-13,0],[55,-18,-7],[65,-5,8],[74,6,15],[83,-7,-17]],
    places:[[0,'city'],[9,'lakeside'],[17,'suma'],[42,'fishing'],[47,'river'],[56,'heron'],[69,'forest'],[74,'tunnel'],[82,'fields'],[94,'town']],
    sights:[[14,'regatta',1],[30,'ijokaku',1],[35,'akashi',1],[44,'boats',1],[65,'whiteHeron',-1],[70,'rockNet',1],[89,'windbreak',-1]],
  },
};
