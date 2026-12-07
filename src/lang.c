/* The texts in the two languages this fork keeps, and the choice between them
 * (lang.h). Each table is built at compile time from locales/<lang>.h: one
 * X("text") per row of lang_text.h, in the same order. */
#include "lang.h"

#define X(text) L##text,
static const WCHAR *const kZh[S_COUNT] = {
#include "../locales/zh-CN.h"
};
#undef X

#define X(text) L##text,
static const WCHAR *const kEn[S_COUNT] = {
#include "../locales/en.h"
};
#undef X

static const struct {
    const WCHAR *code, *name;
    const WCHAR *const *texts;
} kLang[LG_COUNT] = {
    {L"zh-CN", L"简体中文", kZh},
    {L"en", L"English", kEn},
};

const WCHAR *const *g_tr = kZh;
static int g_choice = LG_AUTO;

int lang_system(void)
{
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_CHINESE ? LG_ZH_CN : LG_EN;
}

void lang_choose(int lang)
{
    g_choice = lang >= 0 && lang < LG_COUNT ? lang : LG_AUTO;
    g_tr = kLang[g_choice == LG_AUTO ? lang_system() : g_choice].texts;
}

int lang_choice(void) { return g_choice; }
const WCHAR *lang_name(int lang) { return kLang[lang].name; }
const WCHAR *lang_code(int lang) { return kLang[lang].code; }
const WCHAR *lang_text(int lang, int s) { return kLang[lang].texts[s]; }

void ini_path(WCHAR *out, int cap)
{
    DWORD n = GetModuleFileNameW(NULL, out, (DWORD)cap);
    WCHAR *sl = n && n < (DWORD)cap ? wcsrchr(out, L'\\') : NULL;
    if (sl && (sl - out) + 13 < cap)
        lstrcpyW(sl + 1, APP_INI_W);
    else
        out[0] = 0;
}

void lang_init(const WCHAR *ini)
{
    WCHAR own[MAX_PATH], v[16];
    if (!ini) {
        ini_path(own, MAX_PATH);
        ini = own;
    }
    int lang = LG_AUTO; /* also for a code this version does not know */
    if (ini[0] && GetPrivateProfileStringW(APP_INI_SECTION, L"lang", L"", v, COUNTOF(v), ini))
        for (int i = 0; i < LG_COUNT; i++)
            if (arg_eq(v, kLang[i].code))
                lang = i;
    lang_choose(lang);
}

#if !defined(CONSOLE) && !defined(SETUP)
const WCHAR *lang_save_filter(void)
{
    static WCHAR filter[160]; /* the longest is under 90 */
    int n = lstrlenW(lstrcpynW(filter, T(SAVE_FILTER), COUNTOF(filter) - 1));
    for (int i = 0; i < n; i++)
        if (filter[i] == L'|')
            filter[i] = 0;
    return filter;
}
#endif

#ifndef CONSOLE
/* ---- dialogs ------------------------------------------------------------------------
 * A dialog takes its font, and from the font its size on screen, out of its template.
 * The templates in the .rc name one font, so each is copied with the font of the
 * language in use written in its place.
 *
 * DLGTEMPLATEEX: a fixed head of 26 bytes; menu, class and title, each a string (the
 * first two may instead be 0xFFFF and a number); point size, weight, italic and
 * character set; the font name; then, on the next multiple of 4 bytes, the controls. */
static DLGTEMPLATE *dialog(HINSTANCE inst, int id)
{
    HRSRC r = FindResourceW(inst, MAKEINTRESOURCEW(id), (LPCWSTR)RT_DIALOG);
    HGLOBAL g = r ? LoadResource(inst, r) : NULL;
    const WORD *src = g ? LockResource(g) : NULL;
    size_t size = r ? SizeofResource(inst, r) : 0;
    if (!src || size < 32 || src[0] != 1 || src[1] != 0xFFFF || !(*(const DWORD *)(src + 6) & DS_SETFONT))
        return NULL;
    const WORD *p = src + 13;
    for (int k = 0; k < 2; k++) { /* menu, class */
        if (*p == 0xFFFF)
            p += 2;
        else
            while (*p++) {
            }
    }
    while (*p++) { /* title */
    }
    p += 3;
    size_t head = (size_t)((const BYTE *)p - (const BYTE *)src); /* everything before the font name */
    while (*p++) {
    }
    size_t ctl = ((size_t)((const BYTE *)p - (const BYTE *)src) + 3) & ~(size_t)3;
    size_t rest = size > ctl ? size - ctl : 0;

    const WCHAR *face = T(FONT);
    size_t name = ((size_t)lstrlenW(face) + 1) * sizeof(WCHAR);
    size_t ctl2 = (head + name + 3) & ~(size_t)3;
    BYTE *out = mem_alloc(ctl2 + rest);
    if (!out)
        return NULL;
    memcpy(out, src, head);
    out[head - 1] = DEFAULT_CHARSET; /* the template asks for the Chinese one */
    memcpy(out + head, face, name);
    memcpy(out + ctl2, (const BYTE *)src + ctl, rest);
    return (DLGTEMPLATE *)out;
}

INT_PTR lang_dialog_box(HINSTANCE inst, int id, HWND owner, DLGPROC proc)
{
    DLGTEMPLATE *t = dialog(inst, id);
    INT_PTR r = t ? DialogBoxIndirectParamW(inst, t, owner, proc, 0)
                  : DialogBoxParamW(inst, MAKEINTRESOURCEW(id), owner, proc, 0);
    mem_free(t);
    return r;
}

HWND lang_dialog_create(HINSTANCE inst, int id, HWND owner, DLGPROC proc)
{
    DLGTEMPLATE *t = dialog(inst, id);
    HWND h = t ? CreateDialogIndirectParamW(inst, t, owner, proc, 0)
               : CreateDialogParamW(inst, MAKEINTRESOURCEW(id), owner, proc, 0);
    mem_free(t);
    return h;
}
#endif
