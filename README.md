# RPG-console

## Authors:

* Răducanu George-Cristian
* Murică Andrei-Cristian

## Short description

A mini-RPG fun game written in C++.

It has 2 branches that are of interest:
* `main` for a rough, direct development
* `main_dp` for an ordered development with design patterns

Differences in performance, modularity and ease of development will be documented and analyzed.

For a short description of the game rules, see
[docs/GAME_OVERVIEW.md](docs/GAME_OVERVIEW.md).

## Code metrics

The metrics workflow runs in Docker and analyzes the repository mounted beside
`docker-compose.yml`. It does not depend on the worktree's absolute path, so the
Docker files and `scripts/` directory can be copied to another worktree and run
there in the same way.

From the repository root, run:

```sh
docker compose run --build --rm metrics
```

The container configures the CMake project with Ninja and writes the compilation
database to `build-metrics/compile_commands.json`. The generated directory is
ignored by Git. Reports are written to `metrics-output/` on the host; the
container does not modify the game source.

The readable report is `metrics-output/summary.md`; `summary.json` contains the
same aggregate metrics in machine-readable form, and `metrics-output/raw/`
contains the tool outputs:

- **LOC:** cloc reports files and code lines separately for `.cpp` and `.h`,
  plus its combined total; the complete raw result remains in `raw/cloc.json`.
- **Classes:** Universal Ctags counts tagged `class` and `struct` declarations
  under `src/`; the report shows the two kinds and their combined count.
- **Cyclomatic complexity:** Lizard reports per-function CCN, total, mean, and
  maximum. The summary legend defines these terms, and the five
  highest-complexity functions are listed.
- **Duplication:** jscpd scans C++ files under `src/`, with a minimum clone size
  of 5 lines and 50 tokens. The threshold is set to 100% so findings are
  reported without treating them as a failed run.
- **Static analysis:** cppcheck uses `build-metrics/compile_commands.json` and
  records warning, style, performance, and portability findings in XML.
- **Language analysis:** clangd checks each `.cpp` and `.h` file using the same
  `build-metrics/compile_commands.json` and records diagnostics in
  `raw/clangd.log`.
- **Cyclomatic complexity:** pmccabe reports modified and traditional McCabe
  complexity per function; the aggregate is included in the summary and the
  raw output is `raw/pmccabe.txt`.

All source metrics are scoped to `src/`, so generated build files and external
dependencies are excluded.

## Parity tests

The comparison only makes sense if both branches implement the same game.
`scripts/parity_test.sh` builds `origin/main` and `origin/main_dp` (or any two
git refs passed as arguments) into a temporary directory, runs every scenario
from `tests/parity/` on both, and reports `IDENTIC` or `DIFERIT` per scenario.
It exits with 1 if any output differs or either game crashes.

```sh
git fetch
scripts/parity_test.sh                     # origin/main vs origin/main_dp
scripts/parity_test.sh main main_dp        # local branches
```

Each scenario is a text file with one menu choice per line; lines starting
with `#` are comments. Add a scenario whenever a feature lands on both
branches.

The compiler must support C++17 `<variant>`. On Windows the MinGW GCC 6.3 in
`C:\MinGW` is too old for `main_dp`; use the one bundled with CLion:

```sh
CXX="/c/Program Files/JetBrains/CLion 2026.3.0.1/bin/mingw/bin/g++.exe" scripts/parity_test.sh
```