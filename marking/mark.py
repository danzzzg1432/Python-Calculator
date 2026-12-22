#!/usr/bin/env python3
"""Marks student answers. FOR MARKERS ONLY: do not give this folder to students.

    ./mark.py                         mark every question that is set up
    ./mark.py Morning/q1 Morning/q2   mark some questions
    ./mark.py --root DIR              mark a submission stored in DIR
                                      (DIR/Morning/q1/q1.c and so on)
    ./mark.py -v                      also show expected and actual output

Only the student's qN.c is used. Everything else comes from original/, so
edits to the Makefile, support files or tests have no effect.

Tests are marked without sanitizers, because the exam does not penalise
memory leaks or errors. They are still reported.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
WARN = ["-Wall", "-Wvla", "-Werror", "-gdwarf-4"]
SANITIZE = ["-fsanitize=address,undefined"]
TIMEOUT = 10
MODIFIED = 3


def run(cmd, cwd, stdin=None):
    """Returns (exit code or None on timeout, stdout, stderr)."""
    env = dict(os.environ, UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1")
    try:
        with open(stdin or os.devnull, "rb") as f:
            p = subprocess.run(cmd, cwd=cwd, stdin=f, capture_output=True,
                               timeout=TIMEOUT, env=env)
    except subprocess.TimeoutExpired:
        return None, "", ""
    return (p.returncode, p.stdout.decode(errors="replace"),
            p.stderr.decode(errors="replace"))


def normalise(text):
    return "\n".join(l.rstrip() for l in text.splitlines()).rstrip()


def strip_code(src):
    """Removes comments, string/char literals and #include lines."""
    src = src.replace("\\\n", "")
    pattern = r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\''
    src = re.sub(pattern, " ", src, flags=re.S)
    return re.sub(r"^\s*#\s*include.*$", "", src, flags=re.M)


def forbidden(src, rules):
    code = strip_code(src)
    found, review = [], []
    if "loops" in rules:
        found += sorted(set(re.findall(r"\b(?:while|for|do|goto)\b", code)))
    if "arrays" in rules:
        if re.search(r"\[|<:", code):
            found.append("array")
        if re.search(r"\b(?:malloc|calloc|realloc|alloca)\b", code):
            review.append("allocates memory: check it is not used as an array")
    return found, review


def includes(src):
    return set(re.findall(r'^\s*#\s*include\s*([<"][^>"]+[>"])', src, flags=re.M))


def exam_rules(work, source):
    """Finds global/static variables and calls that start other programs."""
    run(["clang", "-c", "-O0", "-o", "symbols.o", source], work)
    _, out, _ = run(["nm", "symbols.o"], work)
    variables, programs = [], []
    for line in out.splitlines():
        kind, name = line.split()[-2:]
        name = name.removeprefix("_") if sys.platform == "darwin" else name
        compiler_made = name.startswith(("l_", "ltmp", ".L", "_func__", "__func__"))
        if kind in "bBdDsSrRC" and not compiler_made:
            variables.append(name)
        if kind == "U" and re.fullmatch(
                r"system|popen|v?fork|exec\w+|posix_spawnp?|socket", name):
            programs.append(name)
    found = []
    if variables:
        found.append(f"global/static variable ({', '.join(variables)})")
    if programs:
        found.append(f"starts or contacts other programs ({', '.join(programs)})")
    return found


def mark(question, root, verbose):
    qdir = HERE / question
    num = qdir.name[1:]
    spec = json.loads((qdir / "spec.json").read_text())
    total = spec["marks"]
    answer = root / question / f"q{num}.c"
    print(f"== {question} ==")

    if not answer.is_file():
        print(f"  No submission ({answer})\n")
        return 0, total

    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        for f in (qdir / "original").iterdir():
            if f.is_file():
                shutil.copy(f, work)
        shutil.copy(answer, work / f"q{num}.c")
        shutil.copy(qdir / "check.c", work)

        test_main = f"testQ{num}.c"
        shared = [f.name for f in work.glob("*.c")
                  if f.name not in (test_main, "check.c")]

        def build(name, main, flags):
            cmd = ["clang", *WARN, *flags, "-o", name, main, *shared]
            code, out, err = run(cmd, work)
            return None if code == 0 else (out + err or "compiler timed out")

        error = (build("test", test_main, [])
                 or build("sanitized", test_main, SANITIZE)
                 or build("fast", "check.c", ["-O1"]))
        if error:
            print("  Compilation error\n")
            print(error)
            print(f"  Suggested mark: 0/{total}\n")
            return 0, total

        cases = [("basic", f) for f in sorted((qdir / "original/tests").glob("*.in"))]
        cases += [("hidden", f) for f in sorted((qdir / "tests").glob("*.in"))]
        passed, modified, memory = 0, False, False
        for kind, case in cases:
            label = f"{kind} {case.stem}"
            code, out, err = run(["./test"], work, case)
            expected = case.with_suffix(".exp").read_text()
            if code is None:
                result = "Time limit exceeded"
            elif code != 0:
                result = "Runtime error"
            else:
                result = None
            if result is None:
                same = normalise(out) == normalise(expected)
                result = "Pass" if same else "Incorrect output"
            passed += result == "Pass"
            print(f"  {label}: {result}")
            if verbose and result != "Pass":
                print(f"--- input\n{case.read_text()}--- expected\n{expected}"
                      f"--- actual\n{out}--- stderr\n{err}---")

            code, _, _ = run(["./fast"], work, case)
            modified |= code == MODIFIED
            if result == "Pass":
                code, _, _ = run(["./sanitized"], work, case)
                memory |= code != 0

        score = total * passed / len(cases)
        print(f"  Tests passed: {passed}/{len(cases)}")

        source = answer.read_text(errors="replace")
        found, review = forbidden(source, spec.get("forbid", []))
        found += exam_rules(work, f"q{num}.c")
        template = (qdir / "original" / f"q{num}.c").read_text()
        extra = includes(source) - includes(template)
        if extra:
            review.append(f"adds #include {', '.join(sorted(extra))} (not allowed)")
        for note in review:
            print(f"  Review by hand: {note}")

        for limit in spec.get("complexity", []):
            code, out, _ = run(["./fast", limit["run"]], work)
            seconds = float(out.split()[-1]) if code == 0 else None
            if code == 0 and seconds <= limit["limit"]:
                print(f"  Large {limit['run']} input: {seconds:.3f}s, OK")
                continue
            if code is None or code == 0:
                took = f"over {TIMEOUT}s" if code is None else f"{seconds:.3f}s"
                reason = f"{took}, {limit['note']}"
            else:
                reason = "wrong result" if code == 4 else "crashed"
            if "cap" in limit:
                reason += f", capped at {limit['cap']}/{total}"
                score = min(score, limit["cap"])
            else:
                reason += " (no marks deducted, decide by hand)"
            print(f"  Large {limit['run']} input: {reason}")
        if spec.get("complexity"):
            print("  Review by hand: timing only estimates complexity")
        if spec.get("review"):
            print(f"  Review by hand: {spec['review']}")

        if modified:
            penalty = spec.get("modify_penalty", 0)
            print(f"  Input was modified: -{penalty}")
            score = max(0, score - penalty)
        if memory:
            print("  Memory leak or undefined behaviour (not penalised)")
        if found:
            print(f"  Forbidden: {', '.join(found)}. No marks")
            score = 0

    score = int(score * 2 + 0.5) / 2  # nearest half mark
    print(f"  Suggested mark: {score:g}/{total}\n")
    return score, total


def main():
    parser = argparse.ArgumentParser(description="Marks student answers.")
    parser.add_argument("questions", nargs="*", help="e.g. Morning/q1")
    parser.add_argument("--root", type=Path, default=HERE.parent)
    parser.add_argument("-v", "--verbose", action="store_true")
    args = parser.parse_args()

    available = sorted(str(p.parent.relative_to(HERE))
                       for p in HERE.glob("*/q*/spec.json"))
    available.sort(key=lambda q: q.startswith("Afternoon"))
    questions = [q.rstrip("/") for q in args.questions] or available
    for q in questions:
        if q not in available:
            sys.exit(f"{q} is not set up. Available: {', '.join(available)}")

    results = [(q, *mark(q, args.root.resolve(), args.verbose)) for q in questions]
    print("== Summary ==")
    for q, score, total in results:
        print(f"  {q}: {score:g}/{total}")
    print(f"  Total: {sum(r[1] for r in results):g}/{sum(r[2] for r in results)}")


if __name__ == "__main__":
    main()
