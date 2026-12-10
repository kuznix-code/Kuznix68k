#!/usr/bin/env python3
"""Build a read-only KXFS image. Usage: mkkxfs.py -o out.img [name=]path ..."""
import argparse, os, struct, sys

NAME_MAX, MAX_FILES = 24, 64

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("-o", "--output", required=True)
    ap.add_argument("files", nargs="+")
    a = ap.parse_args()
    items = []
    for spec in a.files:
        name, _, path = spec.partition("=")
        if not path:
            name, path = os.path.basename(spec), spec
        raw = name.encode()
        if not raw or len(raw) > NAME_MAX:
            sys.exit(f"bad name (1..{NAME_MAX} bytes): {name}")
        items.append((raw, open(path, "rb").read()))
    if len(items) > MAX_FILES:
        sys.exit(f"too many files (max {MAX_FILES})")
    off = 16 + 32 * len(items)
    table, data = b"", b""
    for raw, content in items:
        table += raw.ljust(NAME_MAX, b"\0") + struct.pack(">II", off + len(data), len(content))
        data += content
    total = off + len(data)
    img = b"KXFS" + struct.pack(">HHII", 1, len(items), 0, total) + table + data
    open(a.output, "wb").write(img)

main()
