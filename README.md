# DLSS on Apple GPUs: research notes

Can NVIDIA's DLSS networks run on a Mac, how fast, and how close to a real RTX card? This repository has the results, the methods and the test tools of a private research project from December 2026.

**It does not contain a working DLSS port.** There are no NVIDIA files, weights or shaders here. See [what is left out](#what-is-left-out).

## Answers

All Mac numbers are from one M3 Max (30 GPU cores, 36 GB, macOS 27.2). Upscaling is 1110x624 to 1920x1080.

| Question | Answer |
|---|---|
| Does DLSS upscaling run on Metal? | Yes. Presets K and M run, at 7.3 and 16.4 ms per frame. |
| Does it look like RTX? | Close, not identical. About 62 to 64 dB against an RTX 4090 for K and 50 to 52 dB for M. |
| Is it faster than what a Mac already has? | No. FSR 4 Lite takes 1.9 ms and MetalFX 0.35 ms. |
| Is it better? | For thin moving lines, Preset M is. See the picture below. |
| Does DLSS frame generation help? | No. At best it costs the GPU as much as MetalFX frame interpolation. |
| Can the Neural Engine take over? | Only the small convolution parts of frame generation. Transformers are far too slow there. |
| Is the neural rendering ("beauty") pass usable? | Not on this Mac. The smallest version takes 11.7 ms on top of everything else. |

The M5 has neural accelerators in its GPU cores and could change this. Nobody has tested it here.

![One-pixel wires in motion on an RTX 4090: K breaks up, M and L stay whole](images/rtx-presets.png)

## Read on

- [RESULTS.md](RESULTS.md): every measurement, with its limits
- [PRESETS.md](PRESETS.md): K, L and M compared, on RTX and on the Mac
- [BEAUTY.md](BEAUTY.md): the neural rendering pass, with pictures
- [OPTIMIZATION.md](OPTIMIZATION.md): how Preset M went from 24.7 to 16.4 ms, and what did not help
- [FILES.md](FILES.md): the exact files behind these results, with official links and checksums
- [wire-test](wire-test/): the test scene and the scoring. It works with any temporal upscaler.
- [neural-engine-frame-tests](https://github.com/ivibes/neural-engine-frame-tests): the Neural Engine speed test, and the frame generation patch

## What is left out

- **NVIDIA's DLLs and model weights.** They belong to NVIDIA. Its [license](https://github.com/NVIDIA/DLSS/blob/main/LICENSE.txt) does not allow redistribution.
- **The Metal shaders for Preset M and the code around them.** They are translated from NVIDIA's code. The same license forbids reverse engineering and derived works, so they stay private. So do the tensor layouts and launch parameters.
- **The full sets of output frames.** Only pictures and crops of scenes we drew ourselves are shown.

Please do not open issues that ask for these files.

The work on Preset K, frame generation and the beauty pass builds on [Netal](https://github.com/nschlaepfer/Netal), a public project that has its own notes on these rights.

## How this was made

Prepared with two AI models, **Astra 6.3** and **Claude Opus 5.6**, working on my Mac. They wrote the code, ran the tests and wrote these documents on my behalf.

## License

MIT for the text and code here, see [LICENSE](LICENSE). DLSS and RTX are trademarks of NVIDIA. This project has no connection to NVIDIA, AMD or Apple.
