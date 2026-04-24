# F1 Race Strategy Simulator

A terminal-based Formula 1 race strategy game written in C++17. Race 20 cars across 23 real circuits, managing tyre compounds, pit windows, fuel loads, and mechanical damage — all from the command line.

![Language](https://img.shields.io/badge/language-C%2B%2B17-blue)
![License](https://img.shields.io/badge/license-MIT-green)

---

<p align="center">
  <img src="https://github.com/user-attachments/assets/f5a08c2d-5e33-468e-9e35-c596bf5d817c" width="85%">
</p>

## Gameplay

Each lap you decide: **stay out** or **pit**. If you pit, you choose a tyre compound. Meanwhile 19 AI drivers race their own strategies — some aggressive, some conservative — and safety cars can redraw the whole picture.

What affects your lap time:
- Tyre compound (+1.2s hard → -1.2s soft) and how worn they are
- Fuel load (starts at 110 L, gets lighter as you consume 1.8 L/lap)
- Engine temperature and battery boost mode
- Aero, brake, suspension, and gearbox damage from on-track incidents
- Track surface temperature (cold or extreme heat both cost time)

---

## Build & Run

**Requirements:** `g++` with C++17, no external libraries.

```bash
make                  # build
./race_strategy_game  # run
make clean            # remove compiled files
```

---

## Controls

The game is fully text-driven. At each lap prompt:

| Input | Action |
|---|---|
| `1` | Continue (no stop) |
| `2` | Pit stop — you'll be asked to pick a tyre |

Track selection accepts any capitalisation (`monaco`, `Monaco`, `MONACO` all work).

---

## Circuits

23 circuits from the current F1 calendar, each with different lap counts, abrasiveness, and ambient temperature. Type the key shown in the list at startup.

---

## Project layout

```
main.cpp            — game loop and player input
race_manager.cpp/h  — race orchestration, safety car, standings
race_car.cpp/h      — per-car lap simulation and pit logic
tyre_model.cpp/h    — tyre temperature and wear
power_unit.cpp/h    — engine heat, battery, boost
damage_model.hpp    — damage state (aero, brakes, suspension, gearbox)
driver.hpp          — driver struct and AI roster
track.cpp/h         — circuit data
ui.cpp/h            — terminal rendering (ANSI colours)
```

---

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for how to get started and a list of open ideas.

## License

MIT — see [LICENSE](LICENSE).
