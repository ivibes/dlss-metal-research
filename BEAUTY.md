# The neural rendering ("beauty") pass

DLSS 5 has a neural rendering pass that runs after upscaling. It repaints light, skin and materials instead of adding resolution. We ran both of its networks on Metal, using the [Metal code proposed for Netal](https://github.com/nschlaepfer/Netal/pull/6).

![The bridge scene without the pass and with three versions of it](images/beauty-bridge.png)

*Our own drawing, one still frame. The pass makes the light warmer and softer, turns yellow lights towards peach and adds slight glow.*

## Speed on the M3 Max

GPU time for the pass alone, on top of rendering and upscaling:

| Network | 640x384 inside | 960x544 inside | 1920x1088 inside |
|---|---:|---:|---:|
| Small | **11.7 ms** | 20.5 ms | 68.1 ms |
| Large | 20.9 ms | 37.3 ms | 123.8 ms |

60 frames each after a warm-up. At the lower sizes, the change is calculated small and applied to the full 1920x1080 picture.

A game at 25 rendered fps has 40 ms per frame. The smallest version alone would bring it to about 19 fps.

## Picture

- On the bridge, the average color change was small: about 2 of 255 levels for the small network and 4 for the large one.
- On a portrait photo the change was larger: deeper shadows, more skin texture, different highlights in the eyes, and up to 39 levels darker in the middle of the face at full size. We do not show it, because it is a real person.
- **The look depends on the internal size.** A larger size is not simply a sharper version of the smaller one.
- It does not repair thin lines. On a moving wire 13.6% of the samples were missing without the pass and 13.8 to 14.4% with it.

## Asynchronous beauty

The first Core ML experiment used random weights and took 120 to 133 ms at 640×384. The new version uses the trained small network. Core ML is configured for CPU and Neural Engine execution. We have no device trace confirming how it split the work.

| Network input | Completed updates per second | Prediction time at the sample |
|---|---:|---:|
| 640×384 | 7.1 | 133 ms |
| 448×256 | 14.6 | 63 ms |

The GPU applies the latest finished change before drawing the interface. Motion vectors move it with the scene and the effect fades where the picture no longer matches. A separate offline estimate puts the GPU work around 2 ms per rendered frame. The prediction times above are measured in the background. [See the paired GPU tests and raw data](M5.md).

The bridge now handles HDR exposure and restores bright highlights. In an early game test at 1280×720 with 640×384 beauty, the sample at frame 480 showed 3.9 updates per second and a result six frames old. That build predates scheduling the next input early. The later offline rates need a new gameplay check.

## Picture limits

In an earlier reuse test the error around moving objects reached 6 to 8 levels after two frames, even with motion correction. Flat areas can also show square speckle at small sizes. Inspect moving faces, lighting changes and newly revealed edges before drawing conclusions. We have no matched NVIDIA beauty comparison.
