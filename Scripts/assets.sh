#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../Art"
base=https://dl.polyhaven.org/file/ph-assets
fetch() {
  if [[ ! -s "$2" ]]; then
    curl --retry 3 -fsSL "$base/$1" -o "$2.part"
    mv "$2.part" "$2"
  fi
}
fetch HDRIs/hdr/2k/kloppenheim_06_puresky_2k.hdr sky.hdr
for name in gravel_floor_02 concrete_floor_02 grass_path_2; do
  for map in diff nor_gl nor_dx rough; do
    file="${name}_${map}_1k.jpg"
    fetch "Textures/jpg/1k/$name/$file" "$file"
  done
done
for map in alpha diff; do
  file="fir_tree_01_twig_${map}_1k.jpg"
  fetch "Models/jpg/1k/fir_tree_01/$file" "$file"
done
if [[ -f SHA256SUMS ]]; then shasum -a 256 -c SHA256SUMS; fi
