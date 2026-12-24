# Results

Mac: Apple M3 Max, 30 GPU cores, 36 GB, macOS 27.2. Times are GPU time per frame, measured offline with no game running unless stated. "RTX" is an RTX 4090 with NVIDIA's official Linux runtime 310.9.16. The Mac used networks from version 310.8.0.0, so the two sides may differ slightly.

## Upscaling speed on the M3 Max

| Upscaler | 1110x624 to 1920x1080 | 960x540 to 1920x1080 |
|---|---:|---:|
| MetalFX temporal | 0.35 ms | 0.31 ms |
| FSR 4.1.2 INT8 Lite with pixel fix | 1.94 ms | 1.89 ms |
| DLSS Preset K, fastest version | 7.31 ms | not measured |
| DLSS Preset M, fastest version | 16.40 ms | 12.70 ms |

For comparison, the RTX 4090 needs 0.39 ms for K, 0.47 ms for M and 0.57 ms for L (medians of the evaluation alone).

## Distance from the RTX picture

120 scored frames per scene for M, 32 for K. PSNR over linear RGB with peak 1.

| Version | Camera pan | Moving wire |
|---|---:|---:|
| K, `log2` and `exp2` from Metal | 63.77 dB | 61.63 dB |
| K, fastest | 63.68 dB | 61.64 dB |
| M, first version | 49.71 dB | 52.46 dB |
| M, fastest | 49.72 dB | 52.48 dB |

- Most of each frame is flat background, so these numbers look better than thin lines do on their own.
- M at 960x540 was compared on only two RTX frames: 48.05 dB, against 48.16 dB for 1110x624.
- No version reproduces RTX exactly. The readback log cannot confirm which preset RTX ran for the K frames.

## Thin lines in motion

A gap is a place where a one-pixel wire disappears. The [wire test](wire-test/) explains the scoring.

**On the RTX 4090**, same inputs for all three:

| Preset | Fast pan, gaps | Moving wire, gaps | Wire width in the pan |
|---|---:|---:|---:|
| K | 8.78% | 2.48% | 1.14 px |
| L | 0.00% | 0.21% | 1.37 px |
| M | 0.00% | 0.03% | 1.39 px |

M and L keep the wire whole but make it thicker.

**On the M3 Max:**

| Upscaler | Still | Slow pan | Fast pan | Moving wire |
|---|---:|---:|---:|---:|
| DLSS K | 0% | 0% | 8.86% | 2.48% |
| MetalFX temporal | 0% | 0.36% | 2.58% | 1.30% |
| FSR 4 Lite with pixel fix | 0% | 0.01% | 0.83% | 8.60% |
| DLSS M, first version | not measured | not measured | 0.00% | 0.02% |

![One-pixel wires on the M3 Max with K, MetalFX and FSR 4](images/m3max-upscalers.png)

- A higher input resolution helped more than changing the upscaler. At 1284x722, K dropped from 8.86% to 0.10% in the fast pan.
- The wrong jitter sign ruins every upscaler: K went from 2.48% to 16.38% on the moving wire. Check that first if thin lines break up.

## Frame generation

1920x1080 output, 30 generated frames per second beside a constant GPU load, mean of four alternating runs:

| Method | GPU time taken per generated frame | Delay until ready |
|---|---:|---:|
| DLSS frame generation on the GPU | 2.51 ms | 21.8 ms |
| Its convolutions on the Neural Engine | 0.93 ms | 14.7 ms |
| MetalFX frame interpolation | 0.88 ms | 6.3 ms |

The patch and the image comparison are in [neural-engine-frame-tests](https://github.com/ivibes/neural-engine-frame-tests/tree/main/netal-frame-generation).

## Neural rendering pass

DLSS also has a pass that repaints lighting, skin and materials. We ran its two networks after upscaling:

| Network | Internal size | GPU time |
|---|---|---:|
| Small | 640x384 | 11.7 ms |
| Small | 960x544 | 20.5 ms |
| Small | 1920x1088 | 68.1 ms |
| Large | 640x384 | 20.9 ms |
| Large | 1920x1088 | 123.8 ms |

On the one portrait we tried, it deepened shadows, added skin texture and shifted the colors. It has not been compared with an NVIDIA GPU or tried in a game.

## Neural Engine

| Network | GPU | Neural Engine |
|---|---:|---:|
| Preset M, network only | 14.6 ms | about 107 ms |
| Small neural rendering network, 640x384 | 11.7 ms with all passes | 120 to 133 ms, network only |

Both fit on the Neural Engine completely, but are 7 to 11 times slower there. The neural rendering test used random weights. Small convolution networks do well, see the [speed test](https://github.com/ivibes/neural-engine-frame-tests).

## In a game

Preset M with DLSS frame generation ran in one demanding game for a short night session, with the first, slow version (24.8 ms). It rendered about 15 fps and showed about 27. The upscaler and frame generation each finished at least 610 frames without a GPU error. The faster versions have only been tested offline.
