"""wstr.py - print a string as GNU-as .short data, for the UTF-16 literals in src/*.S.

The assembly files cannot use the APP_* macros of src/appinfo.h, so after a
rename regenerate the affected lines:

    python extra_tools/wstr.py "captool.overlay"

and paste the output where the old .short sequence was (keep the /* L"..." */
comment above it).
"""
import sys

def main():
    if len(sys.argv) != 2:
        sys.exit('usage: python extra_tools/wstr.py "text"')
    s = sys.argv[1] + "\0"
    words = ["0x%04X" % ord(c) for c in s]
    for i in range(0, len(words), 8):
        print("        .short " + ", ".join(words[i:i + 8]))

if __name__ == "__main__":
    main()
