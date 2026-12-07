/* Settings (sniplite.ini next to the exe) and hotkey text <-> key codes. */
#pragma once
#include "common.h"

/* the last two are for text: taken from the system only while the text recognition module is there */
enum { HK_CAPTURE = 1, HK_QUICK, HK_PIN, HK_TOGGLE, HK_COUNT };
enum { THEME_AUTO, THEME_LIGHT, THEME_DARK }; /* the capture's bars: as Windows is set, or always one */
/* the file names to choose from; at most so many characters of a program's name in front of one; room for the
 * longest, the program's name and its "_" included, with its 0 */
enum { NAME_COUNT = 7, APP_CAP = 40, NAME_CAP = APP_CAP + 1 + 32 };
enum { SAVE_PNG, SAVE_JPG, SAVE_BMP }; /* the extension a capture is saved with */

typedef struct {
    UINT mod[HK_COUNT], vk[HK_COUNT]; /* index HK_*; vk 0 = no hotkey */
    bool gdi;                         /* GDI capture instead of DXGI */
    bool tray;                        /* show the notification-area icon */
    bool pin_top;                     /* every pin stays above other windows */
    bool pin_text;                    /* a clipboard that holds text and no picture can be pinned too */
    bool auto_update;                 /* look for a newer release after start-up, then daily */
    bool exit_ask;                    /* ask before a capture with a selection is left (Esc, the close button) */
    bool also_save;                   /* a capture that is copied or pinned goes into a file as well */
    bool block_fullscreen;            /* no hotkeys while the window in front fills its screen */
    int theme;                        /* THEME_* */
    int detect;                       /* DETECT_* (ov_layout.inc) */
    int name;                         /* which of the NAME_COUNT file names (name_format) */
    int save_ext;                     /* SAVE_*: the extension a capture is saved with */
    int jpeg_quality;                 /* percent, 50..100: the JPEG encoder's ImageQuality */
    int png_filter;                   /* 0..6: the PNG encoder's FilterOption (0 = adaptive) */
    bool app_name;                    /* the program whose window was captured goes in front of the file's name */
    int app_title;                    /* and by what: 0 the program's name, 1 the window's title */
    bool open_capture;                /* sniplite opened by hand starts a capture, and quits when it is done */
    WCHAR save_dir[MAX_PATH];         /* default save location; empty: the desktop */
    WCHAR last_dir[MAX_PATH];         /* the folder of the file last saved through the save dialog */
    WCHAR block_apps[256];            /* no hotkeys while a program of these is in front: file names, | between them */
} Config;

void config_defaults(Config *c);             /* Snipaste-compatible: F1 / F3 / Shift+F3; Shift+F1 quick; for text F4 / Shift+F4 */
bool config_load(Config *c);                 /* defaults + sniplite.ini if present */
bool config_save(const Config *c);
void config_set_pin_top(bool on);            /* that one setting, changed from a pin's menu: into the file */
void config_set_exit_ask(bool on);           /* and that one, from the question itself */
void config_set_last_dir(const WCHAR *dir);  /* and the save dialog's folder, after it closed */
void config_path(WCHAR *out, int cap);
/* The name of a file made at that time, without its ending. app: a program's file name or a window's title to put in
 * front of it with a "_", or NULL; as name_app makes it. out: NAME_CAP characters; returns its length. */
int name_format(int name, const SYSTEMTIME *t, const WCHAR *app, WCHAR *out);
/* That text as it goes into a file's name: a final ".exe" and what a file name cannot hold left out, a run of white
 * space made one space, no spaces or dots at either end, at most APP_CAP characters. out: APP_CAP characters, not
 * ended with a 0; returns its length, 0 when nothing is left (or app is NULL). */
int name_app(const WCHAR *app, WCHAR *out);

/* The save preferences as the running program uses them (image.S asks through these;
 * apply_config and the --quick-save helper keep them current with save_prefs_apply). */
void save_prefs_apply(const Config *c);
int save_ext_kind(void);                    /* SAVE_* */
const WCHAR *save_ext_suffix(void);         /* ".png", ".jpg" or ".bmp" */
int save_jpeg_quality(void);                /* 50..100 */
int save_png_filter(void);                  /* 0..6 */
unsigned save_jpeg_quality_flt(void);       /* quality / 100.0f, as float bits (image.S) */
/* The --save-dialog helper: which of the SAVE_FILTER entries the suggested file's
 * extension belongs to (1-based), and its extension for OFN_DEFEXT. */
int save_dialog_filter(const WCHAR *path);
const WCHAR *save_ext_defext(const WCHAR *path);

bool hotkey_parse(const WCHAR *s, UINT *mod, UINT *vk); /* "Ctrl+Alt+A", "F1", "none" */
void hotkey_format(UINT mod, UINT vk, WCHAR *out);      /* out: >= 40 chars; "none" if vk == 0 */
