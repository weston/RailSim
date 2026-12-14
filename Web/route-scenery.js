// Locations are percentages from the first named station in routes.js.
// Each bend gives distance %, heading in degrees and grade in per mille.
// The repeated heading of a straight deck is intentional. A heading or a
// grade changes gradually over the *whole* interval between adjacent marks.
export const journeys = {
  1: { // Tokyo – Yokohama. A low, open deck at Rokugo between two curves.
    focus: .58,
    bends: [[24, 7, 11], [36, 0, 0], [64, 0, 0], [80, -9, -12]],
    places: [[0,'city'], [12,'homes'], [37,'river'], [63,'riverside'], [77,'city']],
    sights: [[28,'footbridge'], [50,'tama'], [71,'cosmo',1]],
    meet: [53,'E233'],
  },
  3: { // Sobu. Water and freight sidings, then the hanging railway.
    focus: .67,
    bends: [[22,-8,5],[39,8,0],[54,8,0],[71,-5,-7],[83,-6,0]],
    places: [[0,'city'],[12,'canal'],[34,'wharf'],[56,'freight'],[68,'monorail'],[83,'city']],
    sights: [[23,'barge',-1],[41,'containerCrane',1],[62,'gantry',-1],[76,'hanging']],
  },
  4: { // Chuo. West through the wooded pass, down to Katsunuma.
    focus: .82,
    bends: [[17,9,15],[31,-12,24],[48,-3,22],[57,5,11],[72,17,-19],[89,-4,-9]],
    places: [[0,'city'],[10,'homes'],[19,'cut'],[35,'tunnel'],[55,'vineyard'],[82,'village'],[91,'town']],
    sights: [[27,'rockNet',-1],[60,'wineCellar',-1],[76,'glasshouse',-1]],
  },
  41: { // Kojima approach, double-deck Bisan crossing, Shikoku shore.
    focus: .52,
    bends: [[14,-6,15],[22,0,0],[78,0,0],[87,7,-18]],
    places: [[0,'town'],[8,'headland'],[22,'seto'],[78,'port'],[92,'town']],
    sights: [[29,'islet',1],[38,'ferry',-1],[44,'islet',-1],[55,'islet',1],[64,'coaster',1],
      [69,'islet',-1],[74,'islet',1]],
  },
  50: { // Senmo. Keep the six steel spans and their water exactly level.
    focus: .47,
    bends: [[18,11,0],[31,-9,0],[43,0,0],[56,0,0],[69,14,0],[85,-10,0]],
    places: [[0,'town'],[13,'marsh'],[89,'hamlet']],
    sights: [[24,'tancho',-1],[40,'flock'],[61,'tancho',1],[72,'flock'],[82,'tancho',-1]],
  },
};
