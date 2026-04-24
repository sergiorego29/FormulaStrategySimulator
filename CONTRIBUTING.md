# Contributing

Thanks for your interest. This is a personal learning project that's open to improvements — bug fixes, new features, and physics tweaks are all welcome.

## Getting started

1. Fork the repository
2. Create a branch off `main` with a short descriptive name (`weather-system`, `fix-ai-strategy`, etc.)
3. Make your changes
4. Build and verify: `make clean && make` — there should be zero warnings (`-Wall -Wextra` are enforced)
5. Test by playing at least one full race, ideally on two different circuits
6. Open a pull request with a clear description of what you changed and why

## Code style

- C++17, standard library only — no external dependencies
- Match the style of the surrounding file (indentation, brace placement, naming)
- Prefer clear variable names over inline comments. Only comment when the *why* isn't obvious from the code
- Keep functions focused — if a function is growing long, split it

## Physics values

The lap time formula, tyre wear rates, damage probabilities, and so on are hand-tuned to feel right across a range of circuits. If you adjust a constant, explain your reasoning in the PR so it can be discussed.

## Ideas for contribution

These are open areas without existing implementation:

- **Weather** — wet/dry transitions, intermediate tyre compound, grip changes per sector
- **Qualifying** — single-lap shootout before the race to set grid positions
- **Championship mode** — points system across multiple rounds, season standings
- **Smarter AI strategy** — undercut and overcut logic based on gap to rivals
- **Save / resume** — serialize race state to file so a race can be continued later
- **Config file** — expose physics constants in a text file so they can be tuned without recompiling

## Reporting bugs

Open an issue and include:
- Which circuit and lap number the problem happened on
- What you expected vs. what happened
- If it's a crash, the terminal output or any error message
