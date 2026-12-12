# C++ metrics

Source scope: `src/` (generated build output and dependencies excluded).

## Lines of code

| File type | Files | Code |
|---|---:|---:|
| `.cpp` | 3 | 774 |
| `.h` | 2 | 136 |
| **Total** | **5** | **910** |

## Class declarations

| Classes | Structs | Total class-like declarations |
|---:|---:|---:|
| 2 | 0 | 2 |

Universal Ctags counts tagged `class` and `struct` declarations in the source tree.

## Cyclomatic complexity (Lizard)

| Functions | Total CCN | Mean CCN | Maximum CCN |
|---:|---:|---:|---:|
| 64 | 158 | 2.47 | 15 |

Highest-complexity functions:

| Function | File | CCN |
|---|---|---:|
| `App::runExploration` | `src/App.cpp` | 15 |
| `App::advanceRoom` | `src/App.cpp` | 12 |
| `App::chooseClass` | `src/App.cpp` | 9 |
| `App::run` | `src/App.cpp` | 8 |
| `App::useSkill` | `src/App.cpp` | 8 |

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
| 1 | 11 | 1.26% |

Minimum clone size: 5 lines and 50 tokens.

## Static analysis (cppcheck)

| Severity | Findings |
|---|---:|
| No findings | 0 |

## Language analysis (clangd)

Files checked: 5

| Severity | Diagnostics |
|---|---:|
| No diagnostics | 0 |

## Cyclomatic complexity (pmccabe)

| Functions | Total modified | Total traditional | Maximum modified | Maximum traditional |
|---:|---:|---:|---:|---:|
| 64 | 132 | 158 | 8 | 15 |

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
