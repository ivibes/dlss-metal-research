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

## On the Neural Engine

The small network at 640x384 fits completely, but takes 120 to 133 ms there. Only its low-resolution middle part is reasonable, at 10 ms. Moving that part would free roughly 4 ms of GPU time by our estimate, and about 7 ms would stay on the GPU. We did not build that. These tests used random weights.

## Running it less often

We also tried to reuse an older result for newer frames. After two frames, the error around moving objects was 6 to 8 levels, even with motion correction. That is visible, so we would not use it that way.

## Not tested

No comparison with an NVIDIA GPU. No game, no HDR, no moving faces. In a game it would have to run before the interface is drawn, or it would repaint that too.
