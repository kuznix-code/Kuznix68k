#!/usr/bin/env python3
"""Wrap a raw text+data blob in a Kuznix68k flat executable header."""
import argparse, struct, sys

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("blob", help="raw binary: text followed by data")
    ap.add_argument("-o", "--output", required=True)
    ap.add_argument("--text-len", type=int, help="default: whole blob")
    ap.add_argument("--bss", type=int, default=0)
    ap.add_argument("--stack", type=int, default=2048)
    ap.add_argument("--entry", type=int, default=0, help="offset from start of text")
    a = ap.parse_args()
    blob = open(a.blob, "rb").read()
    text = len(blob) if a.text_len is None else a.text_len
    if not 0 < text <= len(blob):
        sys.exit("bad --text-len")
    hdr = b"KX68" + struct.pack(">HHIIIII", 1, 0, a.entry, text, len(blob) - text, a.bss, a.stack)
    assert len(hdr) == 28
    open(a.output, "wb").write(hdr + blob)

main()
