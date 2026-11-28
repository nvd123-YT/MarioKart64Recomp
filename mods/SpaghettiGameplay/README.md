# Spaghetti Gameplay Enhancements

An optional `.nrm` mod for **Mario Kart 64: Recompiled**. It ports practical gameplay ideas from [HarbourMasters/SpaghettiKart](https://github.com/HarbourMasters/SpaghettiKart) into the existing static recompilation using its supported mod hooks.

## Features

- **CPU speed multiplier:** choose between vanilla CPU top speed (1.00x) and a SpaghettiKart-style harder speed boost (up to 1.50x).
- **Toad's Turnpike traffic:** add up to four cars, school buses, box trucks, and tanker trucks of each type.
- **Kalimari Desert trains:** add up to two extra trains; set the passenger-car count from zero to five and toggle the tender in single-player.
- **Actor-pool protection:** the mod reserves twelve actor slots for items and other gameplay actors. The requested traffic is capped by available space rather than consuming the entire original actor pool.

## Build

The repository must be checked out with submodules:

```sh
cmake -S lib/N64ModernRuntime/N64Recomp -B .build/recomp-mod-tool -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build .build/recomp-mod-tool --target RecompModTool --parallel 2
CC=clang-15 LD=ld.lld make -C mods/SpaghettiGameplay
cd mods/SpaghettiGameplay
../../.build/recomp-mod-tool/RecompModTool mod.toml build
```

The package is produced as `build/MK64SpaghettiGameplay.nrm`. The workflow **Build Spaghetti Gameplay Mod** performs this build and uploads the mod as an Actions artifact.

## Installation

Copy `MK64SpaghettiGameplay.nrm` into the game's `mods` folder, enable **Spaghetti Gameplay Enhancements** in the in-game Mods menu, then adjust its config options.

## Compatibility notes

The original MK64 actor pool is fixed at 100 entries, and each original train has five passenger-car slots. This port therefore uses conservative limits (four extra vehicles per Toad's Turnpike vehicle type and up to two additional trains) rather than copying SpaghettiKart's much higher developer-menu maxima. The extra vehicle / train logic is separate from normal player storage and does not claim to provide more than eight racing karts.

The official SpaghettiKart project itself documents that races with more than eight players are not currently supported. A 5,000-kart mode would require a separate redesign of player storage, race logic, collision, camera, AI, and rendering.

## Credits

- HarbourMasters SpaghettiKart for the gameplay options and reference implementation.
- sonicdcer's Mario Kart 64 decompilation and mod template for the MK64 recomp modding API.
