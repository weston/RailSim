import { inland } from './route-inland.js';
import { west } from './route-west.js';
import { kansai } from './route-kansai.js';
import { chubu } from './route-chubu.js';
import { north } from './route-north.js';

// Locations are percentages from the first named station in routes.js.
// Leave the outer three 160 m cells clear of tunnels and bridges even
// on the shortest ticket. A player can switch to a 16-car set mid-ride.
// Each bend gives distance %, heading in degrees and grade in per mille.
// The repeated heading of a straight deck is intentional. A heading or a
// grade changes gradually over the *whole* interval between adjacent marks.
export const journeys = {
  ...inland,
  ...west,
  ...kansai,
  ...chubu,
  ...north,
  0: { // Through Nozomi. Tea rows and frost fans, the Fuji River, then Kansai.
    focus: .14, bearing:185,
    bends: [[15,-7,13],[25,-4,-8],[37,-12,0],[49,-12,0],[62,-1,14],[75,9,-5],[86,-2,-8]],
    places: [[0,'city'],[8,'highTown'],[15,'tunnel'],[23,'tea'],[37,'river'],[48,'fields'],
      [59,'freight'],[66,'kyoto'],[94,'city']],
    sights: [[12,'flyover'],[42,'fujiSpan',-1],[77,'kyotoTower',-1],[82,'toji',1]],
    meet: [44,'N700S'],
  },
  1: { // Tokyo – Yokohama. A low, open deck at Rokugo between two curves.
    focus: .58, deck:'tama',
    bends: [[24, 7, 11], [36, 0, 0], [64, 0, 0], [80, 8, -12]],
    places: [[0,'city'], [12,'homes'], [37,'tama'], [63,'riverside'], [77,'city']],
    sights: [[28,'footbridge'], [69,'cosmo',1]],
    meet: [53,'E233'],
  },
  2: { // Arakawa levees and the approaches to Omiya Works.
    focus:.59,
    bends:[[24,-10,8],[36,0,0],[52,0,0],[67,3,-9],[79,9,2]],
    places:[[0,'city'],[14,'highTown'],[28,'levee'],[36,'redTruss'],[52,'works'],[82,'city']],
    sights:[[21,'flyover'],[64,'trainshed',-1],[70,'d51',-1],[79,'footbridge']],
    meet:[67,'E5'],
  },
  3: { // Sobu. Water and freight sidings, then the hanging railway.
    focus: .67,
    bends: [[22,-8,5],[39,8,0],[54,8,0],[71,-5,-7],[83,-6,0]],
    places: [[0,'city'],[12,'canal'],[34,'wharf'],[56,'freight'],[68,'monorail'],[83,'city']],
    sights: [[23,'barge',-1],[41,'containerCrane',1],[62,'gantry',-1],[76,'hanging']],
  },
  4: { // Chuo. West through the wooded pass, down to Katsunuma.
    focus: .82,
    bends: [[17,9,15],[31,-12,24],[48,-9,22],[57,-15,8],[69,1,-16],[82,19,-21],[87,10,-8]],
    places: [[0,'city'],[10,'homes'],[19,'cut'],[35,'tunnel'],[55,'vineyard'],[85,'village'],[91,'town']],
    sights: [[27,'rockNet',-1],[67.5,'wineCellar',-1],[61,'glasshouse',-1],[83,'ohikage',1]],
  },
  41: { // Kojima approach, double-deck Bisan crossing, Shikoku shore.
    focus: .52, deck:'seto',
    bends: [[12,-6,15],[18,0,0],[82,0,0],[88,7,-18]],
    places: [[0,'town'],[8,'headland'],[22,'seto'],[78,'port'],[92,'town']],
    sights: [[29,'islet',1],[38,'ferry',-1],[44,'iwakuro',-1],[48.5,'yoshima',1],[53.5,'nabeshima',1],
      [64,'coaster',1],
      [69,'islet',-1],[74,'islet',1]],
  },
  50: { // Senmo. Keep the six steel spans and their water exactly level.
    focus: .47, single:true, unwired:[0,100],
    bends: [[18,11,0],[31,-9,0],[43,0,0],[56,0,0],[69,14,0],[85,-10,0]],
    places: [[0,'town'],[13,'marsh'],[89,'hamlet']],
    sights: [[24,'tancho',-1],[40,'flock'],[61,'tancho',1],[65,'kayanuma',-1],[72,'flock'],[82,'tancho',-1]],
  },
};
