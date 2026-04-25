# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build & Run

```bash
make                  # compile → produces ./race_strategy_game
make clean            # remove all .o files and binary
./race_strategy_game  # run
```

Compiler: `g++ -std=c++17 -Wall -Wextra -O2`. Zero warnings are enforced — `make clean && make` must produce no warnings. No external dependencies; standard library only.

There is no automated test suite. Testing is manual: play at least one full race on two different circuits after any change.

## Layout

```
include/   ← all headers (.hpp)
src/       ← all implementation files (.cpp)
```

## Architecture

The codebase is a terminal F1 race simulator: 1 player vs. 19 AI cars across 23 circuits.

```
src/main.cpp
  └── RaceManager          ← orchestrates 20 cars, owns the Track, manages safety car
        └── RaceCar (×20)  ← simulates one lap at a time; owns its sub-components
              ├── TyreModel
              ├── PowerUnit
              ├── DamageState  (include/damage_model.hpp — header-only struct)
              └── Driver       (include/driver.hpp — struct + 19 AI drivers hardcoded)
```

**src/main.cpp** — Game loop: track selection → driver creation → lap-by-lap strategy prompts (`1` stay out / `2` pit). Calls `RaceManager::runLap()` each iteration.

**src/race_manager.cpp** — Runs all 20 cars per lap, resolves standings, fires safety car events (6% deploy chance/lap, lasts 3–5 laps). Holds the 23-circuit race calendar as a static map.

**src/race_car.cpp** — Core physics in `simulateLap()`: lap time built up from skill bonus, tyre compound/wear, fuel weight, boost, damage penalties, and ±0.5 s random variance. `aiShouldPit()` / `aiChooseTyre()` implement AI strategy. `doPitStop()` costs 22 s.

**src/tyre_model.cpp** — 5 compounds (1 Hard → 5 Soft). Wear accelerates above 105 °C and is multiplied by brake damage. Health reaching 0 triggers retirement.

**src/power_unit.cpp** — Engine temp rises with mode; auto-boost activates when battery ≥ 100%, costs 25% battery/lap, saves 0.5 s/lap. Degradation rate triples above 105 °C. Health reaching 0 triggers retirement.

**include/damage_model.hpp** — Four damage channels: `aero` (+0.018 s/1%), `brakes` (multiplies tyre wear), `suspension` (raises tyre temp target), `gearbox` (>60% risks retirement each lap). Incidents apply randomly based on driver aggression.

**src/ui.cpp** — ANSI colour terminal rendering: standings table, health bars, event messages.

## Key Physics Constants

These are hand-tuned across all 23 circuits. Change them only with a clear reason documented in the PR:

| Constant | Value | Effect |
|---|---|---|
| Fuel load | 110 L, 1.8 L/lap | Fuel weight = `fuel * 0.014` s penalty |
| Pit stop cost | 22 s | Added to car's race time |
| Skill bonus | `(skill - 80) * 0.05` s | Subtracted from lap time |
| Tyre wear penalty | `wear * 0.045` s | Added to lap time |
| Aero damage penalty | `damage * 0.018` s | Added per 1% damage |
| Safety car lap time | `baseLapTime + 40` s | Resets gaps during SC |

## Open Contribution Areas

Weather, qualifying, championship mode, smarter AI undercut/overcut logic, save/resume, and a config file for physics constants are all unimplemented and explicitly welcomed.
