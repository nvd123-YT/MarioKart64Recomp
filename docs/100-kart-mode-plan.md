# 100-Kart Experimental Race Mode

## Goal

Explore a separate race mode with **100 total karts on the course**: one human-controlled kart and up to 99 CPU-controlled karts. This is a proposed development target, not an implemented feature.

The mode must be optional. The existing eight-kart experience, local multiplayer, normal Grand Prix, saves, and standard race flow must remain unchanged.

## Why this is not a settings-only change

The original MK64 code and SpaghettiKart still assume an eight-player race in core systems:

- `NUM_PLAYERS` is defined as 8.
- The player runtime exposes eight named player pointers (`gPlayerOne` through `gPlayerEight`).
- The graphics pool sizes kart and shadow matrix storage using an eight-player assumption (four local viewports per player slot).
- Race ranking, lap tracking, AI behavior, player controller state, and several render/update paths use fixed player-indexed data.

SpaghettiKart's own FAQ states that racing with more than eight players is unsupported without significant changes. The static recompilation cannot safely bypass these assumptions by writing past the original arrays.

## Intended behavior

- A selectable race size with supported values increasing toward 100.
- One human player plus CPU-controlled entrants; the other 99 slots are not separate physical controllers.
- Existing local multiplayer remains capped at its current supported count.
- AI-only racers do not receive independent cameras, HUDs, or controller ports.
- Full race positions and lap progress are tracked for every entrant.
- Distant racers use reduced simulation and rendering detail, with closer racers receiving higher update priority.
- The standard eight-player mode remains the default.

## Required engine work

### 1. Separate race entrants from local player devices

Introduce a race-entrant representation with stable IDs, character IDs, AI state, lap progress, race position, and physics state. Keep controller and camera ownership separate so 100 entrants do not imply 100 controllers or 100 viewports.

### 2. Expand all player-indexed gameplay systems

Audit and replace fixed eight-entry assumptions in:

- Player initialization and spawn placement.
- AI decision, pathfinding, steering, speed, recovery, and item behavior.
- Position ranking, lap counts, checkpoints, race completion, and results.
- Item targeting, player-to-player collision, kart collision, and effects.
- Respawn, Lakitu behavior, sounds, rumble, and player-specific state.
- Race setup, character selection, menus, and results screens.

Do not resize only `gPlayers`: every parallel array and every function that assumes IDs 0–7 must be addressed.

### 3. Build a scalable rendering path

The current matrix-pool sizing assumes the original player count. A 100-kart mode needs bounded render work:

- Distance-based visibility and level-of-detail.
- A fixed matrix and display-list budget.
- Prioritized updates for nearby and relevant racers.
- Avoidance of per-kart allocations every frame.
- Stable frame pacing when many racers enter the same camera view.

### 4. Preserve original mode behavior

Keep original modes on the original code path. The expanded race mode should run behind an explicit opt-in setting and have a clean fallback to eight racers if its resource budget is exceeded.

## Development milestones

| Milestone | Target field size | Purpose |
|---|---:|---|
| A | 8 | Record baseline performance and race behavior |
| B | 12 | Prove entrant storage and ranking can exceed eight |
| C | 16 | Validate AI, collisions, lap progress, and race results |
| D | 32 | Add prioritized updates and rendering limits |
| E | 50 | Stress-test crowded tracks and item interactions |
| F | 100 | Experimental maximum, subject to measured performance |

Each milestone must pass race-start, lap-count, finish-order, reset, and crash checks before increasing the target size.

## Acceptance criteria for the 100-kart option

- The selected field size is the actual number of entrants spawned and tracked.
- One human kart can finish a race with 99 CPU opponents.
- All entrants receive valid positions, lap counts, and finish results.
- No player-indexed arrays are accessed out of bounds.
- Standard eight-player races and existing local multiplayer still work.
- Performance stays within a measured frame-time budget on supported desktop hardware.
- If the engine cannot safely support the selected field size, it rejects the setting or reduces it explicitly rather than silently spawning fewer karts.

## Relationship to the traffic mod

The Spaghetti Gameplay Enhancements mod is a separate, smaller feature set for Toad's Turnpike traffic, Kalimari Desert trains, and CPU difficulty. Those systems use environmental vehicle structures and the original actor pool; they are not a substitute for the race-entrant engine work described here.

The 100-kart mode should be developed as a separate engine feature after the traffic mod builds and its in-game behavior has been validated.
