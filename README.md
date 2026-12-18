<div align="center">

<img src="pics/icon.png" width="96" alt="sniplite icon">

![English](https://img.shields.io/badge/English-1677e5?style=flat-square) [![简体中文](https://img.shields.io/badge/%E7%AE%80%E4%BD%93%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](docs/README.zh-CN.md)

[![version](https://img.shields.io/github/v/tag/guchenfeng/sniplite-fork?sort=date&label=version&style=flat-square&color=1677e5)](https://github.com/guchenfeng/sniplite-fork/tags) ![system](https://img.shields.io/badge/system-Windows%2010%20%2F%2011-3b82f6?style=flat-square) [![license](https://img.shields.io/badge/license-MIT-3b82f6?style=flat-square)](LICENSE)

</div>

# sniplite

A tiny, fast screenshot and pin tool, with its core written in assembly

*This is a personalized version of the "v1.6.1" version of the open-source project: [MrTangLuyao/sniplite](https://github.com/MrTangLuyao/sniplite)*

> [!TIP]
> The icon is at the right end of the taskbar; click the small arrow there if you do not see it. To keep it in view, search Windows Settings for "Other system tray icons" and turn sniplite on.

## Fork notes

### Personal customizations

- OCR removed: `ocr_ui.c`, `ocr_table.c`, `ocr_get.c`, `ort.h` and the real engine are gone; `src\ocr.c` is a stub that reports the module as absent, so every OCR call site stays inert. The OCR settings page, hotkeys, tray/menu entries and `--ocr` helper are removed too.
- Save extension and encoder options: `save_ext`, `jpeg_quality`, `png_filter` in `sniplite.ini`; the WIC encoder options are written through the frame's property bag in `src\image.S` (`IPropertyBag::Write`), chosen by the actual file extension, not the setting.
- There is no longer 'sniplite.com' in the build and install program; The command line retains only what is necessary for the internal use of 'Exe' .
- Two languages only: `locales\en.h` + `locales\zh-CN.h`, generated from `src\lang_text.h` by `extra_tools\split_langs.py`; `extra_tools\check_langs.py` checks they match.
- `config_save` writes `sniplite.ini.tmp` and swaps it in, so a crash mid-write cannot leave half a file.
- Rebranding: every program name lives in `src/appinfo.h` (`APP_*`); `res/*.rc` and `build.ps1` read it too. The display name (`APP_NAME_W`) may be Chinese; the exe name, ini section and internal class names must stay ASCII - see the comments in `appinfo.h`. `extra_tools/rebrand.py` rewrites the texts, `extra_tools/wstr.py` regenerates the `.S` UTF-16 strings.

### Component layout explanation(`res\sniplite.rc`)

The settings window is a plain Win32 dialog: `IDD_SETTINGS` holds a tab control (`IDC_TABS`), and each `IDD_PAGE_*` is a child dialog template stretched over the tab's display area. One line per control; comments are allowed (`/* ... */`).

Two parameter orders exist - mind which form you use:

```rc
PUSHBUTTON  "", IDC_DEFAULTS, 152, 200, 60, 15
/*        text  id           x    y    w   h   [style]  -> style AFTER geometry */

CONTROL     "", IDC_TABS, "SysTabControl32", WS_TABSTOP, 6, 6, 240, 256
/*        text  id      class            style        x   y   w    h  -> style BEFORE geometry */
```

- `x`, `y` - the control's top-left corner, measured from the dialog's (or page's) top-left corner
- `width`, `height` - control size in dialog base units (scale with font and DPI, not pixels)
- `style` - `WS_*`/`BS_*`/`CBS_*`/`ES_*` flags joined by `|`; optional on the keyword forms
- A `COMBOBOX`'s height is the room its drop-down list needs when open; closed, it is one line high
- Control IDs (`IDC_*`) are defined in `res\resource.h`; texts are set from `src\lang_text.h` at runtime, the `.rc` only carries geometry

Control text is never stored in the `.rc` (it is filled in by `settings.c` from the language tables), so to move or resize a control you only edit its `x, y, width, height` numbers.

### Rebranding name steps ([Fork notes - Personal customizations](#personal-customizations))

1. Modify the APP_* values in src/appinfo.h (the name, exe, and version are all in this file)
2. python extra_tools/rebrand.py captool (Modify display text)
3. python extra_tools/split_langs.py (Regenerate language file)
4. python extra_tools/wstr.py "captool.overlay" etc. (Update the UTF-16 string in .S)
5. build.ps1 build

## Default shortcuts

| Key | What it does |
| --- | --- |
| **F1** | Capture |
| **Shift+F1** | Quick capture: the screen under the mouse straight into a file (the folder is set in Settings) |
| **F3** | Pin the copied image or text to the screen |
| **Shift+F3** | Hide / show all pins |
| **Enter** | Copy the capture |
| **Ctrl+S** | Save the capture |
| **Ctrl+T** | Pin the capture to the screen |
| **Middle click** | Pin the capture to the screen |
| **Ctrl+L** | Long screenshot: scroll, and it is stitched |
| **Esc** | Cancel the capture |
| **Arrow keys**, **W A S D** | Move the cursor or the selection by one pixel; with Shift, by ten |
| **Wheel** | Capturing: pick a bigger or smaller window; on a pin: zoom |
| **Double-click** | Close a pin |

## FAQ

**How big is it?**

Tiny: under 1 MB.

**How do I take a long screenshot?**

Select the area, click the long screenshot button (Ctrl+L) and scroll the page yourself. sniplite stitches what scrolls by, and a strip beside the area shows the result so far. Enter copies it and Esc cancels; you can also save it, pin it or read its text.

**Where are my captures saved?**

Ctrl+S opens the save dialog in the folder you last saved to; the first time, or if that folder is gone, in your user profile folder. Quick captures (Shift+F1) go straight into the default save location, which is your user profile until you change it on the Capture page of Settings. Tick "Also save each capture as a file" there, and every capture you copy or pin goes into that folder too. On the same page, Extension picks PNG, JPEG or BMP for the files, and Compression follows it: JPEG quality or the PNG filter. Under File name format you pick how the files are named, from a few patterns with the date and time. Tick "Start the file name with:" below it, and each name begins with the program whose window you captured, as in `Obsidian_sniplite_2026-12-03_10-15-00.png`, or with that window's title, as you choose in the list under it.

**What if the hotkeys get in the way of a game?**

On the Hotkeys page of Settings, tick "Leave the hotkeys to full-screen apps (like games)": while a program that fills its screen is in front, sniplite lets go of its hotkeys and the keys reach that program; they come back when you switch away. Programs that do not run full screen can be added under "Leave the hotkeys to": click Manage, then New to type a file name such as `game.exe`, or Browse to pick the program.

**How much memory does it use?**

About 50 MB most of the time, nearly all of it held by the graphics driver, and a little more right after a capture. To use less, choose Low memory on the Capture page of Settings: about 2 MB, with slower captures.

**Can it open straight into a capture, like QQ, and quit afterwards?**

Tick "Capture on opening, quit when done" on the General page of Settings. Then opening sniplite starts a capture at once, and sniplite quits when it is done (after its pins are closed). Started with Windows, it still stays in the tray; hold Shift while opening it for Settings.

> Removed: `sniplite capture --once` does the same from the command line.

**What does it leave on my computer?**

It needs no administrator rights and does not touch the registry. Changing a setting, or saving through the save dialog (it remembers the folder), creates one settings file; delete it to get the defaults back.

**How do I change the language?**

sniplite follows the language of Windows. To use another, open Settings from the tray icon and pick it under Language.

**Is there a command line?**

*No, the personalized version removed that.*

> Yes. Run sniplite help to see it.

## Build it yourself

Install [w64devkit](https://github.com/skeeto/w64devkit) (or another MinGW-w64), add its `bin` folder to PATH and run `powershell -ExecutionPolicy Bypass -File build.ps1`; the portable exe appears in the `build` folder (`pack.bat` copies it to `build\dist`). The source is in `src`: the fast parts are assembly files (`.S`), assembled by gcc with the GNU assembler, the rest is C (`.c`). No C runtime is linked, only the system libraries that come with Windows. Texts live in `src\lang_text.h` (the list) and `locales\*.h` (one file per language); `python extra_tools\check_langs.py` verifies they stay in sync.

## License

[MIT](LICENSE)


