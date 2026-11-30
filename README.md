# Mario Kart 64: Recompiled

**Mario Kart 64: Recompiled** is a native PC port of the North American Nintendo 64 release of *Mario Kart 64*. It uses static recompilation to translate the original game into native code and uses **RT64** as its rendering engine.

The goal is to preserve the original game's feel while making it easier to play on modern hardware, displays, and controllers.

> **You must provide your own legally obtained North American Mario Kart 64 ROM.** This project and its release packages do not include the game ROM or original game assets.

## Getting started

### Download

Open the **Releases** section on this project page and choose the package for your operating system.

| Platform | Available package |
| --- | --- |
| Windows 64-bit | ZIP archive |
| macOS | Universal DMG or ZIP (Intel and Apple silicon) |
| Linux x86_64 | AppImage, Flatpak, or tar.gz |
| Linux ARM64 / aarch64 | AppImage or tar.gz |

A `SHA256SUMS` file is included with each release to verify downloaded files.

### Install and launch

**Windows**
1. Download and extract the Windows x64 ZIP archive.
2. Keep the extracted files together.
3. Launch `MarioKart64Recompiled.exe`.

**macOS**
1. Open the universal DMG.
2. Copy the application to your Applications folder.
3. Launch the application.

The universal build supports both Intel-based Macs and Apple silicon Macs.

**Linux**
- **AppImage:** Make the downloaded file executable, then launch it. From a terminal, you can use `chmod +x MarioKart64Recompiled*.AppImage` and then run the AppImage.
- **Flatpak:** Install the downloaded Flatpak bundle with your distribution's Flatpak software manager or with `flatpak install --user ./MarioKart64Recompiled-*.flatpak`.
- **tar.gz:** Extract the archive and run the included executable.

On Steam Deck, switch to Desktop Mode, download and extract the Linux package, add the executable or AppImage to Steam, and then return to Gaming Mode.

### First launch and ROM setup

1. Start Mario Kart 64: Recompiled.
2. In the launcher, choose the ROM selection option.
3. Select your own North American Mario Kart 64 ROM.
4. Start the game.

The project loads the required game data from the ROM you provide. You do not need to extract the ROM's files manually.

The supported game is the **North American Nintendo 64 release**. This is a dedicated recompiled port, not a general-purpose emulator: it will not run arbitrary N64 games or unrelated Mario Kart ROMs. ROM files in formats other than `.z64` can be converted automatically when they contain the supported game.

## Features

### Native desktop builds

Prebuilt releases are provided for Windows, macOS, and Linux. The macOS package is universal for Intel and Apple silicon, and Linux packages are available for x86_64 and ARM64.

### Modern rendering with RT64

RT64 provides the rendering engine. The project preserves the look and behavior of the original game's visual effects while adding modern display and rendering options.

### High-framerate rendering

The game can render at high refresh rates instead of being limited to the original display frame rate. Game visuals such as scenery, texture scrolling, effects, and most HUD elements are designed to remain smooth at higher rendering rates.

The rendering frame rate can be configured in the graphics menu. Changing the rendering frame rate does **not** change the game's gameplay speed.

### Widescreen and ultrawide displays

The game supports widescreen and ultrawide aspect ratios. Most visual effects are adjusted for wider displays, and the HUD can optionally remain positioned within a 16:9 area when playing on an ultrawide monitor.

Some cutscene animations may show minor visual quirks near the edges at very wide aspect ratios.

### Four-player local multiplayer

Connect up to four controllers for local multiplayer. Controllers are assigned to the first available Nintendo 64 player port. Each controller sends input to its assigned player, and rumble is sent to the controller that requested it.

Player 1 can also use the keyboard alongside the first controller.

### Controller and input settings

Configure input mappings and adjust available control options from the in-game menus. Options include stick deadzones and X/Y axis inversion.

### In-game configuration menus

The menus provide settings for graphics, gameplay, controls, and audio. They can be navigated with a mouse, keyboard, or controller.

### Mod and texture-pack support

The project supports community-created mods and texture packs. Mods can change existing game content and can also add or modify features.

To install a mod:
1. Open the game launcher.
2. Drag the mod file onto the game window before starting the game, or use **Install Mods** in the mod menu.
3. Open the mod menu to enable or disable installed mods.
4. Configure individual mods there when they provide their own options.

Only use mods made for Mario Kart 64: Recompiled. A mod intended for a different game, emulator, or version may not work.

### Input responsiveness

The project is designed to keep input latency low. For the best results, use the in-game frame-rate setting rather than forcing a separate frame-rate limit through your graphics driver.

## System requirements

A compatible graphics device is required. The GPU must support at least one of the rendering paths used by the project:

- **Windows:** Direct3D 12 with Shader Model 6, or a supported Vulkan 1.2 driver.
- **Linux:** Vulkan 1.2.
- **macOS:** Metal with Argument Buffers Tier 2 support.

On x86-64 systems, the CPU must support **SSE4.1**. ARM64 builds require an ARM64 processor.

For macOS, use Apple silicon or a supported Intel Mac running macOS 13 or newer. Actual compatibility can vary with GPU model, operating-system version, and graphics-driver quality. Keeping your operating system and graphics drivers up to date is recommended.

## Saves, settings, and portable mode

### Save-file locations

Save data is stored in your user profile by default:

| Operating system | Save directory |
| --- | --- |
| Windows | `%LOCALAPPDATA%\MarioKart64Recompiled\saves` |
| Linux | `~/.config/MarioKart64Recompiled/saves` |
| macOS | `~/Library/Application Support/MarioKart64Recompiled/saves` |

Back up this folder before reinstalling the application, changing builds, or making substantial mod changes.

### Portable mode

To keep saves, configuration files, and mods alongside the application:

1. Open the folder containing the `MarioKart64Recompiled` executable.
2. Create an empty file named `portable.txt` in that same folder.
3. Launch the application.

When portable mode is enabled, the application's saves, configuration, and mods are stored in the application folder instead of the normal user-profile locations. Make sure that folder is writable.

## Troubleshooting

### The application crashes or does not start

- Update your graphics drivers and operating system.
- Confirm that your GPU supports one of the required graphics APIs.
- Close overlays and graphics-injection tools temporarily. Software such as MSI Afterburner or other on-screen overlays can interfere with rendering.
- Make sure the application was fully extracted before launching it; do not run it from inside the ZIP archive.
- Confirm that you selected a valid North American Mario Kart 64 ROM.

### The game stutters

- Disable external frame-rate limiters in driver-control software.
- Adjust the frame-rate setting in the in-game graphics menu.
- Temporarily disable overlays, screen recorders, and animated desktop software to check whether they are affecting performance.

### The game does not recognize a ROM

This project only supports the North American Nintendo 64 release of Mario Kart 64. It is not an emulator for arbitrary ROMs. Verify that your file is a complete dump of the supported release and select that file in the launcher.

### A mod does not load or causes problems

- Verify that the mod was made for Mario Kart 64: Recompiled.
- Check that the mod was installed through the launcher or the supported mod-install flow.
- Disable the mod and restart the game to determine whether it is responsible.
- Back up your saves before testing unfamiliar mods.

### Linux graphics problems

Vulkan support depends on the GPU and the installed driver. Install current drivers for your hardware. If one package format does not work on your distribution, try another Linux package supplied with the release.

## Building from source

Building is optional. Prebuilt application packages are available in the **Releases** section.

For source builds, submodules, ROM preparation, recompilation tools, dependencies, and platform-specific build commands, see the project's [Building Guide](BUILDING.md).

A legally obtained North American Mario Kart 64 ROM is required for the build process. The ROM and generated game assets are not distributed with this project.

## Credits and acknowledgements

This project builds on the work of several open-source projects and contributors:

- **N64: Recompiled** — static recompilation infrastructure.
- **RT64** — rendering engine.
- **RmlUi** — launcher and in-game user interface.
- **lunasvg** — SVG rendering used by the interface.
- **FreeType** — font rendering.
- **moodycamel::ConcurrentQueue** — concurrent queues and synchronization utilities.
- **Gamepad Motion Helpers** — controller motion and sensor-fusion utilities.
- **Mario Kart 64 decompilation project** — research, headers, and function information used when implementing game modifications.
- **Ares** — reference implementations for RSP vector instructions.
- **thecozies** — launcher and configuration-menu design and implementation contributions.

Please review the included [license](COPYING) for licensing and distribution terms.

---

*Mario Kart 64 is a trademark of Nintendo. This project is an independent fan project and is not affiliated with, endorsed by, or sponsored by Nintendo. You must provide your own game copy.*