export const chubu = {
  17: { // Joetsu. Ski ropeway above the Yuzawa exit, rice country below.
    focus:.45,
    bends:[[15,6,15],[25,-3,23],[38,-2,8],[47,2,-14],[57,-1,-17],[72,1,0],[84,3,5]],
    places:[[0,'town'],[10,'cut'],[17,'tunnel'],[37,'alpine'],[51,'snowFence'],[59,'fields'],[73,'river'],[81,'highTown'],[92,'town']],
    sights:[[15,'boreHood'],[47,'ropeway'],[56,'shed'],[66,'polyhouse',1],[84,'flyover']],
  },
  18: { // Usui. Climb past the Maruyama trolley to the disused viaduct.
    focus:.095, bearing:184, peak:'asama',
    bends:[[11,-7,12],[22,15,23],[41,6,24],[56,-4,14],[66,-6,-12],[78,3,-17],[88,5,0]],
    places:[[0,'town'],[8.5,'maruyama'],[19.5,'oldPass'],[33,'tunnel'],[49,'larches'],[63,'cut'],[71,'fields'],[82,'homes'],[92,'town']],
    sights:[[14,'sherpa',-1],[27,'brickArches'],[56,'mountainHotel',-1],[75,'windbreak',1]],
    meet:[73,'E7'],
  },
  19: { // Itoigawa. Steep coastal walls and tunnels before the Kurobe.
    focus:.79, bearing:-94,
    bends:[[16,8,16],[29,-5,-10],[37,-10,-8],[48,10,5],[63,-6,-14],[72,0,0],[82,0,0],[89,5,4]],
    places:[[0,'town'],[10,'cut'],[15,'tunnel'],[25,'headland'],[32,'tunnel'],[38,'oyashirazu'],[48,'tunnel'],[58,'cedars'],[69,'kurobe'],[83,'fields'],[92,'town']],
    sights:[[29,'seaRocks',-1],[43,'breakwater',-1],[63,'timberStacks',1],[87,'windbreak',-1]],
  },
  20: { // Bright rows of tulips and scattered farmsteads of the Tonami plain.
    focus:.52,
    bends:[[19,3,8],[27,9,0],[43,-3,0],[57,-9,5],[72,-4,-4],[83,0,0]],
    places:[[0,'town'],[10,'highTown'],[26,'river'],[36,'tulips'],[58,'fields'],[70,'stationCourt'],[90,'city']],
    sights:[[16,'flyover'],[43,'farmstead',-1],[45,'tulipTower',1],[51,'farmstead',1],[65,'windbreak',-1],[77,'tsuzumi',-1]],
  },
  21: { // Fukui Station dinosaur plaza, farmland and the Shin-Hokuriku tunnel.
    focus:.54,
    bends:[[15,5,-3],[27,-8,8],[43,-4,2],[56,6,0],[68,9,14],[82,-3,-11],[90,-2,-6]],
    places:[[0,'city'],[11,'fields'],[22,'cut'],[30,'river'],[39,'dinosaurPark'],[56,'fields'],[65,'cut'],[70,'tunnel'],[81,'tsurugaYard'],[94,'town']],
    sights:[[16,'polyhouse',1],[41.8,'raptor',-1],[47,'fukuisaurus',1],[51,'longNeck',-1],[68,'boreHood']],
  },
  22: { // Kosei. Descend to Lake Biwa, swing past a gate in the shallows.
    focus:.48,
    bends:[[16,-7,13],[27,-12,-14],[41,9,-12],[50,0,0],[61,0,0],[70,-11,7],[81,8,-8]],
    places:[[0,'town'],[10,'cut'],[18,'tunnel'],[27,'lakeside'],[71,'forest'],[81,'temple'],[92,'city']],
    sights:[[32,'regatta',1],[39,'pineRock',1],[46,'eri',1],[52,'waterGate',1],[52,'shirahige',-1],[58,'eri',1],[64,'regatta',1],[85,'pagoda',1]],
  },
  23: { // Yatsugatake foothills, Lake Suwa and the black keep at Matsumoto.
    focus:.115, bearing:127, peak:'yatsugatake',
    bends:[[19,10,19],[33,-7,15],[47,-13,-22],[59,-14,-7],[71,-9,4],[85,-4,-3]],
    places:[[0,'town'],[9,'glassFarms'],[25,'gorge'],[36,'tunnel'],[47,'suwa'],[64,'village'],[67,'moat'],[91,'town']],
    sights:[[16,'polyhouse',-1],[29,'redArch',-1],[54,'regatta',1],[60,'geyser',1],[76,'crowCastle',-1],[84,'uzumi',-1]],
  },
  24: { // Shinonoi. Descending view over the Obasute terraces and siding.
    focus:.78, single:true,
    bends:[[18,9,17],[30,-12,24],[46,14,-6],[58,8,-23],[71,-9,-17],[86,-6,-3]],
    places:[[0,'town'],[11,'forest'],[26,'tunnel'],[36,'terraces'],[54,'overlook'],[73,'terraces'],[80,'fields'],[91,'town']],
    sights:[[17,'shed'],[49,'paddyHut',-1],[60,'hasagake',-1],[64,'switchback',1],[73,'paddyHut',-1],[85,'windbreak',1]],
  },
  25: { // The Shinano. Follow the Kiso through post towns and granite narrows.
    focus:.45,
    bends:[[14,11,14],[30,-14,-11],[38,-5,-15],[47,9,-1],[59,-14,-12],[71,6,-7],[82,9,5],[90,-5,-2]],
    places:[[0,'town'],[9,'cedars'],[15.2,'postTown'],[21.6,'narai'],[29,'tunnel'],[37,'narrows'],[50,'river'],[57,'narrows'],[70,'cut'],[76,'postTown'],[86,'highTown'],[94,'city']],
    sights:[[12.1,'timberStacks',-1],[18.4,'torii',1],[25.3,'kisoArch',1],[46,'rapids',-1],[62,'granite',-1],[67,'timberWalk'],[91,'footbridge']],
  },
  26: { // Tokaido local. Bentenjima, raft farms and the Toyohashi motor port.
    focus:.47,
    bends:[[17,-7,6],[31,9,-8],[43,0,0],[58,0,0],[71,-9,5],[83,7,-6]],
    places:[[0,'town'],[9,'tea'],[21,'village'],[30,'pools'],[40,'hamana'],[60,'fishing'],[69,'carPort'],[81,'highTown'],[94,'city']],
    sights:[[16,'teaHouse',1],[36,'rafts',-1],[47,'lakeCruise',-1],[50,'bentenjima',1],[56,'rafts',-1],[64,'boats',1],[75,'carShip',1],[86,'flyover']],
  },
};
