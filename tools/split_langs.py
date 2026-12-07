#!/usr/bin/env python3
"""Regenerate locales/zh-CN.h and locales/en.h from src/lang_text.h.

lang_text.h rows are X(name, zh, tw, en, ja, ko, fr, de, es) with each
language a (possibly multi-line) run of C string literals. This script keeps
the #if sections and comments, and writes one X("text") per row per language.
"""
import io, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "src", "lang_text.h")

text = io.open(SRC, encoding="utf-8").read()


def skip_string(s, i):
    # s[i] == '"'; return index just past the closing quote
    i += 1
    while i < len(s):
        c = s[i]
        if c == "\\":
            i += 2
            continue
        if c == '"':
            return i + 1
        i += 1
    return i


def split_args(body):
    """Split the inside of X(...) on top-level commas. Returns raw arg texts."""
    args, depth, start = [], 0, 0
    i = 0
    while i < len(body):
        c = body[i]
        if c == '"':
            i = skip_string(body, i)
            continue
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif c == "," and depth == 0:
            args.append(body[start:i])
            start = i + 1
        i += 1
    args.append(body[start:])
    return args


def norm(arg):
    """Collapse whitespace outside string literals to single spaces."""
    out, i, pending = [], 0, False
    while i < len(arg):
        c = arg[i]
        if c == '"':
            if pending:
                out.append(" ")
                pending = False
            j = skip_string(arg, i)
            out.append(arg[i:j])
            i = j
            continue
        if c.isspace():
            pending = True
        else:
            if pending and out:
                out.append(" ")
            pending = False
            out.append(c)
        i += 1
    return "".join(out).strip()


HEADER = """/* Texts of one language: one X("text") per row of src/lang_text.h, in the
 * same order and under the same #if program sections. Included by src/lang.c,
 * which defines X before including this file. */

"""

outs = {1: [], 3: []}  # arg index -> lines  (1 = zh-CN, 3 = en; args[0] is the name)
names = []
i, n = 0, len(text)
line_start = True
while i < n:
    # find next X( at start of a line (only whitespace before it on the line)
    m = re.compile(r"X\(").search(text, i)
    if not m:
        tail = text[i:]
        for buf in outs.values():
            buf.append(tail)
        break
    # copy everything before it verbatim
    before = text[i:m.start()]
    for buf in outs.values():
        buf.append(before)
    # ensure X( begins a logical line: check chars since last newline are ws
    ls = text.rfind("\n", 0, m.start()) + 1
    if text[ls:m.start()].strip():
        # not at line start: copy literally, continue after it
        for buf in outs.values():
            buf.append("X(")
        i = m.end()
        continue
    # balance parens respecting strings/comments
    j, depth = m.end() - 1, 0
    while j < n:
        c = text[j]
        if c == '"':
            j = skip_string(text, j)
            continue
        if text.startswith("/*", j):
            e = text.find("*/", j + 2)
            j = n if e < 0 else e + 2
            continue
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                break
        j += 1
    entry = text[m.start():j + 1]
    body = entry[entry.index("(") + 1:-1]
    args = split_args(body)
    if len(args) != 9:
        sys.exit("bad arg count %d in: %.80s" % (len(args), entry))
    name = norm(args[0])
    names.append(name)
    for idx, buf in outs.items():
        buf.append("X(%s)\n" % norm(args[idx]))
    i = j + 1

for idx, fname in ((1, "zh-CN.h"), (3, "en.h")):
    path = os.path.join(ROOT, "locales", fname)
    with io.open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(HEADER)
        f.write("".join(outs[idx]))
    print("wrote", fname)
print("rows:", len(names))
