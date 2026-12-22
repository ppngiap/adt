#!/usr/bin/env python3
"""Run the tests of the Python ADTs.

    python run_tests.py                 every ADT
    python run_tests.py stack bst       just these
    python run_tests.py stack -v        name every test as it runs
    python run_tests.py stack -k copy   just the tests with "copy" in the name

Each ADT runs in a process of its own that can import only its own source,
so an ADT that crashes or loops forever does not stop the others, and none
can come to depend on another by accident. The exit status is 0 if every
test passed.
"""

import argparse
import faulthandler
import subprocess
import sys
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
NEEDS = (3, 12)


def find_adts():
    return sorted(path.parent.name for path in HERE.glob("*/tests"))


def run_here(adt, options):
    """Run one ADT's tests in this process; return True if they passed."""
    # Prints where the program is stuck, and exits, when the time is up.
    faulthandler.dump_traceback_later(options.timeout, exit=True)
    sys.path[:0] = [str(HERE / adt / "src"), str(HERE / "common")]
    loader = unittest.TestLoader()
    if options.k:
        loader.testNamePatterns = ["*" + options.k + "*"]
    suite = loader.discover(str(HERE / adt / "tests"))
    runner = unittest.TextTestRunner(verbosity=2 if options.verbose else 1)
    result = runner.run(suite)
    faulthandler.cancel_dump_traceback_later()
    if result.testsRun == 0 and not options.k:
        return False  # finding no tests is not a pass
    return result.wasSuccessful()


def run_in_child(adt, options):
    """Run one ADT's tests in a new process; return True if they passed."""
    # -B: write no __pycache__ directories.
    command = [sys.executable, "-B", __file__, "--here", adt]
    command += ["--timeout", str(options.timeout)]
    if options.verbose:
        command.append("-v")
    if options.k:
        command += ["-k", options.k]
    print("==", adt, flush=True)
    return subprocess.run(command).returncode == 0


def main():
    if sys.version_info < NEEDS:
        sys.exit("The ADTs need Python %d.%d or later; this is %s (%s)."
                 % (*NEEDS, sys.version.split()[0], sys.executable))
    adts = find_adts()
    parser = argparse.ArgumentParser(description="Run the tests of the Python ADTs.")
    parser.add_argument("adt", nargs="*", help="which ones (default: all): " + ", ".join(adts))
    parser.add_argument("-v", "--verbose", action="store_true", help="name every test as it runs")
    parser.add_argument("-k", metavar="TEXT", help="run only the tests with TEXT in their name")
    parser.add_argument("--timeout", type=float, default=60, metavar="SECONDS",
                        help="give up on an ADT after this long (default: %(default)s)")
    parser.add_argument("--here", action="store_true", help=argparse.SUPPRESS)
    options = parser.parse_args()
    for adt in options.adt:
        if adt not in adts:
            parser.error("no ADT named %r; there are: %s" % (adt, ", ".join(adts)))

    if options.here:
        sys.exit(0 if run_here(options.adt[0], options) else 1)
    failed = [adt for adt in options.adt or adts if not run_in_child(adt, options)]
    if failed:
        sys.exit("FAILED: " + ", ".join(failed))
    print("All passed.")


if __name__ == "__main__":
    main()
