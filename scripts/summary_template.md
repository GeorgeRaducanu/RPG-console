# C++ metrics

Source scope: `src/` (generated build output and dependencies excluded).

## Lines of code

| File type | Files | Code |
|---|---:|---:|
| `.cpp` | {cpp_files} | {cpp_code} |
| `.h` | {header_files} | {header_code} |
| **Total** | **{loc_files}** | **{loc_code}** |

## Class declarations

| Classes | Structs | Total class-like declarations |
|---:|---:|---:|
| {class_declarations} | {struct_declarations} | {class_like_declarations} |

Universal Ctags counts tagged `class` and `struct` declarations in the source tree.

## Cyclomatic complexity (Lizard)

| Functions | Total CCN | Mean CCN | Maximum CCN |
|---:|---:|---:|---:|
| {function_count} | {complexity_total} | {complexity_mean} | {complexity_maximum} |

Highest-complexity functions:

| Function | File | CCN |
|---|---|---:|
{top_functions}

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
| {clones} | {duplicated_lines} | {duplication_percentage:.2f}% |

Minimum clone size: 5 lines and 50 tokens.

## Static analysis (cppcheck)

| Severity | Findings |
|---|---:|
{cppcheck_rows}

## Language analysis (clangd)

Files checked: {clangd_files}

| Severity | Diagnostics |
|---|---:|
{clangd_rows}

## Cyclomatic complexity (pmccabe)

| Functions | Total modified | Total traditional | Maximum modified | Maximum traditional |
|---:|---:|---:|---:|---:|
| {pmccabe_functions} | {pmccabe_total_modified} | {pmccabe_total_traditional} | {pmccabe_maximum_modified} | {pmccabe_maximum_traditional} |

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

Compilation database: `{compile_database}`
