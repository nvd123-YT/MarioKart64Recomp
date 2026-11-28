# Mario Kart 64: Recompiled

A native desktop version of **Mario Kart 64**. This project statically recompiles the North American Nintendo 64 release into a program that runs directly on Windows, macOS, and Linux, with modern rendering, display, input, and mod support.

**You must provide your own compatible North American Mario Kart 64 game image.** The project does not include the original game ROM or copyrighted game assets.

## Getting started

1. Obtain your own copy of the North American Nintendo 64 release of Mario Kart 64. A `.z64` image is recommended.
2. Open the project's **Releases** section and choose the download for your operating system. Read the notes for that release because available packages can vary by version.
3. Extract the downloaded archive, or open the installer/package when one is provided.
4. Launch the game and select your game image when prompted.
5. Adjust graphics, audio, and controller settings from the in-game menus.

You do not need to compile the project to play a published build.

## Downloads

Published releases may provide the following packages:

| Platform | Package formats |
|---|---|
| Windows x64 | ZIP package containing the application and required runtime files |
| macOS universal | DMG installer and ZIP archive |
| Linux x86-64 | TAR.GZ archive, AppImage, and Flatpak |
| Linux ARM64 | TAR.GZ archive and AppImage |

Use the package matching your operating system and processor architecture. Do not assume that a package for one platform will run on another. The release notes are the source of truth for the files included in each version.

## Features

### Native recompilation

The original game code is statically recompiled for desktop systems rather than being run as an ordinary Nintendo 64 emulator. The project is built around the original North American game release and is not intended to load arbitrary N64 games.

### Modern rendering

RT64 provides the graphics backend and supports modern rendering features while preserving the look and behavior of the original game. The project aims to retain original visual effects while offering enhancements such as high-resolution rendering and flexible display sizes.

### High-refresh-rate rendering

The renderer can run above the Nintendo 64's original display rate. Increasing the rendering frame rate is intended to improve visual smoothness without speeding up the underlying race simulation.

### Widescreen and ultrawide

The display can use a range of aspect ratios. The HUD can be positioned for a 16:9 presentation when using a wider display.

### Menus and configuration

Use the in-game menus to configure graphics, sound, input, and supported gameplay options. The menus support keyboard, mouse, and controller navigation.

### Local multiplayer

The game supports up to four local players. Connect controllers before starting a race and configure their assignments through the input settings. Player 1 can also use the keyboard.

### Controller options

Configure button mappings and supported controller settings. Stick deadzones and axis inversion can also be adjusted where supported by the selected input device.

### Mod and texture-pack support

The mod system can load optional content that changes supported parts of the game. Mod files can be installed through the in-game mod menu or by dragging supported mod files onto the application window before starting the game. Mods can be enabled, disabled, and configured through the mod menu when they expose settings.

Texture packs can be used with the supported rendering and texture-pack formats.

### Portable mode

To keep configuration, saves, and mods beside the application, place an empty file named `portable.txt` in the same folder as the executable. When portable mode is active, those files are stored alongside the application instead of in the normal user data folders.

## Experimental gameplay enhancements

An experimental **Spaghetti Gameplay Enhancements** mod is being developed alongside this fork. Its intended options include:

- Additional cars, buses, box trucks, and tanker trucks on Toad's Turnpike.
- Additional trains and configurable train consists on Kalimari Desert.
- An optional CPU speed multiplier.

These additions are environmental traffic and CPU-difficulty options. They do **not** increase the number of playable racers. A separate experimental **100-kart race mode** is being evaluated as a longer-term engine project, with a target of one human racer and up to 99 CPU racers. It is not implemented by the traffic mod and must not be mistaken for a working 100-racer or 5,000-racer feature. See [the 100-kart mode development plan](docs/100-kart-mode-plan.md).

The traffic mod is experimental and should not be considered a supported release feature until a packaged mod has passed its build and gameplay checks.

## System requirements

The renderer requires a GPU and driver that support at least one of the project's supported graphics paths:

- Direct3D 12 with Shader Model 6.
- Vulkan 1.2.
- Metal Argument Buffers Tier 2 on macOS.

On x86-64 systems, the CPU must support SSE4.1. ARM64 builds require an ARM64 processor.

For macOS, use a supported version of macOS with Apple Silicon, or a compatible Intel Mac with a sufficiently recent Intel processor. Keep graphics drivers and operating-system updates current, especially when diagnosing startup or rendering problems.

Actual compatibility depends on the operating system, driver, GPU, and package available for the release you are using.

## Saves and configuration files

By default, save data is stored in the following locations:

| Platform | Save folder |
|---|---|
| Windows | `%LOCALAPPDATA%\MarioKart64Recompiled\saves` |
| Linux | `~/.config/MarioKart64Recompiled/saves` |
| macOS | `~/Library/Application Support/MarioKart64Recompiled/saves` |

With portable mode enabled, saves, configuration, and mods are stored in the application folder.

## Frequently asked questions

### Is this an emulator?

No. This is a static recompilation of one specific game. It does not provide a general-purpose N64 emulator and cannot run arbitrary ROMs.

### Which game image is supported?

The supported input is the North American Nintendo 64 release of Mario Kart 64. Other regional releases or unrelated N64 images are not supported. A correctly formatted image is required; a compatible image in another common N64 byte order may be converted by the application.

### Do I need to extract the game assets myself?

No separate manual extraction step is required for the normal end-user workflow. The application loads the required assets from the game image you provide.

### Can I use a different ROM to play another game?

No. The application is built for Mario Kart 64. Mods can alter supported game behavior and content, but they do not turn the application into a general N64 emulator.

### Where are mods installed?

Use the in-game **Mods** menu to install and manage supported mod packages. The portable-mode instructions above explain how to keep mods beside the application.

### Does a higher frame rate make races faster?

The project aims to separate rendering smoothness from gameplay timing. Increasing the display frame rate should not make karts or race timers run faster.

## Troubleshooting

**The application will not start or crashes during startup.** Update the graphics driver and operating system, verify that you downloaded the correct package for your platform, and make sure the required game image is available.

**The game opens but rendering is broken or unstable.** Update the GPU driver first. On Linux, Vulkan support and the driver stack are particularly important.

**The game stutters at a high frame rate.** Disable external frame-rate limiters temporarily and test the frame-rate setting provided by the game. Overlays, capture utilities, and desktop customization software can also interfere with rendering.

**A Linux package does not work on your distribution.** Try another package format offered for the same architecture, such as the Flatpak or AppImage when available. Distribution libraries and graphics drivers can affect compatibility.

**A mod does not load.** Confirm that the file is a supported mod package for this game version, install it through the mod menu, and check whether the mod lists a minimum supported application version.

## Building from source

Building is intended for contributors and users who want to work on the source code. A compatible North American game image is required for the asset-generation and build process.

The full build instructions, dependencies, and platform-specific notes are in [BUILDING.md](BUILDING.md). The guide covers submodule setup, toolchain installation, code generation, and compiling the desktop application.

## Technologies and acknowledgements

This project builds on the work of several open-source projects and contributors:

- **N64: Recompiled** — static recompilation framework.
- **RT64** — graphics and rendering backend.
- **RmlUi** — user-interface and menu framework.
- **lunasvg** and **FreeType** — SVG and font support.
- **moodycamel::ConcurrentQueue** — concurrent queue implementation.
- **Gamepad Motion Helpers** — controller motion processing.
- **Mario Kart 64 decompilation research** — valuable reverse-engineering references, headers, and function documentation.
- **Ares** — reference implementations for RSP vector instructions.

Thank you to the original game developers, reverse engineers, library maintainers, and contributors whose work makes this project possible.
