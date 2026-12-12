# C++ metrics

Source scope: `src/` (generated build output and dependencies excluded).

## Lines of code

| File type | Files | Code |
|---|---:|---:|
| `.cpp` | 36 | 1416 |
| `.h` | 49 | 733 |
| **Total** | **85** | **2149** |

## Class declarations

| Classes | Structs | Total class-like declarations |
|---:|---:|---:|
| 52 | 13 | 65 |

Universal Ctags counts tagged `class` and `struct` declarations in the source tree.

## Cyclomatic complexity (Lizard)

| Functions | Total CCN | Mean CCN | Maximum CCN |
|---:|---:|---:|---:|
| 155 | 267 | 1.72 | 19 |

Highest-complexity functions:

| Function | File | CCN |
|---|---|---:|
| `App::handleExplorationTurn` | `src/App.cpp` | 19 |
| `ConsoleCombatObserver::onCombatEvent` | `src/ui/ConsoleCombatObserver.cpp` | 13 |
| `App::advanceRoom` | `src/App.cpp` | 12 |
| `App::handleClassSelection` | `src/App.cpp` | 8 |
| `App::stateAfterCombatAction` | `src/App.cpp` | 8 |

## Legend

- **LOC:** Lines of Code. Files and code lines are grouped by `.cpp` and `.h`;
  `Total` comes from cloc's aggregate and counts each file once.
- **CCN:** Cyclomatic Complexity Number, an estimate of the number of
  independent logical paths through a function.
- **Total CCN:** The sum of the CCN values of all analyzed functions.
- **Mean CCN:** The average CCN per analyzed function.
- **Maximum CCN:** The highest CCN of any single analyzed function.
- **Total class-like declarations:** The sum of `Classes` and `Structs`.

## Code duplication (jscpd)

| Clones | Duplicated lines | Duplicated percentage |
|---:|---:|---:|
| 2 | 17 | 1.13% |

Minimum clone size: 5 lines and 50 tokens.

## Static analysis (cppcheck)

| Severity | Findings |
|---|---:|
| style | 1 |

## Language analysis (clangd)

Files checked: 85

| Severity | Diagnostics |
|---|---:|
| No diagnostics | 0 |

## Cyclomatic complexity (pmccabe)

| Functions | Total modified | Total traditional | Maximum modified | Maximum traditional |
|---:|---:|---:|---:|---:|
| 150 | 247 | 256 | 19 | 19 |

`modified` is pmccabe's switch-aware complexity; `traditional` is its
traditional McCabe complexity.

## Raw reports

- `raw/cloc.json`
- `raw/ctags.jsonl`
- `raw/lizard.csv`
- `raw/jscpd/` (jscpd report)
- `raw/cppcheck.xml`
- `raw/clangd.log`
- `raw/pmccabe.txt`
- `raw/tool-versions.json`

Compilation database: `build-metrics/compile_commands.json`
