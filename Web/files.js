// The single-file edition supplies blob URLs. A hosted build loads sibling files.
export function file(path) {
  return globalThis.dreamRailFiles?.[path] ?? './' + path;
}
