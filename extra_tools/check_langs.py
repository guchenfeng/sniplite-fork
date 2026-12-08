#!/usr/bin/env python3
"""Check that locales/*.h stay in sync with src/lang_text.h.

lang_text.h lists one X(name) per text, split by the #if program sections
(CONSOLE = sniplite.com, SETUP = installer, else = sniplite.exe). Each
locales/<lang>.h must have one X("text") per name, in the same order and under
the same section markers, or the language shows the wrong strings.

Run from the repository root:  python extra_tools/check_langs.py
Exit code 0 when everything matches, 1 otherwise.
"""
import io
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAMES = os.path.join(ROOT, "src", "lang_text.h")
LOCALES = os.path.join(ROOT, "locales")


def section_counts(path):
    """X(...) rows per section: {section_index: count}. Section -1 = outside any."""
    text = io.open(path, encoding="utf-8").read()
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    counts = {}
    section = -1
    for m in re.finditer(
        r"#if defined\(CONSOLE\)|#elif defined\(SETUP\)|#else\b|#endif\b|X\(", text
    ):
        tok = m.group(0)
        if tok == "#if defined(CONSOLE)":
            section = 0
        elif tok == "#elif defined(SETUP)":
            section = 1
        elif tok == "#else":
            section = 2
        elif tok == "#endif":
            section = -1
        elif tok == "X(":
            counts[section] = counts.get(section, 0) + 1
    return counts


def main():
    names = section_counts(NAMES)
    expected = {s: names.get(s, 0) for s in (0, 1, 2)}
    print(
        "lang_text.h: console=%d setup=%d exe=%d"
        % (expected[0], expected[1], expected[2])
    )

    files = sorted(f for f in os.listdir(LOCALES) if f.endswith(".h"))
    if not files:
        print("no locales/*.h found", file=sys.stderr)
        return 1
    bad = False
    for f in files:
        got = section_counts(os.path.join(LOCALES, f))
        g = {s: got.get(s, 0) for s in (0, 1, 2)}
        ok = g == expected
        print("%s: console=%d setup=%d exe=%d  %s" % (f, g[0], g[1], g[2], "OK" if ok else "MISMATCH"))
        if not ok:
            bad = True
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
