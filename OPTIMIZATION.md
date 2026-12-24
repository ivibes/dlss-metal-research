# How Preset M got faster

Preset M is a window transformer with 12 weighted stages, plus shaders that prepare the input and build the output. Everything here is GPU time per upscale on one M3 Max, 1110x624 to 1920x1080.

| Step | Time | Output |
|---|---:|---|
| Exact arithmetic in 32-bit floats | 40.6 ms | reference |
| Half-precision matrix sums | 24.7 ms | as close to RTX as the reference |
| Working values kept in registers | 18.8 ms | byte-identical to 24.7 ms |
| Cheaper number conversions | 17.1 ms | byte-identical to 24.7 ms |
| Relaxed math in the input and output shaders | 16.4 ms | as close to RTX |

"As close" means within 0.02 dB on 240 scored frames. "Byte-identical" was checked on 288 full frames.

## What helped

1. **Half precision for the matrix sums.** The weights are 8-bit floats and convert to half without loss. Summing in half instead of 32-bit saved 39%.
2. **Registers instead of threadgroup memory.** The first version passed attention values and intermediate sums through threadgroup arrays. Each trip needs a barrier across the SIMD group: 43 to 83 per window. Keeping the values in registers cut that to 11 to 19 and saved 6 ms.
3. **Fixed shapes for the first and last projections.** Direct loads and stores replaced general matrix code. In a per-stage profile, those steps fell from 5.3 to 1.9 ms.
4. **No imitation of the other GPU's denormal handling.** A wrapper that flushed tiny numbers to zero did nothing useful on Metal.
5. **Relaxed math, but only outside the network.** It saved 0.7 ms with no measurable loss.

## What did not help

- **Two windows at once per threadgroup.** Slower than one after the other.
- **Dropping the rounding of activations to 8 bits.** It saved only 0.5 ms and cost 7 dB on the moving wire. The network seems to rely on that rounding.
- **Relaxed math inside the network.** Another 0.6 ms, but the picture moved further from RTX.
- **Lookup tables measured on an RTX 5090** for `log2` and `exp2`, tested on Preset K. 1.9 ms slower, with no visible benefit.
- **The Neural Engine.** See the [results](RESULTS.md#neural-engine).

## Where the time goes now

The network takes 14.6 of the 16.4 ms, most of it in the transformer blocks. The shaders around it take 1.8 ms. A big further gain on this chip looks unlikely. On an M5, the matrix sums could move to the neural accelerators in the GPU cores. The [first tensor variants](M5.md) now run on the M3 Max. Testing on M5 hardware is still open.

## How we checked

- Compare every candidate with stored RTX frames **and** with the previous version. A speed-up that changes no byte needs no debate about quality.
- Run variants in turn, never one after the other in blocks. Drop the first 24 frames.
- Close everything else that uses the GPU. We threw away a set of timings because a game was still open.
- Test history on purpose. Resetting it, freezing the jitter or shifting the phase must make the picture worse. If not, the test does not cover it.
