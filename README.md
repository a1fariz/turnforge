# Turnforge

A small, offline turn-based tactical game built with C++17 and raylib 5.5.

**Current version:** v0.6.0 · **Verified platform:** Windows · **Genre:** 2D tactical strategy

Move across an 8x8 arena (two selectable layouts), choose between attacking and guarding, preview enemy reactions before committing, and defeat two enemies. The project focuses on BFS pathfinding, deterministic enemy AI, validated gameplay rules, and a playable Windows build.

![Turnforge gameplay](docs/screenshots/v0.6/02-gameplay.png)

[Demo](#local-gameplay-demo) · [Gameplay](#gameplay) · [Play and controls](#play) · [Build](#build-on-windows) · [Design](#design) · [Measured results](#measured-results) · [Tests](#automated-rendering-checks) · [Attribution](#scope-and-attribution)

## Local gameplay demo

A 66-second scripted replay shows wall rejection, a BFS route, enemy intentions, Guard reducing an actual hit, combat, and victory in one complete match on Arena 01. The generated video is `dist/Turnforge-Demo.mp4` (1280×720, 30 FPS, H.264; silent). Published builds and demo notes are on [GitHub Releases](https://github.com/a1fariz/turnforge/releases/tag/v0.6.0) and the [portfolio case study](https://alfarizi.my.id/work/turnforge).

[![Demo poster](docs/screenshots/demo-poster.png)](docs/demo.md)

[Storyboard, recording instructions, and verification](docs/demo.md). From a built source checkout, run:

```powershell
powershell -ExecutionPolicy Bypass -File scripts/record-demo.ps1
```

The recorder renders offline at a fixed time step and labels the result `SCRIPTED REPLAY`. Video frame rate is separate from live rendering performance. Current gameplay/performance evidence is in [v0.6 verification](docs/v0.6-verification.md).

## Gameplay

Control a teal-cloaked knight against a goblin and a hooded bandit across two selectable 8×8 presets (`[1] ARENA 01` Latihan Taktik or `[2] ARENA 02` Jembatan Sempit). Use walls, bridge choke points, and movement range to choose an approach, focus attacks to remove an enemy, or spend your attack on Guard. Defeat both enemies to win; reaching zero HP ends the match immediately.

| Rule | Player | Each enemy |
|---|---|---|
| Starting HP | 12 | 6 |
| Damage per attack | 3 | 2, reduced to 1 against Guard |
| Movement per turn | Up to 3 tiles | Up to 2 tiles |
| Attack range | One orthogonal neighbor | One orthogonal neighbor |
| Actions per turn | Up to one move and one attack or Guard; attacking/guarding closes movement | Up to one move and one attack |

Movement and combat use four directions. Walls and living units block paths. The player acts first, enemies act in spawn order, and the player explicitly ends each turn. Matches can be restarted after either result.

## What this project demonstrates

| Area | Implementation | Code or evidence |
|---|---|---|
| C++ gameplay rules | Action validation, damage, Guard expiry, and immediate win/loss transitions | [Game model](src/game.cpp) |
| Pathfinding | BFS distances and route reconstruction on a uniformly weighted grid | [Technical note](docs/technical-note.md) |
| Enemy AI | Direct pursuit and a deterministic flank preference with a bounded detour | [AI diagram](docs/images/06-ai-musuh.png) |
| Rules and presentation | Gameplay code independent of raylib; sprite effects observe model changes | [Model interface](src/game.h), [character presentation](src/characters.cpp) |
| Verification | Always-active Release checks, scripted rendering, memory sampling, and package checks | [Gameplay tests](tests/game_tests.cpp), [verification report](docs/preview-verification.md) |
| Delivery | CMake build, pinned dependency archives, offline Windows packaging | [Build script](scripts/build.ps1) |

## Play

Extract the complete Windows release package, then open `turnforge.exe`. Keep the bundled `assets` folder beside the executable. No compiler, account, or network connection is required to play.

Download the ready-to-play [Windows ZIP](https://github.com/a1fariz/turnforge/releases/download/v0.6.0/Turnforge-Windows.zip), or build from source below. Release binaries are hosted as GitHub release assets and kept outside the source history.

| Input | Action |
|---|---|
| 1 / 2 or Arena buttons (Title) | Switch between Arena 01 (Latihan Taktik) and Arena 02 (Jembatan Sempit) |
| Enter / Start | Start a new match |
| Left click or WASD / Arrows + Enter on a reachable tile | Move up to three orthogonal steps, once per turn (hover or cursor previews enemy reactions) |
| Z / Undo Move | Revert the current turn's move before attacking or guarding |
| Left click or WASD / Arrows + Enter on an adjacent enemy | Attack once; attacking also consumes the remaining move |
| G / Guard | Spend the attack and remaining move to reduce every enemy hit from 2 to 1 until the next player turn |
| Space / End Turn | End the player turn, including when skipping all actions |
| R / Play Again on the result screen | Restart |
| Escape | Return to title; the next Start creates a new match |
| Window close button | Exit |

Movement dots show reachable tiles. The teal-cloaked knight is the player; E1 is the goblin and E2 the hooded bandit. Rings show the active unit or an attackable target, while bars/numbers show HP. Invalid actions explain why they were rejected and do not consume gameplay actions. Movement follows the grid path; attacks show a short lunge, slash, hit flash, and floating damage. Input waits briefly for an action's presentation to finish; Escape remains available.

## Enemy preview — v0.5

During an idle player turn, arrows labeled E1/E2 show the next enemy movement, outlined destinations show where they will stop, and an orange border on the player tile marks an incoming attack. Hovering a reachable tile while movement is available previews enemy reactions from that destination (`JIKA KE ...`) before you commit the move. The HUD lists each enemy action and the HP you would lose **if you end the turn now** (or from the hovered tile), with a warning for a lethal result.

The forecast uses a copy of the current match and the same enemy-turn code as live play, cached until state or hover changes. It updates on hover and after moving, undoing a move, killing an enemy, or guarding; it accounts for spawn order, changed occupancy, blocked enemies, solo pursuit, Guard, and cancellation after a lethal hit. HP loss is capped at remaining HP. It does not alter the match or commit an enemy action. The overlay hides during blocking action animations, enemy turns, title, and results. No extra key is needed.

![Enemy preview before ending the turn](docs/screenshots/v0.5/11-enemy-preview.png)

In the captured example, ending the turn costs 4 HP; activating Guard changes the forecast to 2 HP. Changing your actions can change the forecast.

## Guard — v0.4

You may move before guarding, or guard without moving. You cannot guard after attacking, attack after guarding, or move again after guarding. Press Space to end the turn explicitly. A blue shield and the HUD indicate active protection; it reduces every hit during the following enemy phase and expires when your next turn starts, even if nobody attacks. Guard does not heal, stack, or prevent lethal damage.

![Guard active](docs/screenshots/v0.5/09-guard.png)

## Enemy tactics — v0.3

| Enemy | Behavior |
|---|---|
| Goblin (E1) | Takes the shortest reachable path to an attack tile |
| Bandit (E2) | Prefers an attack tile farther from the living goblin, taking at most two extra planned path steps compared with the shortest route |

Both still move at most two tiles per turn, deal 2 damage before Guard reduction, and attack immediately when already adjacent. If the goblin is defeated, the bandit pursues directly. Blocked goals are ignored; an enemy with no route waits. Decisions are deterministic and recomputed using the latest positions. The HUD shows each role and the journal reports the bandit's attempt to find another side.

Tip: finish an injured enemy when possible instead of splitting attacks between both opponents.

## Build on Windows

From a source checkout, requirements are a C++17 compiler on PATH (the provided script uses MinGW-w64 `g++` and `gcc`), PowerShell, and an OpenGL 3.3-capable graphics driver. The script uses CMake on PATH or a project-local portable copy. The first dependency download requires internet; versions and archive hashes are pinned.

Clone the public repository first.

```powershell
git clone https://github.com/a1fariz/turnforge.git
cd turnforge
```

```powershell
powershell -ExecutionPolicy Bypass -File scripts/build.ps1 -Package
```

The game is built to `build/Release/turnforge.exe`. The tested package is installed to `dist/Turnforge/`; the ZIP is `dist/Turnforge-Windows.zip`.

For a normal CMake installation (including other supported compilers/platforms), use:

```sh
cmake -S . -B build/manual -DCMAKE_BUILD_TYPE=Release
cmake --build build/manual --config Release --parallel 2
ctest --test-dir build/manual -C Release --output-on-failure
```

Only Windows is a verified release target. CMake can build the core tests without downloading raylib or opening a window:

```sh
cmake -S . -B build/core -DTURNFORGE_BUILD_GAME=OFF
cmake --build build/core --config Release --parallel 2
ctest --test-dir build/core -C Release --output-on-failure
```

## Design

![Gameplay architecture](docs/images/04-arsitektur.png)

- `src/game.h` / `src/game.cpp`: grid, BFS, occupancy, action validation, damage, turns, deterministic AI, and terminal states. No dependency on raylib.
- `src/main.cpp`: input mapping, rendering, enemy presentation timer, and optional automated render verification.
- `src/characters.h` / `src/characters.cpp`: sprite loading, alpha bounds, facing, idle/movement/attack/hit/death presentation, and animation self-checks.
- `tests/game_tests.cpp`: always-active checks for invalid moves/targets, shortest paths, blocked AI, turn order, death, complete matches, and ten restarts. Checks remain active in Release builds.
- [Stress tests](tests/qa_stress.cpp): seeded sessions, an independent path-distance oracle, state invariants, and deterministic replay.
- [PRD](PRD.md): Indonesian product requirements, scope, rules, and acceptance criteria.
- [Technical note](docs/technical-note.md): pathfinding and turn-management decisions.
- [v0.6 verification](docs/v0.6-verification.md): Undo Move, hover preview, keyboard cursor, Arena 02, and 180s benchmark.
- [v0.5 verification](docs/preview-verification.md): baseline preview correctness and earlier checks.
- [Previous full QA](docs/qa-report.md): the v0.4.1 baseline and fixed benchmark defects.

The core suite contains 26 gameplay scenarios / 389 checks, including distinct roles, opposite-side positioning, detour limits, solo/blocked/adjacent/corner fallbacks, a complete focus-fire victory, Guard action costs/expiry/damage/reset/lethal-hit behavior, Undo Move rules, hover `previewAt()` consistency, and Arena 02 preset validation. Preview cases compare actual AI turns with forecasts, check read-only state, and cover movement/kill/Guard updates, lethal cancellation, blocked/corner cases, and phase restrictions. The render verifier also checks the character atlas, animation behavior, reduced-damage presentation, hover preview, undo move, keyboard cursor, and Arena 02. Current measurements and limits are recorded in [v0.6 verification](docs/v0.6-verification.md).

CTest also runs a separate deterministic stress suite: 500 seeded sessions, 60,122 actions, and 1,127,143 checks across Arena 01, Arena 02, and randomized wall layouts. It compares paths with an independent distance oracle and checks occupancy, HP, rejected actions, and identical-state replay. This is correctness coverage, not a player win-rate or balance study.

The arena presets and starting stats are constants. A single stack-allocated BFS explores at most 64 tiles; movement costs are uniform, so A* and a separate engine framework are unnecessary. Occupancy is derived from living units rather than a duplicate mutable grid. Enemies act in stable spawn order and re-evaluate occupancy before each move.

## Measured results

The v0.6.0 Release build was checked on Windows with an Intel Core i5-10310U and Intel UHD Graphics at 1280x720. These are local observations from 30 November 2026.

| Check | Recorded result |
|---|---|
| Core rules & Arena 02 | 26/26 scenarios; 389 checks passed |
| Deterministic stress suite | 500 sessions; 60,122 actions; 1,127,143 checks passed |
| Sustained hidden-window run | 180.009 seconds / 10,692 frames without a crash |
| Mean frame time | 16.688 ms (~59.9 FPS cap pacing) |
| p95 frame time | 16.672 ms |
| Maximum timed enemy decision | 0.0480 ms |
| Peak process working set | 140.87 MB |
| Render smoke check | 14 screenshots, keyboard cursor, hover preview, undo, Arena 02, Guard, victory/defeat, and 10 restarts passed |
| CLI & asset QA | 20/20 checks passed |
| Windows package | Passed (`dist/Turnforge/turnforge.exe`) |

Stack-allocated BFS and `DrawCache` brought mean frame time from `17.120 ms` (v0.5.0) to `16.688 ms` (`p95 16.672 ms`). Hidden-window results do not guarantee visible-window performance; physical mouse/keyboard playtesting and broader balance testing remain manual checks. See [v0.6 verification](docs/v0.6-verification.md) for raw reports and limits.

## Automated rendering checks

```powershell
build/Release/turnforge.exe --smoke-test --capture-dir build/smoke
build/Release/turnforge.exe --benchmark-seconds 180 --capture-dir build/benchmark
```

These modes use a hidden game window, exercise title/gameplay/enemy/victory/defeat/restart plus movement/attack/Guard/preview views, and save eleven screenshots plus timing results. The character self-check covers a route around a wall, completed movement, attack/hit timers, actual damage amounts, death fade, restart, and returning to title during movement. Benchmark mode runs at the same 1280x720 resolution and 60 FPS cap as the game, choosing Guard every fourth automated player action. Hidden-window measurements do not replace interactive testing on the target laptop.

Automated runs also replay raylib keyboard/mouse events through the actual input controller: Enter/Start, valid and invalid clicks, G/Guard, Space/End Turn, R/Restart, Escape, phase restrictions, and animation locks. A window-close event checks the application's close state. These events do not operate the physical desktop. A short positive benchmark duration still completes the required 360-frame smoke sequence before finishing; malformed numeric durations are rejected before the renderer opens.

For process memory sampling, screenshot-dimension checks, and exit-code verification:

```powershell
powershell -ExecutionPolicy Bypass -File scripts/verify.ps1 -BenchmarkSeconds 180
```

To check command-line validation, missing/corrupt/incomplete assets, a spaced output path, and a short benchmark:

```powershell
powershell -ExecutionPolicy Bypass -File scripts/test-cli.ps1
```

The [v0.5 report](docs/preview-verification.md) records current checks and remaining manual work. The [v0.4.1 QA report](docs/qa-report.md) is retained as historical evidence.

## Scope and attribution

Two selectable 8×8 presets (`Arena 01` and `Arena 02`), one player, two melee enemies, no saving or networking. There is no audio. Character artwork is a generated 2D atlas with lightweight code-driven animation, not a frame-by-frame animation set; [asset provenance and generation prompt](docs/art-assets.md) are included. Core code, UI, and artwork were created with AI assistance; the repository owner should study the implementation and describe their own contribution accurately when using it as a portfolio project. Third-party source and licensing are documented in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
