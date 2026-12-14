// The first five indices are shared by older ride saves and the Tycoon
// sky cycle. That cycle's winter branch uses snow in place of rain.
export const conditions = [
  { name: 'Sunny', icon: 'sun' },
  { name: 'Sunset', icon: 'sunset' },
  { name: 'Night', icon: 'moon' },
  { name: 'Rain', icon: 'rain' },
  { name: 'Fog', icon: 'fog' },
  { name: 'Snow', icon: 'snow' },
];
export const raining = (shift) => shift?.sky === 3 && (!shift.wetland || !!shift.trip);
export const snowing = (shift) => shift?.sky === 5 || (shift?.sky === 3 && shift.wetland && !shift.trip);
