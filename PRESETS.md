# Presets K, L and M

DLSS upscaling comes with several networks, called presets. We looked at three transformer presets.

| | K | L | M |
|---|---|---|---|
| RTX 4090, GPU time per frame | 0.39 ms | 0.57 ms | 0.47 ms |
| Thin wire, fast pan | 8.78% missing | none missing | none missing |
| Thin wire, moving on its own | 2.48% missing | 0.21% missing | 0.03% missing |
| How wide a one-pixel wire looks | 1.12 to 1.14 px | 1.34 to 1.37 px | 1.34 to 1.39 px |
| Flicker: width change per frame, moving wire | 0.21 px | 0.21 px | 0.13 px |
| Runs on Metal | yes, 7.3 ms on M3 Max | not ported | yes, 16.4 ms on M3 Max |

RTX numbers: 1110x624 to 1920x1080, two 144-frame scenes run twice in opposite order, first 24 frames of each dropped. The runs repeated byte for byte. The slow end varied a lot more: the 95th percentile was 0.4 ms for K, 2.7 ms for M and 3.6 ms for L.

## K

The lightest of the three and the sharpest: its wire is closest to one pixel wide, and in the fast pan its average error is the lowest. But it loses thin lines when they move fast. The Metal version behaves the same way, with 8.88% and 2.51% missing against 8.78% and 2.48% on RTX. So the gaps come from the network, not from the port.

The Metal version builds on [Netal](https://github.com/nschlaepfer/Netal). Our part was making its output shader faster and measuring it against RTX.

![Preset K on the M3 Max with plain Metal math and with RTX lookup tables](images/k-arithmetic.png)

*Copying the RTX arithmetic made K 1.9 ms slower and changed almost nothing you can see. Bridge scene and test chart drawn for this project.*

## M

The steadiest with thin lines, at 2.2 times the cost of K on the M3 Max. It keeps wires whole but draws them about a third too thick, with a slight bright halo.

![Preset M on the M3 Max beside RTX](images/m-metal-vs-rtx.png)

*The places where the Metal version of M differs most from RTX.*

At 960x540 input it takes 12.7 ms. On the only two RTX frames we have for that size it was as close to RTX as at 1110x624.

## L

The most expensive on RTX, and no better than M in our two scenes. It shares some of its structure with M but does more work per frame. We estimate about 55% more on the Mac, which would mean roughly 23 ms for the network alone at 1110x624. So we did not port it. It could make sense from 640x360 input.

## Which one on a Mac?

On an M3 Max, none of them if frame rate matters. FSR 4 Lite takes 1.9 ms. If you want the steadiest thin lines and can spare 13 to 16 ms, M. Two scenes with thin wires cannot settle the general picture quality.
