#!/usr/bin/env python3
import argparse
import sys
from typing import Iterable, Tuple, Optional

def parse_file(path):
    """
    Yield (col1, col2, col3, col4, name) from each valid line.
    """
    with open(path, "r", encoding="utf-8") as f:
        for line in f:
            s = line.strip()
            if not s:
                continue
            parts = s.split()
            if len(parts) < 5:
                continue
            # col1, col2, col3, col4, name
            yield parts[0], parts[1], parts[2], parts[3], parts[4]

def find_first(path: str, name: str) -> Optional[Tuple[str, str]]:
    for c1, c2, nm in parse_file(path):
        if nm == name:
            return c1, c2
    return None

def find_all(path: str, name: str) -> Iterable[Tuple[str, str]]:
    for c1, c2, nm in parse_file(path):
        if nm == name:
            yield c1, c2

def main():
    ap = argparse.ArgumentParser(
        description="Find 1st and 2nd columns for rows whose 5th column matches NAME."
    )
    ap.add_argument("file", help="Path to the input file")
    ap.add_argument("name", help="Target name to match in the 5th column (exact match)")
    ap.add_argument("--all", action="store_true", help="Print all matches instead of the first")
    args = ap.parse_args()

    if args.all:
        found_any = False
        for c1, c2 in find_all(args.file, args.name):
            print(c1, c2)
            found_any = True
        if not found_any:
            print(f"No rows found with name '{args.name}'.", file=sys.stderr)
            sys.exit(1)
    else:
        res = find_first(args.file, args.name)
        if res is None:
            print(f"No rows found with name '{args.name}'.", file=sys.stderr)
            sys.exit(1)
        c1, c2 = res
        print(c1, c2)

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("usage: python PDFhelper.py <LHAPDF.info> <PDF_set>", file=sys.stderr)
        sys.exit(2)

    path, name = sys.argv[1], sys.argv[2]
    for c1, c2, c3, c4, nm in parse_file(path):
        if nm == name:
            # Print all 4 numeric cols + the name
            print(f"{c1} {c2} {c3} {c4} {nm}")
            sys.exit(0)

    print(f"error: '{name}' not found", file=sys.stderr)
    sys.exit(1)
