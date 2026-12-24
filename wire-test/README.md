# Wire test

Six thin tilted lines, 0.75, 1 and 1.5 output pixels wide, on a plain background. They move in known ways, so the correct picture is known exactly. Thin lines are where temporal upscalers fail first.

```sh
clang++ -std=c++20 -O2 test.cpp -o test && ./test
clang++ -std=c++20 -O2 make.cpp -o make
./make object 1110 624 frames-object
```

- **Scenes:** `still`, `pan`, `pan-x`, `fast` (reversing pan), `object`, `object-x` (only three lines move), `parallax`, `reverse`.
- **Input sizes:** 1110x624 or 1284x722, for 1920x1080 output. 144 frames, about 2 GB per scene at most.
- **Files per frame:** `.rgba16f` linear color, `.rg16f` backward motion in input pixels without jitter, `.r32f` reversed depth. `frames.csv` holds the jitter. Reset the history on frame 0.

Run your upscaler on the folder and save its output as linear 1920x1080 RGBA half floats, `0.rgba16f` to `143.rgba16f`. Then score the one-pixel wire (needs NumPy):

```sh
python3 score.py object my-output
python3 score.py object my-output reference-output
```

`score.py` knows the `object` and `fast` scenes. It counts gaps where the wire is missing, measures how wide it looks (ideal: 1 px) and optionally gives the PSNR against other frames.

This is a synthetic test. It says little about texture, lighting or real camera motion.
