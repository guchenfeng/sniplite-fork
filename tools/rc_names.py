import io, os
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))

for p in ("res/sniplite.rc", "res/setup.rc"):
    s = io.open(p, encoding="utf-8").read()
    if "appinfo.h" not in s:
        s = s.replace('#include "resource.h"', '#include "resource.h"\n#include "appinfo.h"', 1)
    s = s.replace('CAPTION "sniplite"', "CAPTION APP_NAME_A")
    s = s.replace('VALUE "ProductName", "sniplite"', 'VALUE "ProductName", APP_NAME_A')
    s = s.replace('"sniplite.hotkey"', 'APP_NAME_A ".hotkey"')
    s = s.replace('RCDATA "sniplite.exe"', "RCDATA APP_EXE_A")
    s = s.replace('LTEXT           "sniplite",', "LTEXT           APP_NAME_A,")
    s = s.replace('VALUE "FileDescription", "sniplite setup"', 'VALUE "FileDescription", APP_NAME_A " setup"')
    io.open(p, "w", encoding="utf-8", newline="").write(s)
    print(p, "ok")
