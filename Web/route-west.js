export const west = {
  34: { // Fukuyama's platform keep, a look into the Onomichi shipyards, Aki tunnel.
    // Leave room after the portal to see both gantries from Hiroshima.
    focus:.47, bearing:201, through:['fukuyama',32,'castle'],
    bends:[[14,-6,3],[25,2,0],[38,7,0],[47,-9,-9],[59,4,13],[71,10,7],[82,4,-13],[89,-1,-4]],
    places:[[0,'town'],[8,'fields'],[18,'river'],[26,'fukuyama'],[43,'cut'],[49,'channel'],[69,'tunnel'],[81,'depot'],[91,'city']],
    sights:[[12,'polyhouse',1],[34,'fukuyamaKeep',-1],[57,'dryDock',-1],[58,'containerCrane',1],[86,'trainshed',-1]],
    meet:[32,'500'],
  },
  35: { // Local Sanyo west. Shore shrine, rocky coves, Ube and the old Kanmon bore.
    // Turn away from Hiroshima in a shallow arc. The gate stays in
    // the front window across the bay before the turn to the cape.
    focus:.16,
    bends:[[11,-6,-4],[21,-4,-8],[34,-17,9],[43,8,16],[54,-12,-13],[65,7,6],[75,1,-22],[83,-12,13],[90,1,5]],
    places:[[0,'city'],[8,'miyajima'],[29,'headland'],[38,'tunnel'],[46,'lakeside'],[60,'steelPort'],[69,'cut'],[75,'kanmon'],[86,'port'],[94,'town']],
    sights:[[17.5,'miyajimaFerry',1],[22,'greatGate',1],[26,'seaShrine',1],[33,'seaRocks',-1],[49,'pineRock',1],[54,'freighter',1],[65,'furnaces',-1],[72,'boreHood'],[91,'seaCrane',-1]],
  },
  36: { // Yahata. Preserved blast furnace, coal hoppers and the Fukuoka dome.
    focus:.77,
    bends:[[17,-6,15],[31,4,-8],[44,11,12],[55,17,-18],[65,4,-10],[76,-8,-5],[84,3,3]],
    places:[[0,'town'],[10,'yahata'],[42,'river'],[55,'stadium'],[83,'highTown'],[93,'city']],
    sights:[[19,'coal',1],[35,'blastFurnace',-1],[48,'freighter',1],[74,'dome',-1],[85,'flyover']],
  },
  37: { // Chikugo. Lifting wheels and bridge, glasshouses and the high castle walls.
    focus:.54,
    bends:[[17,-8,5],[29,-5,-3],[36,4,0],[49,4,0],[61,6,5],[72,9,6],[82,-3,-7]],
    places:[[0,'city'],[9,'highTown'],[16,'asakura'],[29,'levee'],[36,'chikugo'],[49,'glassFarms'],[61,'kumamoto'],[91,'town']],
    sights:[[13,'flyover'],[23,'windbreak',-1],[23,'waterwheels',1],[43,'liftBridge',-1],[55,'polyhouse',-1],[84,'musha',-1]],
  },
  38: { // Shin-Yatsushiro, long alternating bores, then Sakurajima across the bay.
    focus:.95, bearing:-12, peak:'sakurajima', through:['connection',20,'relay'],
    bends:[[14,8,0],[26,-7,0],[37,10,23],[47,2,-9],[60,-15,16],[74,-5.5,-16],[87,5,-7]],
    places:[[0,'town'],[9,'fields'],[16,'connection'],[25,'river'],[34,'tunnel'],[46,'cedars'],[53,'tunnel'],[60,'bay'],[90,'town']],
    sights:[[20,'gamesanPark',-1],[29,'fujiSpan',1],[49,'cedarLodge',-1],[62,'boreHood'],[74.5,'kagoFerry',-1],[85,'kagoPalms',1]],
  },
  39: { // Saga balloon fiesta, Takeo's red gate, Omura Bay and the port.
    focus:.79, expressFrom:55, through:['fiesta',31,'temporary'],
    bends:[[15,6,7],[26,-3,0],[35,-6,0],[44,-8,13],[52,1,16],[65,8,-17],[74,4,-9],[87,-6,-4]],
    places:[[0,'city'],[9,'fiesta'],[36,'river'],[42,'onsenGate'],[55,'tunnel'],[66,'omura'],[82,'port'],[92,'town']],
    sights:[[26,'balloons',-1],[48,'romon',-1],[74,'bayIslets',-1],[78,'regatta',-1],[86,'seaCrane',-1]],
  },
  40: { // Nippo. Round the Kunisaki foothills to the steam above Beppu.
    focus:.88, bearing:-56,
    bends:[[13,-6,5],[25,11,-4],[36,3,9],[46,-12,16],[59,5,-15],[66,-4,-7],[81,17,-3],[89,6,7]],
    places:[[0,'town'],[9,'canal'],[16,'fishing'],[28,'fields'],[37,'forest'],[47,'tunnel'],[56,'lakeside'],[64,'springs'],[90,'town']],
    sights:[[12,'barge',-1],[22,'boats',1],[32,'windbreak',-1],[42,'shed'],[62,'regatta',1],[75,'bathhouse',-1],[86,'ryokan',-1]],
  },
  48: { // Express via Shin-Kobe. A bright valley between Rokko tunnels.
    focus:.34, through:['nunobiki',39,'gorge'],
    bends:[[13,-8,14],[26,-19,0],[51,18,0],[62,2,-15],[68,-2,-8],[74,7,5],[85,1,-12]],
    places:[[0,'city'],[8,'highTown'],[18,'tunnel'],[26,'nunobiki'],[50,'tunnel'],[58,'highTown'],[62,'heron'],[69,'cut'],[74,'river'],[82,'town']],
    sights:[[13,'flyover'],[39,'falls',-1],[60,'flyover'],[66,'whiteHeron',-1],[78,'fujiSpan',1]],
    meet:[39,'N700S'],
  },
  49: { // Tokuyama, Shin-Kanmon, Kokura's straddle-beam monorail and Hakata depot.
    focus:.38,
    bends:[[13,-4,14],[24,1,-11],[35,10,3],[48,5,-5],[57,-4,-16],[68,3,13],[79,-6,7],[90,2,-5]],
    places:[[0,'city'],[14,'tunnel'],[21,'refinery'],[42,'river'],[48,'cut'],[56,'kanmon'],[66,'kokura'],[84,'depot'],[93,'city']],
    sights:[[28,'oilTanks',-1],[38,'distillation',-1],[46,'freighter',1],[52,'boreHood'],[81,'beamTrain'],[88,'trainshed',-1]],
    meet:[89,'800'],
  },
};
