"""Train the local roof-contour regressor. Python standard library only."""
from pathlib import Path
from random import Random
from math import tanh

rng = Random(9242)
u = rng.uniform
bins, hidden = 16, 10
layer = [[u(-.31, .31) for _ in range(bins + 1)] for _ in range(hidden)]
head = [u(-.2, .2) for _ in range(hidden + 1)]


def example():
    length = u(600, 1450)
    rise, tilt, offset, power = u(.42, .87), u(-.12, .12), u(0, .12), u(.68, 1.42)
    rounded = u(0, 1)
    x = [1.]
    for i in range(bins):
        fraction = (i + .5) / bins
        t = min(1., (.62 * fraction * 2500 / length)) ** power
        profile = rise * (1 - (rounded * t * t * (3 - 2 * t) + (1 - rounded) * t))
        x.append(max(0., min(1., profile + tilt * fraction + offset + rng.gauss(0, .022))))
    return x, (length - 1025) / 425


def forward(x):
    h = [1.] + [tanh(sum(a * b for a, b in zip(x, weights))) for weights in layer]
    return h, sum(a * b for a, b in zip(h, head))


for step in range(85000):
    x, label = example()
    features, predicted = forward(x)
    delta = (label - predicted) * .032 / (1 + step / 16000)
    for i, weights in enumerate(layer):
        gradient = delta * head[i + 1] * (1 - features[i + 1] ** 2)
        for j, value in enumerate(x):
            weights[j] += gradient * value
    for i, value in enumerate(features):
        head[i] += delta * value

errors = sorted(abs(label - forward(x)[1]) * 425 for x, label in (example() for _ in range(3000)))
print(f"Synthetic holdout MAE {sum(errors)/len(errors):.1f} cm, p90 {errors[2699]:.1f} cm")
if sum(errors)/len(errors) > 110:
    raise ValueError("Fit failed")


def row(weights):
    return "{" + ", ".join(f"{v:.10g}" for v in weights) + "}"


path = Path(__file__).resolve().parents[1] / "Source/DreamRail/Core/SketchWeights.h"
path.write_text("// Generated with Scripts/train_sketch.py\n#pragma once\nnamespace rail::sketch_model {\n"
                "inline constexpr double hidden[10][17]={\n" +
                ",\n".join("    " + row(weights) for weights in layer) +
                "\n};\ninline constexpr double output[11]=" + row(head) + ";\n}\n")
