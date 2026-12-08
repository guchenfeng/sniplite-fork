"""rebrand.py - rewrite the program's name inside texts that macros cannot reach.

After editing APP_* in src/appinfo.h, run:

    python extra_tools/rebrand.py NewName

It replaces the name in the user-visible strings of src/lang_text.h and the
READMEs (case variants: sniplite / Sniplite / SNIPLITE). locales/*.h are NOT
touched: they are generated - run extra_tools/split_langs.py afterwards to rebuild
them from lang_text.h.

Review the diff afterwards: inside sentences a capitalized form may read
off (e.g. "Sniplite" mid-sentence), fix those by hand if needed.

The C identifiers and file names are already handled by src/appinfo.h;
this script only touches prose.
"""
import io, os, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
OLD = "sniplite"
TARGETS = [
    os.path.join(ROOT, "src", "lang_text.h"),
    os.path.join(ROOT, "README.md"),
    os.path.join(ROOT, "docs", "README.zh-CN.md"),
]

def main():
    if len(sys.argv) != 2:
        sys.exit("usage: python extra_tools/rebrand.py <new-name>")
    new = sys.argv[1]
    for path in TARGETS:
        if not os.path.exists(path):
            continue
        s = io.open(path, encoding="utf-8").read()
        n = (s.count(OLD) + s.count("Sniplite") + s.count("SNIPLITE"))
        s = s.replace("SNIPLITE", new.upper()).replace("Sniplite", new.capitalize()).replace(OLD, new)
        io.open(path, "w", encoding="utf-8", newline="").write(s)
        print("%-40s %d occurrence(s)" % (os.path.relpath(path, ROOT), n))

if __name__ == "__main__":
    main()
