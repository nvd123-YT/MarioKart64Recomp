# Spaghetti Gameplay Enhancements

An experimental gameplay mod for **Mario Kart 64: Recompiled**, inspired by gameplay options and traffic systems in SpaghettiKart.

> **Development status:** The mod source is present, but the first automated package build exposed a missing generated-header include. Do not treat this as a ready-to-install release until the build workflow produces a valid `.nrm` package and the gameplay has been tested in-game.

## Intended features

### Toad's Turnpike traffic

The mod adds configurable extra environmental traffic beyond the original vehicles:

- Cars: up to four additional vehicles.
- School buses: up to four additional vehicles.
- Box trucks: up to four additional vehicles.
- Tanker trucks: up to four additional vehicles.

The game has a fixed actor pool. The implementation is designed to leave a reserve of actor slots for items and other course actors, so requested traffic may be capped when the course is already using too many slots.

### Kalimari Desert trains

The experimental settings provide:

- Up to two additional trains.
- Zero to five passenger cars per train.
- An optional tender for single-player trains.

The original game has a fixed train structure and mode-specific rolling-stock behavior. Multiplayer layouts are intended to preserve the original behavior.

### CPU difficulty

The CPU speed multiplier is intended to range from the original speed (1.00x) to a maximum of 1.50x.

## Important limitations

- These traffic vehicles are course objects, not additional AI racers.
- The mod does not increase the number of playable racers.
- It does not provide a 100-racer or 5,000-racer mode. A separate 100-kart experimental race mode is being scoped as an engine-level project.
- The original actor pool contains 100 entries, so the experimental implementation uses conservative limits.
- The train data structures contain five passenger-car entries per train.
- Gameplay behavior and compatibility remain unverified until a successful package build and in-game testing.

## Building

The main project must be checked out with its submodules. From the repository root:

```sh
cmake -S lib/N64ModernRuntime/N64Recomp -B .build/recomp-mod-tool -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build .build/recomp-mod-tool --target RecompModTool --parallel 2
CC=clang-15 LD=ld.lld make -C mods/SpaghettiGameplay clean all
cd mods/SpaghettiGameplay
../../.build/recomp-mod-tool/RecompModTool mod.toml build
```

A successful build should produce:

```
mods/SpaghettiGameplay/build/MK64SpaghettiGameplay.nrm
```

The **Build Spaghetti Gameplay Mod** workflow performs the same compilation and uploads the resulting package as an Actions artifact when successful.

## Installation

Once a verified `MK64SpaghettiGameplay.nrm` package is available:

1. Open Mario Kart 64: Recompiled.
2. Open the in-game **Mods** menu.
3. Install the `.nrm` package.
4. Enable **Spaghetti Gameplay Enhancements**.
5. Adjust the mod's options from its configuration panel.

Do not install an unverified or incomplete build.

## Credits

- HarbourMasters' SpaghettiKart project for the gameplay reference and inspiration.
- The Mario Kart 64 decompilation and the Recomp modding framework for the code references and mod-loading interface.
