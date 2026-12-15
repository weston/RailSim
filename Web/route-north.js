// Kanto, Tohoku, Hokkaido. IDs are the existing lines in routes.js.
export const north = {
  5: { // Tokaido local. Sagami Bay on the left around the cliffs of Nebukawa.
    focus:.46,
    bends:[[19,-8,9],[31,13,3],[44,-7,0],[54,-7,0],[62,3,9],[71,-11,12],[84,4,-13]],
    places:[[0,'city'],[9,'village'],[22,'cliffs'],[43,'vermilion'],[55,'tunnel'],[68,'yui'],[86,'tea'],[94,'town']],
    sights:[[29,'beacon',1],[39,'seaRocks',1],[75,'shrimpFleet',1],[77.5,'sakuraArch',-1],[83,'breakwater',1]],
  },
  6: { // Sakura and Inba lowlands before the approach lights of Narita.
    focus:.58,
    bends:[[23,10,7],[37,-3,-5],[51,-13,0],[69,6,8],[81,9,-8]],
    places:[[0,'town'],[12,'village'],[24,'pools'],[43,'cut'],[57,'runway'],[83,'terminal'],[94,'town']],
    sights:[[32,'reedIsland',-1],[66,'approachLights',-1],[74,'jet'],[86,'controlTower',-1],[87,'apron',1]],
  },
  7: { // The brick station at Fukaya framed by long rows of green onions.
    focus:.69, crossing:[39,'leeks','onions',-1],
    bends:[[17,-6,9],[26,7,4],[43,-10,0],[57,3,7],[72,10,0],[85,-8,-4]],
    places:[[0,'city'],[9,'homes'],[24,'fields'],[35,'leeks'],[52,'bricktown'],[65,'leeks'],[74,'river'],[81,'village'],[94,'town']],
    sights:[[31,'windbreak',1],[44,'polyhouse',-1],[59,'brickStation',-1],[69,'polyhouse',1]],
  },
  8: { // Nasu plateau, a dairy farm and Fukushima's fruit-growing basin.
    focus:.41, bearing:98,
    bends:[[18,-6,12],[32,1,16],[46,10,-11],[56,8,-6],[67,-4,0],[84,-8,4]],
    places:[[0,'city'],[9,'highTown'],[22,'fields'],[31,'dairy'],[49,'cut'],[55,'peaches'],[67,'river'],[75,'fields'],[83,'highTown'],[93,'city']],
    sights:[[14,'flyover'],[36,'dairySilos',-1],[46,'hay',1],[59,'orchardHouse',-1],[88,'footbridge']],
  },
  9: { // Kitakami riverbank and the cherry avenue at Tenshochi.
    focus:.95, bearing:132, peak:'iwate',
    bends:[[15,-3,7],[27,7,0],[39,0,0],[52,0,0],[65,9,5],[78,-5,7],[88,-2,-3]],
    places:[[0,'city'],[10,'fields'],[22,'forest'],[33,'levee'],[40,'river'],[51,'sakura'],[72,'fields'],[82,'village'],[93,'town']],
    sights:[[28,'torii',1],[43,'carpStreamers',-1],[57,'festival',-1],[66,'carpStreamers',1],[87,'windbreak',-1]],
  },
  10: { // Sengan Pass. Short snowy-weather galleries and fall colour.
    focus:.45, single:true, loop:[61,'E6'],
    bends:[[15,11,16],[29,-14,22],[43,8,9],[53,14,-11],[59,5,-2],[64,1,-2],[73,-14,-19],[81,7,-8],[89,6,0]],
    places:[[0,'town'],[10,'forest'],[21,'autumn'],[32,'tunnel'],[46,'autumn'],[61,'gorge'],[74,'cedars'],[87,'village'],[94,'town']],
    sights:[[15,'shed'],[26,'maples',-1],[54,'redArch',-1],[77,'cedarLodge',-1],[78,'cedarSteps',1],[83,'timberStacks',-1]],
  },
  11: { // The northern tunnels and bright fruit orchards beside Hakkoda.
    focus:.8, bearing:226, peak:'hakkoda',
    bends:[[14,-6,11],[29,6,-8],[42,10,-13],[59,1,18],[70,9,14],[81,-2,-7],[89,-6,-16]],
    places:[[0,'town'],[9,'cut'],[17,'tunnel'],[29,'cedars'],[39,'fishPort'],[50,'cut'],[55,'tunnel'],[72,'apples'],[90,'town']],
    sights:[[35,'timberStacks',1],[44,'fishMarket',-1],[78,'sannai',1],[81,'appleBarn',-1],[87,'windbreak',1]],
  },
  12: { // Tsugaru Strait. Descend from the wind farm and climb out by the bay.
    focus:.54,
    bends:[[16,5,-12],[27,-6,-21],[45,-4,-13],[58,1,11],[73,2,21],[86,10,7]],
    places:[[0,'town'],[9,'windCoast'],[24,'cut'],[31,'seikan'],[69,'cut'],[75,'fishing'],[91,'town']],
    sights:[[21,'windTurbines',1],[18,'seaRocks',-1],[26,'boreHood'],[74,'boreHood'],[85,'boats',1]],
  },
  13: { // Hokuto. Reed-fringed Onuma, Uchiura Bay, the works at Muroran.
    focus:.025, bearing:82, peak:'komagatake', unwired:[8,60],
    bends:[[13,7,13],[25,-12,-4],[36,3,-11],[45,8,0],[57,-13,5],[69,12,-4],[84,-18,6]],
    places:[[0,'town'],[8,'cedars'],[14,'onuma'],[33,'headland'],[51,'tunnel'],[60,'steelPort'],[80,'fields'],[87,'highTown'],[94,'city']],
    sights:[[18,'pineRock',-1],[24,'pineRock',1],[28,'pineRock',-1],[42,'beacon',-1],[48,'seaRocks',-1],[68,'furnaces',-1],[70,'hakucho',1],[90,'flyover']],
  },
  14: { // Sorachi. Shelterbelts give way to a sea of flowers at Takikawa.
    focus:.61, crossing:[52,'canola','tractor',-1],
    bends:[[16,-7,5],[30,3,-7],[43,8,2],[53,2,0],[66,2,0],[78,-10,10],[89,-1,-5]],
    places:[[0,'city'],[9,'homes'],[23,'fields'],[34,'grain'],[43,'canola'],[55,'river'],[62,'canola'],[75,'cedars'],[78,'mirrorPond'],[85,'kitasaito'],[94,'town']],
    sights:[[27,'windbreak',-1],[38,'elevators',-1],[47,'tractor',1],[68,'tractor',-1],[76,'windbreak',1],[89,'topiary',-1]],
    // Meet on the bend into the pond, while both cabs can see each other in portrait.
    meet:[78,'KiHa40'],
  },
  15: { // Soya. Wide, open Sarobetsu with a last glimpse of the coast.
    focus:.81, bearing:171, peak:'rishiri', single:true, unwired:[8,100],
    crossing:[55,'bales','milk',-1],
    bends:[[16,-5,10],[27,13,19],[40,-14,-17],[56,3,-7],[70,4,0],[82,-8,2],[90,-6,-3]],
    places:[[0,'town'],[9,'fields'],[17,'cedars'],[26,'snowFence'],[37,'forest'],[47,'bales'],[59,'plain'],[76,'northCoast'],[91,'hamlet']],
    sights:[[21,'timberStacks',-1],[32,'boreHood'],[52,'hay',-1],[64,'farmPond',1],[70,'otonrui',-1],[81,'otonrui',-1],[86,'breakwater',1]],
  },
  16: { // Ozora. Over the divide, Tokachi horse farms, open Pacific shore.
    focus:.445, single:true, unwired:[14,100],
    bends:[[14,-8,12],[26,-13,21],[38,0,0],[52,13,-14],[61,-7,-19],[68,-6,-8],[82,10,4],[90,4,0]],
    places:[[0,'city'],[8,'village'],[14,'forest'],[18,'tunnel'],[24,'resort'],[54,'tunnel'],[61,'horses'],[74,'grain'],[80,'headland'],[93,'town']],
    sights:[[13,'footbridge'],[38.5,'twinLodges',-1],[67,'horseBarn',1],[76,'hay',-1],[84,'seaRocks',-1],[89,'boats',-1]],
  },
};
