/* Texts of one language: one X("text") per row of src/lang_text.h, in the
 * same order and under the same #if program sections. Included by src/lang.c,
 * which defines X before including this file. */

/* Every text the user sees, in every language. One row per text:
 *   X(name, 简体中文, 繁體中文, English, 日本語, 한국어, Français, Deutsch, Español)
 * Included several times with different X (lang.h: the numbers S_<name>; lang.c: the
 * texts; lang.inc: the numbers for the assembly). Each program has its own rows:
 * sniplite.com (CONSOLE), the installer (SETUP), sniplite.exe (neither).
 * A row's texts take the same % arguments in the same order. */

#if defined(CONSOLE)

X(": fast, light screenshots\n" "\n" "  sniplite                     start (shows the status if already running)\n" "  sniplite capture             start a capture, like pressing F1\n" "  sniplite capture --full --out a.png        save the whole screen to a file\n" "  sniplite capture --rect 0,0,800,600        copy that area to the clipboard\n" "  sniplite capture --wait --out folder\\      select an area into that folder; returns when done\n" "  sniplite capture --wait --once             if not running yet: quits when it is done\n" "  sniplite pin [image]         pin an image, or the clipboard without one\n" "  sniplite ocr                 select an area and read its text; --copy copies it at once\n" "  sniplite settings            open Settings\n" "  sniplite update              check for updates; --install installs the new version\n" "  sniplite status              show the status\n" "  sniplite quit                quit\n" "\n" "Tips:\n" "  capture also takes --clip (copy) and --pin (pin), together if you like; --out also takes a folder\n" "  start can set hotkeys for this run: --hotkey Ctrl+Alt+A (also --pin-hotkey, --toggle-hotkey)\n" "  start --gdi uses the low-memory capture mode, --dxgi goes back to the fastest\n" "  add --json to any command for output a program can read\n" "\n" "Exit codes: 0 ok, 1 failed, 2 bad arguments, 3 not running, 4 nothing to pin, 5 hotkey in use, 6 cancelled\n")


X("sniplite.exe not found. It must be in the same folder as sniplite.com\n")

X("Cannot start sniplite.exe\n")

X("sniplite.exe did not start properly\n")

X("Usage: sniplite update [--install] [--json]\n")

X("Downloading the new version...\n")

X("Updated to %s\n")

X("Check failed. Is the network up?\n")

X("Update failed. Try again later\n")

X("New version %s (this is %s). Run sniplite update --install to install it\n")

X("No release yet\n")

X("%s is the latest version\n")

X("sniplite is not running\n")

X("sniplite quit before the capture ended\n")

X("Cannot reach the sniplite background process\n")


#elif defined(SETUP)

X("Segoe UI")

X("Install sniplite")

X("A tiny, fast screenshot and pin tool")

X("Install to %s")

X("Change folder…")

X("Start with Windows")

X("Also install text recognition (12 MB download)")

X("Install")

X("Cancel")

X("Done. sniplite is running in the background.")

X("Done. Press F1 to capture, F3 to pin.")

X("Finish")

X("Install failed: cannot write the program files.")

/* also the name of the Start menu shortcut (install.h) */
X("Uninstall sniplite")


#else

/* the font of every window and of the text drawn on screenshots and pins */
X("Segoe UI")


/* ---- replies to commands (main.c) ---- */
X("%s needs a value\n")

X("Unknown option: %s (see sniplite help)\n")

X("Bad hotkey: %s (e.g. F1, Ctrl+Alt+A, Shift+F3, none)\n")

X("Use --gdi or --dxgi, not both\n")

/* status: the hotkey labels in the order of HK_*, at most 15 columns wide */
X("Capture key")

X("Quick capture")

X("Pin key")

X("Show/hide pins")

X("Read text key")

X("Copy text key")

X("sniplite %s is running (PID %lu)\n")

X("None")

X(" (failed: another app may be using it)")

X("Capture mode")

X("DXGI (GPU)")

X("DXGI starting")

X("Pins")

X("Last capture")

/* "<1> 12.3 <2> 4.5 <3> 6.7 <4>" */
X("key to screen ")

X(" ms (grab ")

X(", draw ")

X(")\n")

/* tray icon tooltip */
X("\nCapture %s")

X("\nPin %s")

X("sniplite update")

X("%s is out. Click to update.")

X("Capture failed\n")

X("The area is off screen\n")

X("Out of memory\n")

/* "<1> 4.5 <2>" */
X("Captured %d×%d (grab ")

X(" ms)\n")

X("Saved: %s\n")

X("Save failed: %s\n")

X("Copied to the clipboard\n")

X("Copy to the clipboard failed\n")

X("Pinned to the screen\n")

X("Pin failed\n")

X("A capture is in progress\n")

/* `capture --wait`: how the capture ended */
X("Captured %d×%d\n")

X("Cannot start a capture\n")

X("--rect takes X,Y,width,height, e.g. --rect 0,0,800,600\n")

X("Cannot read the image: %s\n")

X("No image or text in the clipboard\n")

/* the same while text is not pinned (G_PIN_TEXT off) */
X("No image in the clipboard\n")

X("Cannot read the clipboard\n")

X("Pinned %d×%d\n")

X("sniplite has quit\n")

X("Cannot open Settings\n")

X("Unknown command: %s (see sniplite help)\n")


/* ---- tray menu ---- */
X("Capture")

X("Pin")

X("Show all pins")

X("Hide all pins")

X("Close all pins")

X("Settings...")

X("Help")

X("Check for updates")

X("About sniplite")

X("Quit")

X("A light, fast screenshot and pin tool")

X("Some hotkeys could not be registered. Another app (Snipaste, say) may be using them:\n\n")

X("\nChange them in Settings, from the tray icon.")


/* ---- preferences (settings.c, sniplite.rc) ---- */
X("sniplite Settings")

X("sniplite Shortcuts")

/* the tabs, in the order of PG_* */
X("General")

X("Capture")

X("Hotkeys")

X("Update")

X("About")

X("Start with Windows")

X("Show the tray icon")

X("The tray icon is hidden. To open Settings:\n\t1- Start sniplite.exe again\n\t2- Right-click a pin and choose Settings")

X("Keep pins on top")

X("Pin clipboard text")

X("Language:")

X("Auto (%s)")

X("Toolbar theme:")

X("Same as Windows")

X("Light")

X("Dark")

X("Settings file")

X("Path:")

X("Open folder")

X("Open")

X("Reset")

X("Mode:")

X("Fast (DXGI)")

X("Low memory (GDI)")

/* the tooltips of the two ways to capture */
X("Reads the screen from the GPU and keeps about 50 MB of driver memory.")

X("Keeps no extra memory, but is a little slower on big screens.")

/* what a capture offers under the mouse, in the order of DETECT_* */
X("Detect:")

X("Windows and controls")

X("Windows only")

X("Windows and UI elements")

X("Ask before leaving a capture")

X("Default save location")

X("Change…")

X("File name format:")

X("Start the file name with:")

/* what goes there, in the order of Config.app_title */
X("the program's name")

X("the window's title")

X("Also save each capture as a file")

/* the question itself (main.c): its text, its box, its button */
X("Leave this capture?")

X("Ask when leaving")

X("Leave")

X("Capture:")

X("Quick capture:")

X("Pin:")

X("Hide/show pins:")

X("Read text:")

X("Copy text:")

X("Click a field, then press the new keys. Backspace clears it.")

X("Leave the hotkeys to full-screen apps (like games)")

X("Leave the hotkeys to:")

X("Manage")

/* the window that lists them, and the one that takes them as text */
X("Apps the hotkeys are left to")

X("&New")

X("&Edit")

X("&Browse…")

X("&Delete")

X("Edit &text…")

X("File names of the apps, with | between them:")

X("Programs (*.exe)")

X("Shortcuts")

X("OK")

X("Version %s")

X("Check now")

X("Update now")

X("Check for updates automatically")

X("Only asks GitHub for the latest version. Nothing is uploaded.")

X("License: MIT")

X("Press the keys")

/* the shortcut list: three groups, then what each row does and its keys */
X("Capture")

X("Pins")

X("Tips")

X("Start a capture")

X("Save the whole screen")

X("Select a whole window")

X("Copy")

X("Save")

X("Pin to the screen")

X("Recognize text")

X("Scrolling capture")

X("Cancel")

X("Undo")

X("Pin the clipboard")

X("Zoom")

X("Opacity")

X("Close")

X("Bigger / smaller area")

X("Move by one pixel")

X("Move by ten pixels")

X("Pick a color")

X("Click")

X("Enter or double-click")

X("Wheel")

X("Ctrl+Wheel")

X("Double-click or Esc")

X("Wheel while capturing")

X("Arrow keys, W A S D")

X("The same with Shift")

X("C while capturing")

X("(none)")

/* the update page's status line */
X("Checking...")

X("Check failed.")

X("New version: %s")

X("You're up to date.")

X("No release yet.")

X("Check failed. Is the network up?")

X("Updating restarts sniplite and closes the pins on screen.\nContinue?")

X("Downloading...")

X("Downloading... %d%%")

X("Download failed. Try again later.")

X("Installing...")

X("Install failed.")

X("Cannot create the startup shortcut.")

X("Cannot remove the startup shortcut.")


/* ---- uninstall (uninstall.c); the title is also the Start menu shortcut's name ---- */
X("Uninstall sniplite")

X("Uninstall sniplite?\nThe program, its settings and shortcuts will be removed.")

X("sniplite was uninstalled.")


/* ---- the comments at the top of sniplite.ini (config.c) ---- */
X("; sniplite settings (delete this file to reset them)\r\n")

X("; hotkeys: F1, Ctrl+Alt+A, Shift+PrtSc, or none\r\n")

X("; capture: dxgi is the fastest, gdi uses the least memory\r\n")


/* ---- the capture overlay (ov_*.S) ---- */
/* tool bar tooltips: the tools in the order of the buttons */
X("Rectangle  Ctrl+1")

X("Ellipse  Ctrl+2")

X("Line  Ctrl+3")

X("Arrow  Ctrl+4")

X("Pen  Ctrl+5")

X("Marker  Ctrl+6")

X("Mosaic  Ctrl+7")

X("Text  Ctrl+8")

X("Number  Ctrl+9")

X("Spotlight")

X("Magnifier")

X("Undo  Ctrl+Z")

X("Redo  Ctrl+Y")

X("Pin to the screen  Ctrl+T / F3")

X("Save  Ctrl+S")

X("Cancel  Esc")

X("Copy  Enter / Ctrl+C")

X("Recognize text  Ctrl+O")

X("Copy text  Ctrl+Shift+C")

X("Scrolling capture  Ctrl+L")

/* in the property bar, but two of the commands (B_FRONT and B_BACK follow B_LONG) */
X("Bring to front")

X("Send to back")

/* the three sizes */
X("Thin  (wheel to change)")

X("Medium  (wheel to change)")

X("Thick  (wheel to change)")

/* the magnifier's three sizes: its factors, the same in every language */
X("×2")

X("×3")

X("×4")

/* the eight colors in the order of the swatches */
X("Red")

X("Orange")

X("Yellow")

X("Green")

X("Blue")

X("Purple")

X("Black")

X("White")

X("Save failed. Check the path and permissions.")


/* ---- pins (pin.c) ---- */
X("Opacity %d%%")

X("Copied")

X("Saved")

X("Save failed")

X("Copy\tCtrl+C")

X("Save as...\tCtrl+S")

X("Original size")

X("Close\tEsc")

X("Copy text")

X("All pins on top")

X("This pin on top")


/* ---- text recognition (ocr.c) ---- */
X("Reading the text...")

X("Text copied")

X("Screenshot saved")

X("No text found")

X("The text recognition module is not installed")

X("Text recognition failed")

X("Copy")

X("Table")


/* ---- the long screenshot (scroll.c) ---- */
X("Scroll the page: it is stitched as you go")

X("Too fast: scroll back a little")

X("As long as it can get")


/* ---- preferences: the text recognition page (settings.c, ocr_get.c) ---- */
X("Text recognition module: not installed")

X("Text recognition module: installed (%d MB)")

X("Download and install")

X("Cancel")

X("Remove")

X("The download did not pass verification. Try again.")

X("Cannot write to the program's folder.")

X("Optional: a 12 MB download, 23 MB installed. It reads the text and tables in a capture, entirely on this computer.\nModels: PaddleOCR PP-OCRv6. Runtime: ONNX Runtime. Downloaded from sniplite's releases on GitHub, with their licenses.")


/* ---- the save dialog (image.S); | stands for the separator between filter parts ---- */
X("PNG image (*.png)|*.png|JPEG image (*.jpg)|*.jpg;*.jpeg|BMP image (*.bmp)|*.bmp|")

X("Save the capture")


/* ---- more of `capture --wait` (CAP_SEL): here at the end, so the numbers of the rows the capture uses stay ---- */
X("Text recognized\n")

X("Long screenshot ended\n")

X("Capture cancelled\n")


/* ---- preferences: opening sniplite for one capture (settings.c) ---- */
X("Capture on opening, quit when done")

X("Opening sniplite now starts a capture; it quits when the capture is done and its pins are closed.\n" "Started with Windows, it still stays in the tray.\nHold Shift while opening sniplite for Settings.")


X("Extension:")

X("Compression:")


#endif
