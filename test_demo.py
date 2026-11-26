"""Check the CLI outputs of an already compiled demo."""
from pathlib import Path
import subprocess
import sys


def main():
    executable = Path(sys.argv[1] if len(sys.argv) > 1 else "./knight_demo").resolve()
    expected = {
        "normal": (100, 100, 0, "target"),
        "failure": (300, 0, 1, "demo-cap"),
        "safe": (0, 0, 1, "version-check"),
        "guard": (100, 0, 1, "output-limit"),
        "flag-off": (100, 100, 1, "target"),
        "rollback": (300, 0, 8, "demo-cap"),
    }
    for mode, (actual, tracked, stale, stop) in expected.items():
        result = subprocess.run([str(executable), mode], capture_output=True, text=True, check=True)
        summary = f"summary actual={actual} tracked={tracked} stale={stale} stop={stop}"
        if result.stdout.splitlines()[-1] != summary:
            raise SystemExit(f"{mode}: expected {summary!r}\n{result.stdout}")
        print(f"PASS {mode}: {summary}")

    invalid = subprocess.run([str(executable), "invalid"], capture_output=True, text=True)
    if invalid.returncode != 2 or "Unknown mode" not in invalid.stderr:
        raise SystemExit("Invalid mode should be rejected with exit status 2.")
    print("PASS invalid mode (7/7)")


if __name__ == "__main__":
    main()
