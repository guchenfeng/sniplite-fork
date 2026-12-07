/* Preferences window. Runs as `sniplite.exe --settings` so its DLLs (comctl32,
 * COM, shell) never load into the background process. */
#pragma once
#include "common.h"

/* Window properties that mark the two dialogs for ipc_find_dialog. */
#define SETTINGS_MARK APP_CLS_SETTINGS
#define SHORTCUTS_MARK APP_CLS_SHORTCUTS

int settings_main(HINSTANCE inst, const WCHAR *page); /* `sniplite.exe --settings [update|ocr]` */
/* main.c, in the background program: open that window; page: NULL, "update" or "ocr". */
bool settings_open(const WCHAR *page);
int shortcuts_main(HINSTANCE inst); /* `sniplite.exe --shortcuts`: the short shortcut list */
