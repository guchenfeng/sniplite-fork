import io, os, sys
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "src"))

# config.c: ini section name and filename prefix
p = "config.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"sniplite"', "APP_INI_SECTION")
s = s.replace('L"sniplite_', 'APP_NAME_W L"_')
s = s.replace('L"[sniplite]\\r\\n"', 'L"[" APP_INI_SECTION "]\\r\\n"')
io.open(p, "w", encoding="utf-8", newline="").write(s)

# lang.c: ini file name + section
p = "lang.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"sniplite.ini"', "APP_INI_W")
s = s.replace('L"sniplite"', "APP_INI_SECTION")
io.open(p, "w", encoding="utf-8", newline="").write(s)

# ipc.c: reply window class
p = "ipc.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"sniplite.reply"', "APP_CLS_REPLY")
io.open(p, "w", encoding="utf-8", newline="").write(s)

# pin.c: pin class + window title
p = "pin.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"sniplite.pin"', "APP_CLS_PIN")
s = s.replace(', L"sniplite"', ", APP_NAME_W")
io.open(p, "w", encoding="utf-8", newline="").write(s)

# scroll.c: long-capture class + title
p = "scroll.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"sniplite.long"', "APP_CLS_LONG")
s = s.replace(', L"sniplite"', ", APP_NAME_W")
io.open(p, "w", encoding="utf-8", newline="").write(s)

# settings.c: lnk names, hotkey class, version string
p = "settings.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"\\\\sniplite.lnk"', 'L"\\\\" APP_NAME_W L".lnk"')
s = s.replace('L"sniplite.lnk"', 'APP_NAME_W L".lnk"')
s = s.replace('L"sniplite.hotkey"', "APP_CLS_HOTKEY")
s = s.replace('L"sniplite " SNIPLITE_VERSION', 'APP_NAME_W L" " SNIPLITE_VERSION')
io.open(p, "w", encoding="utf-8", newline="").write(s)

# main.c: window titles, msgbox titles, old-file glob, default png
p = "main.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"sniplite.*.old"', "APP_OLD_GLOB")
s = s.replace('L"sniplite.png"', "APP_NAME_W L\".png\"")
s = s.replace('L"sniplite %s\\n"', 'APP_NAME_W L" %s\\n"')
s = s.replace(', L"sniplite",', ", APP_NAME_W,")
s = s.replace('L"sniplite")', 'APP_NAME_W)')
io.open(p, "w", encoding="utf-8", newline="").write(s)

# update.c: start-menu lnk path + user agent
p = "update.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"%s\\\\Microsoft\\\\Windows\\\\Start Menu\\\\Programs\\\\sniplite\\\\sniplite.lnk"',
              'L"%s\\\\Microsoft\\\\Windows\\\\Start Menu\\\\Programs\\\\" APP_MENU_FOLDER L"\\\\" APP_LNK_SUFFIX')
s = s.replace('L"sniplite/" SNIPLITE_VERSION', 'APP_NAME_W L"/" SNIPLITE_VERSION')
io.open(p, "w", encoding="utf-8", newline="").write(s)

# uninstall.c: file lists
p = "uninstall.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"sniplite.com"', 'L"sniplite.com" /* gone in this fork; kept to clean old installs */')
s = s.replace('L"sniplite.ini"', "APP_INI_W")
s = s.replace('L"sniplite.exe.new"', "APP_EXE_W L\".new\"")
s = s.replace('L"sniplite.exe"', "APP_EXE_W")
s = s.replace('L"sniplite.*.old"', "APP_OLD_GLOB")
io.open(p, "w", encoding="utf-8", newline="").write(s)

# setup.c: exe/ini names (not compiled by build.ps1, kept consistent anyway)
p = "setup.c"
s = io.open(p, encoding="utf-8").read()
s = s.replace('L"sniplite.exe"', "APP_EXE_W")
s = s.replace('L"sniplite.ini"', "APP_INI_W")
s = s.replace('L"sniplite " SNIPLITE_VERSION', 'APP_NAME_W L" " SNIPLITE_VERSION')
io.open(p, "w", encoding="utf-8", newline="").write(s)

print("done")
