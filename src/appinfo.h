/* appinfo.h - THE place to rename the program and describe it.
 *
 * Everything the program calls itself lives here: change APP_NAME_W once, rebuild,
 * and the exe, its window classes, its ini file, its shortcuts and its file
 * properties all follow. To rebrand (e.g. to "captool"), edit the values below
 * and then check the "still manual" list at the bottom of this comment.
 *
 * Names come in two spellings: _W is the wide (UTF-16) form Win32 APIs take,
 * _A is the narrow form resource scripts and a few spots use.
 */

#define APP_NAME_W      L"sniplite"          /* shown to the user: tray tip, captions, titles */
#define APP_NAME_A      "sniplite"            /* narrow form, for resource scripts */

#define APP_EXE_W       L"sniplite.exe"       /* the exe's own file name */
#define APP_EXE_A       "sniplite.exe"

#define APP_INI_W       APP_NAME_W L".ini"   /* the settings file: same stem as the exe, next to it */
#define APP_INI_SECTION L"sniplite"           /* the [section] inside that file */

/* Internal window class names and single-instance marks: "<name>.<role>".
 * They are invisible to the user but must be unique per app and consistent
 * between the processes; the .S files carry their own UTF-16 copies (see below). */
#define APP_CLS_DAEMON   APP_NAME_W L".daemon"    /* the background window (common.h DAEMON_CLASS) */
#define APP_CLS_MUTEX    L"Local\\" APP_NAME_W L".daemon"  /* its single-instance mutex */
#define APP_CLS_REPLY    APP_NAME_W L".reply"     /* the IPC reply window (ipc.c) */
#define APP_CLS_PIN      APP_NAME_W L".pin"       /* a pinned window's class (pin.c) */
#define APP_CLS_LONG     APP_NAME_W L".long"      /* the long-capture window's class (scroll.c) */
#define APP_CLS_HOTKEY   APP_NAME_W L".hotkey"    /* the hotkey capture field's class (settings.c) */
#define APP_CLS_SETTINGS APP_NAME_W L".settings"  /* the settings window's mark (settings.h) */
#define APP_CLS_SHORTCUTS APP_NAME_W L".shortcuts"/* the shortcut list's mark (settings.h) */
/* The overlay and poke classes live in assembly as UTF-16 .short data:
 *   src/ov_input.S   w_ov_class  "sniplite.overlay", w_ov_title "sniplite"
 *   src/shot.S       w_poke_class "sniplite.poke"
 *   src/ov_base.S    .Lw_poke    "sniplite.poke"
 *   src/ov_show.S    .Lw_title   "sniplite"
 * Regenerate their .short values after a rename (tools/wstr.py prints them). */

/* File-name patterns built from the name. */
#define APP_OLD_GLOB    APP_NAME_W L".*.old"  /* swap leftovers: "sniplite.*.old" */
#define APP_DEFAULT_PNG APP_NAME_W L".png"    /* quick-save's fallback file name part */

/* Where an installed copy lives (install.h builds on these). */
#define APP_MENU_FOLDER  APP_NAME_W            /* the Start-menu folder name */
#define APP_LNK_SUFFIX   APP_NAME_W L".lnk"

/* ---- version: THE one place to bump it ------------------------------------
 * The resource scripts' VERSIONINFO and common.h's SNIPLITE_VERSION all come
 * from here. FileVersion and ProductVersion are separate on purpose: they may
 * legitimately differ (a build 1.6.1.3 of product 1.6). Three spellings are
 * needed per value (rc cannot turn "1.6.1" into 1,6,1,0): keep each value's
 * lines in sync on a release. */
#define APP_FILE_VERSION    "1.6.1"            /* FileVersion string */
#define APP_PRODUCT_VERSION "1.6.1"            /* ProductVersion string */
#define APP_VERSION_W       L"1.6.1"           /* SNIPLITE_VERSION (common.h aliases this) */
#define APP_VERSION_NUM     1,6,1,0            /* FILEVERSION / PRODUCTVERSION numbers (shared) */

/* ---- file properties: the Details tab of the exe's Properties --------------
 * res/sniplite.rc's VERSIONINFO block reads these. Windows fills in Size,
 * Modified date etc. itself; Language comes from the Translation entry. */
/* FileDescription (文件说明): fixed sentences, NOT built from APP_NAME -
 * they name the upstream project on purpose, so leave "sniplite" here even
 * when rebranding. Two languages: res/sniplite.rc has one StringFileInfo
 * block per language and Windows picks by the system UI language. */
#define APP_FILE_DESC_EN       "Extremely lightweight screenshot and pin tool - a personalized fork of the open-source project 'sniplite'"
#define APP_FILE_DESC_ZH       "极其轻巧的截图、贴图工具，基于原开源项目 【sniplite】 的个性化定制版"
#define APP_LEGAL_COPYRIGHT    "MIT License"       /* LegalCopyright */
/* Not emitted yet - uncomment the define AND the matching VALUE line in
 * res/sniplite.rc to enable:
 *   APP_COMPANY_NAME     "..."   CompanyName      (公司)
 *   APP_COMMENTS         "..."   Comments         (注释)
 *   APP_INTERNAL_NAME    APP_EXE_A  InternalName (内部名称)
 *   APP_LEGAL_TRADEMARKS "..."   LegalTrademarks (商标)
 *   APP_LCID             0x409,1200  a second Translation block for more
 *                                  languages in the version info
 */

/* Still manual after a rename (macros cannot reach these):
 *   res/sniplite.rc, res/setup.rc   - #include "appinfo.h" and use APP_* below
 *   the .S files in src             - the UTF-16 .short strings listed above
 *   src/lang_text.h + locales       - user-visible texts that mention the name
 *                                     (tools/rebrand.py rewrites them)
 *   build.ps1, pack.bat             - read APP_EXE_A from this file
 *   README.md, docs/README.zh-CN.md - documentation
 *   tools/rebrand.py, tools/wstr.py - the helper scripts
 *
 * ---- can the name be Chinese? -------------------------------------------
 *
 * YES for the parts a user sees or that are just paths:
 *   APP_NAME_W / APP_NAME_A   tray tip, window titles, captions, dialogs -
 *                             pure UTF-16 Win32 strings, Chinese is fine
 *   APP_MENU_FOLDER, *.lnk, INSTALL_DIR   file/folder names - Unicode OK
 *   APP_INI_W (the file name)  it is only a path next to the exe - Unicode OK
 *
 * NO (keep ASCII) for:
 *   APP_EXE_*        the exe name. Windows allows Unicode file names, but the
 *                    build (gcc -o, windres, findstr in pack.bat, cmd scripts
 *                    and most third-party tooling) assumes ASCII. Treat it as
 *                    required-ASCII in practice.
 *   APP_INI_SECTION  the [section] inside the ini. sniplite.ini is UTF-8, but
 *                    only the VALUES are UTF-8-decoded (ini_utf8 in config.c);
 *                    section and key names go through the system ANSI
 *                    codepage, so a Chinese section would not be found.
 *   APP_CLS_*        window class names, the mutex, the IPC marks. Win32 takes
 *                    Unicode here too, but they are invisible internals -
 *                    ASCII avoids edge cases for zero benefit.
 *   APP_OLD_GLOB     follows APP_EXE_*, so it inherits the ASCII rule.
 *
 * ---- encodings ------------------------------------------------------------
 *
 *   C sources, lang_text.h, the locale headers, README   UTF-8 (no BOM)
 *   res .rc files     UTF-8, declared by "#pragma code_page(65001)" at the top
 *   the .S files      UTF-16 as explicit .short code units - regenerate with
 *                   tools/wstr.py after a rename (it prints the values)
 *   sniplite.ini    UTF-8 without BOM; ASCII section/keys, UTF-8 values */
