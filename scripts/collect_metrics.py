#!/usr/bin/env python3
"""Collect C++ code metrics and preserve each tool's raw report."""

from __future__ import annotations

import argparse
import csv
import io
import json
import re
import statistics
import subprocess
import sys
import xml.etree.ElementTree as ET
from collections import Counter
from pathlib import Path
from typing import Any


def run_tool(
    args: list[str],
    *,
    stdout_path: Path | None = None,
    stderr_path: Path | None = None,
) -> str:
    result = subprocess.run(args, text=True, capture_output=True, check=False)
    if stdout_path is not None:
        stdout_path.write_text(result.stdout, encoding="utf-8")
    if stderr_path is not None:
        stderr_path.write_text(result.stderr, encoding="utf-8")
    if result.returncode != 0:
        detail = result.stderr.strip() or result.stdout.strip()
        raise RuntimeError(
            f"{' '.join(args)} exited with status {result.returncode}: {detail}"
        )
    return result.stdout


def first_line(command: list[str]) -> str:
    return next((line.strip() for line in run_tool(command).splitlines() if line.strip()), "")


def parse_tags(tags_path: Path) -> dict[str, int]:
    declarations: set[tuple[str, int, str, str]] = set()
    counts: Counter[str] = Counter()
    for line_number, line in enumerate(
        tags_path.read_text(encoding="utf-8").splitlines(), start=1
    ):
        try:
            tag = json.loads(line)
        except json.JSONDecodeError as error:
            raise RuntimeError(f"Invalid ctags JSON on line {line_number}: {error}") from error
        if tag.get("_type") != "tag":
            continue
        kind = str(tag.get("kind", "")).lower()
        if kind not in {"class", "struct"}:
            continue
        declarations.add(
            (
                str(tag.get("path", "")),
                int(tag.get("line", 0)),
                str(tag.get("name", "")),
                kind,
            )
        )
    for _, _, _, kind in declarations:
        counts[kind] += 1
    return {
        "class_declarations": counts["class"],
        "struct_declarations": counts["struct"],
        "class_like_declarations": sum(counts.values()),
    }


def cyclomatic_complexity(report: str, root: Path) -> dict[str, Any]:
    functions: list[dict[str, Any]] = []
    for row in csv.reader(io.StringIO(report)):
        if len(row) < 8:
            continue
        try:
            complexity = int(row[1])
        except ValueError:
            continue
        filename = Path(row[6])
        try:
            relative_filename = filename.relative_to(root).as_posix()
        except ValueError:
            relative_filename = filename.as_posix()
        functions.append(
            {
                "complexity": complexity,
                "file": relative_filename,
                "name": row[7],
            }
        )
    if report.strip() and not functions:
        raise RuntimeError("Lizard output contained no parseable function rows")
    complexities = [function["complexity"] for function in functions]
    return {
        "function_count": len(functions),
        "total": sum(complexities),
        "mean": round(statistics.mean(complexities), 2) if complexities else 0,
        "maximum": max(complexities, default=0),
        "max_complexity_functions": [
            {
                "name": function["name"],
                "file": function["file"],
                "complexity": function["complexity"],
            }
            for function in sorted(
                functions, key=lambda function: function["complexity"], reverse=True
            )[:5]
        ],
    }


def find_jscpd_report(report_dir: Path) -> tuple[dict[str, Any], Path]:
    for report_path in sorted(report_dir.rglob("*.json")):
        try:
            data = json.loads(report_path.read_text(encoding="utf-8"))
        except (OSError, json.JSONDecodeError):
            continue
        statistics_data = data.get("statistics", {}).get("total")
        if isinstance(statistics_data, dict):
            return statistics_data, report_path
    raise RuntimeError(f"jscpd did not produce a JSON statistics report in {report_dir}")


def cppcheck_summary(report_path: Path) -> dict[str, int]:
    try:
        root = ET.parse(report_path).getroot()
    except (ET.ParseError, OSError) as error:
        raise RuntimeError(f"Could not parse cppcheck XML report: {error}") from error
    return dict(
        sorted(
            Counter(
                error.get("severity", "unknown")
                for error in root.findall(".//errors/error")
            ).items()
        )
    )


def clangd_analysis(root: Path, build_dir: Path, report_path: Path) -> dict[str, Any]:
    source_files = project_source_files(root)
    if not source_files:
        raise RuntimeError("clangd found no C++ source files under src/")

    diagnostics: Counter[str] = Counter()
    failures: list[str] = []
    report_lines: list[str] = []
    for source_file in source_files:
        result = subprocess.run(
            [
                "clangd",
                f"--check={source_file}",
                f"--compile-commands-dir={build_dir}",
                "--log=error",
            ],
            text=True,
            capture_output=True,
            check=False,
        )
        output = result.stdout + result.stderr
        report_lines.append(f"===== {source_file.relative_to(root).as_posix()} =====")
        report_lines.append(output.rstrip())
        for line in output.splitlines():
            match = re.search(r"\b(error|warning|note):", line)
            if match:
                diagnostics[match.group(1)] += 1
        if result.returncode != 0 and has_real_clangd_errors(output):
            failures.append(source_file.relative_to(root).as_posix())

    report_path.write_text("\n".join(report_lines) + "\n", encoding="utf-8")
    if failures:
        raise RuntimeError(
            f"clangd failed while checking: {', '.join(failures)}"
        )
    return {
        "files_checked": len(source_files),
        "diagnostics_by_severity": dict(sorted(diagnostics.items())),
    }


# `clangd --check` also exercises refactoring tweaks at every token. In
# header-only code (inline bodies, no matching .cpp) the DefineOutline tweak
# cannot find an implementation file and clangd exits non-zero, although the
# file parses cleanly. Unresolved index URIs are likewise harmless noise.
BENIGN_CLANGD_ERRORS = (
    "tweak: DefineOutline ==> FAIL",
    "Failed to resolve URI",
)


def has_real_clangd_errors(output: str) -> bool:
    for line in output.splitlines():
        if not line.startswith("E["):
            continue
        if any(marker in line for marker in BENIGN_CLANGD_ERRORS):
            continue
        return True
    return False


def project_source_files(root: Path) -> list[Path]:
    return sorted(p for p in (root / "src").rglob("*") if p.suffix in {".cpp", ".h"})


def pmccabe_analysis(root: Path, report_path: Path) -> dict[str, Any]:
    source_files = project_source_files(root)
    output = run_tool(
        ["pmccabe", "-v", "-f", *(str(file_path) for file_path in source_files)],
        stdout_path=report_path,
    )

    functions: list[dict[str, Any]] = []
    pattern = re.compile(
        r"^\s*(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(.+)\((\d+)\):(.+)$"
    )
    for line in output.splitlines():
        match = pattern.match(line)
        if not match:
            continue
        modified, traditional, statements, first_line, lines, file_name, _, name = (
            match.groups()
        )
        functions.append(
            {
                "name": name.strip(),
                "file": Path(file_name).relative_to(root).as_posix(),
                "modified": int(modified),
                "traditional": int(traditional),
                "statements": int(statements),
                "first_line": int(first_line),
                "lines": int(lines),
            }
        )
    if not functions:
        raise RuntimeError("pmccabe produced no parseable function metrics")
    return {
        "function_count": len(functions),
        "total_modified": sum(item["modified"] for item in functions),
        "total_traditional": sum(item["traditional"] for item in functions),
        "maximum_modified": max(item["modified"] for item in functions),
        "maximum_traditional": max(item["traditional"] for item in functions),
    }


def as_number(mapping: dict[str, Any], *keys: str) -> float | int:
    for key in keys:
        if key in mapping:
            try:
                value = mapping[key]
                return float(value) if "." in str(value) else int(value)
            except (TypeError, ValueError):
                continue
    return 0


def write_json(path: Path, data: Any) -> None:
    path.write_text(json.dumps(data, indent=2, sort_keys=True) + "\n", encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", required=True, type=Path)
    parser.add_argument("--build-dir", required=True, type=Path)
    parser.add_argument("--output-dir", required=True, type=Path)
    options = parser.parse_args()

    root = options.root.resolve()
    build_dir = options.build_dir.resolve()
    output_dir = options.output_dir.resolve()
    raw_dir = output_dir / "raw"
    jscpd_dir = raw_dir / "jscpd"
    raw_dir.mkdir(parents=True, exist_ok=True)
    jscpd_dir.mkdir(parents=True, exist_ok=True)

    compile_database = build_dir / "compile_commands.json"
    if not compile_database.is_file():
        raise RuntimeError(f"CMake did not generate {compile_database}")

    cloc_report = raw_dir / "cloc.json"
    cloc = json.loads(
        run_tool(["cloc", "--json", str(root / "src")], stdout_path=cloc_report)
    )
    loc_rows = {
        "cpp": "C++",
        "headers": "C/C++ Header",
        "total": "SUM",
    }
    loc = {}
    for group, row_name in loc_rows.items():
        counts = cloc.get(row_name)
        if not isinstance(counts, dict):
            raise RuntimeError(f"cloc report is missing the {row_name} totals")
        loc[group] = {
            "nFiles": int(counts["nFiles"]),
            "code": int(counts["code"]),
        }

    tags_report = raw_dir / "ctags.jsonl"
    run_tool(
        [
            "ctags",
            "--output-format=json",
            "--fields=+{scope}",
            "--kinds-C++=c+s",
            "-R",
            "-o",
            "-",
            str(root / "src"),
        ],
        stdout_path=tags_report,
    )
    classes = parse_tags(tags_report)

    lizard_report = raw_dir / "lizard.csv"
    lizard_output = run_tool(
        ["lizard", "--csv", str(root / "src")],
        stdout_path=lizard_report,
    )
    complexity = cyclomatic_complexity(lizard_output, root)

    run_tool(
        [
            "jscpd",
            "--format",
            "cpp,cpp-header",
            "--min-lines",
            "5",
            "--min-tokens",
            "50",
            "--reporters",
            "json",
            "--output",
            str(jscpd_dir),
            "--threshold",
            "100",
            str(root / "src"),
        ],
        stdout_path=raw_dir / "jscpd.log",
        stderr_path=raw_dir / "jscpd-stderr.log",
    )
    duplication_raw, duplication_report = find_jscpd_report(jscpd_dir)
    duplication = {
        "clones": as_number(duplication_raw, "clones", "duplicates"),
        "duplicated_lines": as_number(
            duplication_raw, "duplicatedLines", "duplicated_lines"
        ),
        "percentage": as_number(duplication_raw, "percentage", "duplicatedPercentage"),
        "report": str(duplication_report.relative_to(output_dir)),
    }

    cppcheck_xml = raw_dir / "cppcheck.xml"
    run_tool(
        [
            "cppcheck",
            f"--project={compile_database}",
            "--enable=warning,style,performance,portability",
            "--suppress=missingIncludeSystem",
            "--inline-suppr",
            "--xml",
            "--xml-version=2",
        ],
        stdout_path=raw_dir / "cppcheck.log",
        stderr_path=cppcheck_xml,
    )
    cppcheck = cppcheck_summary(cppcheck_xml)

    clangd = clangd_analysis(root, build_dir, raw_dir / "clangd.log")
    pmccabe = pmccabe_analysis(root, raw_dir / "pmccabe.txt")
    versions = {
        name: first_line(command)
        for name, command in {
            "cloc": ["cloc", "--version"],
            "ctags": ["ctags", "--version"],
            "lizard": ["lizard", "--version"],
            "jscpd": ["jscpd", "--version"],
            "cppcheck": ["cppcheck", "--version"],
            "clangd": ["clangd", "--version"],
            "pmccabe": ["pmccabe", "-V"],
            "cmake": ["cmake", "--version"],
        }.items()
    }
    write_json(raw_dir / "tool-versions.json", versions)

    summary = {
        "loc": {
            "cpp": loc["cpp"],
            "headers": loc["headers"],
            "total": loc["total"],
        },
        "classes": classes,
        "cyclomatic_complexity": complexity,
        "duplication": duplication,
        "cppcheck_findings_by_severity": cppcheck,
        "clangd": clangd,
        "pmccabe": pmccabe,
        "tool_versions": versions,
        "compile_database": str(compile_database.relative_to(root)),
        "source_scope": "src/",
    }
    write_json(output_dir / "summary.json", summary)

    highest = complexity["max_complexity_functions"]
    top_functions = (
        "\n".join(
            f"| `{function['name']}` | `{function['file']}` | {function['complexity']} |"
            for function in highest
        )
        if highest
        else "| — | — | — |"
    )
    cppcheck_rows = (
        "\n".join(f"| {severity} | {count} |" for severity, count in cppcheck.items())
        if cppcheck
        else "| No findings | 0 |"
    )
    clangd_rows = (
        "\n".join(
            f"| {severity} | {count} |"
            for severity, count in clangd["diagnostics_by_severity"].items()
        )
        if clangd["diagnostics_by_severity"]
        else "| No diagnostics | 0 |"
    )
    markdown = (Path(__file__).with_name("summary_template.md").read_text(
        encoding="utf-8"
    )).format(
        cpp_files=loc["cpp"]["nFiles"],
        cpp_code=loc["cpp"]["code"],
        header_files=loc["headers"]["nFiles"],
        header_code=loc["headers"]["code"],
        loc_files=loc["total"]["nFiles"],
        loc_code=loc["total"]["code"],
        class_declarations=classes["class_declarations"],
        struct_declarations=classes["struct_declarations"],
        class_like_declarations=classes["class_like_declarations"],
        function_count=complexity["function_count"],
        complexity_total=complexity["total"],
        complexity_mean=complexity["mean"],
        complexity_maximum=complexity["maximum"],
        top_functions=top_functions,
        clones=duplication["clones"],
        duplicated_lines=duplication["duplicated_lines"],
        duplication_percentage=float(duplication["percentage"]),
        cppcheck_rows=cppcheck_rows,
        clangd_files=clangd["files_checked"],
        clangd_rows=clangd_rows,
        pmccabe_functions=pmccabe["function_count"],
        pmccabe_total_modified=pmccabe["total_modified"],
        pmccabe_total_traditional=pmccabe["total_traditional"],
        pmccabe_maximum_modified=pmccabe["maximum_modified"],
        pmccabe_maximum_traditional=pmccabe["maximum_traditional"],
        compile_database=summary["compile_database"],
    )
    (output_dir / "summary.md").write_text(markdown, encoding="utf-8")
    print(f"Metrics written to {output_dir}")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, RuntimeError, subprocess.SubprocessError) as error:
        print(f"metrics: {error}", file=sys.stderr)
        sys.exit(1)
