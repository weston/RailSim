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
for name in gravel_floor_02 concrete_floor_02 grass_path_2 concrete_pavement_02 asphalt_02 snow_01; do
  for map in diff nor_gl nor_dx rough; do
    file="${name}_${map}_1k.jpg"
    fetch "Textures/jpg/1k/$name/$file" "$file"
  done
done
for path in fir_tree_01/fir_tree_01_twig grass_medium_01/grass_medium_01 tree_small_02/tree_small_02_leaves; do
  for map in alpha diff; do
    file="${path##*/}_${map}_1k.jpg"
    fetch "Models/jpg/1k/${path%/*}/$file" "$file"
  done
done
if [[ -f SHA256SUMS ]]; then shasum -a 256 -c SHA256SUMS; fi
