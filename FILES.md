# Files we used

Nothing on this page is hosted here. The list shows exactly which files the results come from, so you can check that yours are the same. All of them stay under their owners' licenses.

## NVIDIA

| Used for | File | Version | Size in bytes | Official source |
|---|---|---|---:|---|
| Presets K and M on the Mac | `nvngx_dlss.dll` | 310.8.0.0 | 58,956,400 | none found, see below |
| Frame generation on the Mac | `nvngx_dlssg.dll` | 310.8.0.0 | 7,453,808 | none found, see below |
| Beauty pass on the Mac | `nvngx_dlssnr.dll` | 310.9.16.0 | 266,424,944 | [RTX Remix 1.6.1](https://github.com/NVIDIAGameWorks/rtx-remix/releases/tag/remix-1.6.1) |
| K, L and M on the RTX 4090 | `libnvidia-ngx-dlss.so.310.9.16`, release build | 310.9.16 | 59,481,944 | [NVIDIA/DLSS v310.9.16](https://github.com/NVIDIA/DLSS/blob/v310.9.16/lib/Linux_x86_64/rel/libnvidia-ngx-dlss.so.310.9.16) |

SHA-256:

```
c85f971ce023c9f3492fc7455f0b01a24ba18ea39636407a846902c4360b0b7e  nvngx_dlss.dll
5d5cbf14d2727d47f93fd10bf77bd91708ae122482a6f86fd564971641ebd47b  nvngx_dlssg.dll
2bc19bc09a7b89dd44f73e2ac0108fcc586e2154bdd0830f242f4f040e28789f  nvngx_dlssnr.dll
30982c937afed85c96b8d313323de9a650a2eec6de1bb0f714b21750f4ce98f6  libnvidia-ngx-dlss.so.310.9.16
```

`nvngx_dlssnr.dll` is inside `rtx-remix-for-x64-games-release-remix-1.6.1.zip` (557,087,446 bytes), SHA-256 `7dd1d44492a609050e44b0e3581cec31135d1ed88b4a91123b4faae91955716a`.

**Where the 310.8.0.0 files came from.** NVIDIA's public DLSS repository goes from 310.7.0 to 310.9.1, without 310.8.0. Our copies came from the archive of [DLSS Swapper](https://github.com/beeradmoore/dlss-swapper), a community tool that is not made by NVIDIA. A game you own may include the same version. Whatever the source, compare the checksum. Other versions are untested here.

To check a file on a Mac:

```sh
shasum -a 256 nvngx_dlss.dll
```

## Other projects

| Used for | Project | Version |
|---|---|---|
| Preset K, frame generation | [Netal](https://github.com/nschlaepfer/Netal) | commit `bc50c7f4` |
| Beauty pass, Metal code | [Netal pull request 6](https://github.com/nschlaepfer/Netal/pull/6) | commit `f5210f02` |
| Beauty pass, model conversion | [MLX-DLSS](https://github.com/iamwavecut/MLX-DLSS) | commit `e6e030ca` |
| FSR 4 on the Mac | [fsr4-native-macos v4.7](https://github.com/UzenUPoZiTiV4ik/fsr4-native-macos/releases/tag/crossover-v4.7) | `fsr4-mac-v4.7-crossover.zip`, SHA-256 `089e0ca4e0d5045406e2b8fe5a0c47d2b0fdce89beb9abbf58168b2d3b904e7c` |
| MetalFX | part of macOS | 27.2 |

Netal's [model setup page](https://github.com/nschlaepfer/Netal/blob/bc50c7f4cc16bb2f86c25be16ce72ca4c8896356/docs/MODEL_SETUP.md) explains how that project handles a DLL you supply yourself. For Preset M there are no public instructions. This repository does not include our conversion.

## Read the license first

NVIDIA's [RTX SDK license](https://github.com/NVIDIA/DLSS/blob/main/LICENSE.txt) forbids reverse engineering, and does not allow passing the SDK files on by themselves. A public download is not permission to convert or share a file. We cannot tell you what is allowed where you live.
