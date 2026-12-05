"""Check that the generic comparison rejects small edits to a passing source.

usage: python scripts/mutate_differential.py <source> "old=>new" ["old=>new" ...]

Each edit is applied alone to a copy with the same file name. The script fails
when an edit that changes the source still passes, since that would mean the
comparison cannot see that part of the function.
"""

import ast
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent


def main():
    source = Path(sys.argv[1])
    text = source.read_text()
    # Mutants are tested at the strength the original passed at, never weaker.
    original = subprocess.run(
        [sys.executable, str(HERE / "try_differential.py"), str(source), "--cases", "60"],
        capture_output=True,
        text=True,
    )
    if original.returncode != 0:
        raise SystemExit("the original source does not pass:\n" + original.stdout)
    result = ast.literal_eval(original.stdout.strip().splitlines()[0])
    level = f"{result['fill']},{result['snapshot']}"
    print("original passes at level", level)
    missed = []
    for edit in sys.argv[2:]:
        old, new = edit.split("=>", 1)
        if old not in text:
            raise SystemExit(f"edit not found: {old!r}")
        with tempfile.TemporaryDirectory() as folder:
            copy = Path(folder) / source.name
            copy.write_text(text.replace(old, new, 1))
            result = subprocess.run(
                [sys.executable, str(HERE / "try_differential.py"), str(copy), "--cases", "60", "--level", level],
                capture_output=True,
                text=True,
            )
        caught = result.returncode != 0
        print("caught" if caught else "MISSED", repr(old), "->", repr(new))
        if not caught:
            missed.append(edit)
    if missed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
