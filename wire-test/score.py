#!/usr/bin/env python3
"""Scores 1920x1080 linear RGBA16F frames (0.rgba16f to 143.rgba16f) of the one-pixel wire.

    python3 score.py SCENE FRAMES [REFERENCE]     SCENE is object or fast. REFERENCE adds the PSNR against other frames.

A gap is a column where even the darkest of the five pixels across the wire is brighter than 0.60.
The first 24 frames are warm-up. PSNR is over all pixels in linear RGB with peak 1.
"""
import sys
from math import log10
from pathlib import Path

import numpy as np


def load(folder, i):
    return np.fromfile(Path(folder) / f'{i}.rgba16f', '<f2').reshape(1080, 1920, 4)


def wire(scene, frame, i):
    x = np.arange(96, 1824)
    travel = i * .31 if scene == 'object' else 1.25 * min(i % 48, 48 - i % 48)
    center = 93 + 4 * 170 + .065 * (x + .5 - 960) + travel
    y = center.astype(int) + np.arange(-4, 5)[:, None]
    code = np.rint(np.clip(frame[y, x, 0].astype('f4'), 0, 1) * 255)
    return 100 * (code[2:7].min(0) > 153).mean(), (np.sum(204 - code, axis=0) / (255 * .775)).mean()


if __name__ == '__main__':
    if len(sys.argv) not in (3, 4) or sys.argv[1] not in ('object', 'fast'):
        sys.exit(__doc__)
    scene, folder, reference = sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) == 4 else None
    rows, error = [], []
    for i in range(24, 144):
        frame = load(folder, i)
        rows.append(wire(scene, frame, i))
        if reference:
            error.append(((frame[..., :3].astype('f4') - load(reference, i)[..., :3].astype('f4')) ** 2).mean(dtype='f8'))
    gaps, width = np.mean(rows, axis=0)
    print(f'{scene}: gaps {gaps:.2f}%, wire width {width:.2f} px' + (f', PSNR {-10 * log10(np.mean(error)):.2f} dB' if reference else ''))
