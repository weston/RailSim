"""Optional offline audio bake for kaitrain2. See Art/SOURCES.md for credits."""

from array import array
from hashlib import sha256
from math import sqrt
from pathlib import Path
from subprocess import check_output, run
import sys

import imageio_ffmpeg

root = Path(__file__).resolve().parents[1]
cache = root / "BuildLocal" / "audio"
destination = root / "Art" / "Sound"
ffmpeg = [imageio_ffmpeg.get_ffmpeg_exe(), "-hide_banner", "-loglevel", "error"]
# Pin the exact CC0 releases. Cut away announcements, mic movement and horns.
# In and out in seconds, high pass Hz, channels. Web Audio blends the loop seam
# on decoded PCM to avoid relying on decoder-specific MP3 gapless support.
takes = [
    ("hikari", "872228_19256798", "bfd4a5f469a8f5a31556aa368e5539510d91b9ffe4039c8cc593ed64031ebbdc",
     3.4, 27.4, 36, 1),
    ("metal", "480813_2524442", "819c1c8e3c91a27a71da692f6a3a097a0b1c75754dba2d3d0baaec309f7ffa69",
     5.0, 18.0, 96, 1),
    ("pass", "752165_8956746", "2fb90cfa24754896004a5111979c7c106cb43f9b309336aff0679bec07e84da5",
     8.35, 12.91, 45, 1),
    ("opening", "349135_2792951", "62e6a464ddc281b4004ba5f026b31df8272214f36a2812d776795b104a2f8d96",
     .585, 2.16, 44, 1),
    ("closing", "349137_2792951", "2e2366170b05d5683eb9853f6fdf6153f0620ad98b90cf4fb89b1f5183bd0090",
     7.37, 9.39, 44, 1),
    ("rain", "523405_8448725", "c5d3a2cebced6ba1778d72eacd16fee7cbf6ef6441b3a2fd68de86bf24e92790",
     8.5, 27, 200, 2),
    ("evening", "353551_179538", "3034c4caae966af3fa45eaf1acd1f32147b5f4c607a08bc83c2dd33c0903a19c",
     6, 23.5, 128, 2),
    ("cicadas", "643877_1778576", "d281f919abb2c6a34d78a7723c5efd1abdbdab90d31666a078e2b4dd2141641a",
     .14, 3.86, 180, 2),
]


def encode(name, recording, checksum, start, stop, highpass, channels):
    source = cache / (name + ".mp3")
    if not source.exists() or sha256(source.read_bytes()).hexdigest() != checksum:
        url = f"https://cdn.freesound.org/previews/{recording[:3]}/{recording}-hq.mp3"
        temp = source.with_suffix(".download")
        run(["curl", "-fsSL", "--retry", "3", "--max-time", "240", url, "-o", temp], check=True)
        if sha256(temp.read_bytes()).hexdigest() != checksum:
            raise ValueError(f"Unexpected bytes for {url}")
        temp.replace(source)

    raw = ["-ar", "32000", "-ac", str(channels), "-f", "f32le"]
    data = check_output(ffmpeg + ["-i", source, "-ss", str(start), "-t", str(stop-start),
                                   "-af", f"highpass=f={highpass},lowpass=f=13600", *raw, "-"])
    samples = array("f", data)
    if sys.byteorder != "little":
        samples.byteswap()
    level = sqrt(sum(x*x for x in samples) / len(samples))
    gain = min(.093 / level, .82 / max(abs(x) for x in samples))
    envelope = [f"volume={gain:.8f}", "afade=in:d=0.01", f"afade=out:st={stop-start-.047}:d=0.046"]
    output = destination / (name + ".mp3")
    run(ffmpeg + [*raw, "-i", "-", "-map_metadata", "-1", "-af", ",".join(envelope),
                   "-codec:a", "libmp3lame", "-b:a", "128k" if channels == 2 else "96k",
                   "-y", output], input=data, check=True)
    print(name, round(level * gain, 3), output.stat().st_size)


if __name__ == "__main__":
    cache.mkdir(parents=True, exist_ok=True)
    destination.mkdir(parents=True, exist_ok=True)
    for take in takes:
        encode(*take)
