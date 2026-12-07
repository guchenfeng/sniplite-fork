/* Text recognition was removed from this fork. The overlay, pin and scroll code
 * still calls these entry points (buttons, hotkeys, the long-shot bar, pin menus);
 * with the module never "there" they all stay inert, so no caller had to change. */
#include "ocr.h"

uint8_t ocr_panel_on;
uint8_t ocr_there;

bool ocr_installed(void) { return false; }
void ocr_dir(WCHAR *dir, int cap) { if (cap > 0) dir[0] = 0; }
int ocr_get(volatile LONG *cancel, void (*progress)(int, void *), void *ctx)
{
    (void)cancel; (void)progress; (void)ctx;
    return OCR_GET_NET;
}
bool ocr_remove(void) { return false; }
bool ocr_packed(void) { return false; }
bool ocr_unpack(void) { return false; }
bool ocr_mend(void) { return false; }
int ocr_size_mb(void) { return 0; }
bool ocr_load(const WCHAR *dir, int threads) { (void)dir; (void)threads; return false; }
bool ocr_run(const uint32_t *px, int stride, int w, int h, float screen, OcrOut *out)
{
    (void)px; (void)stride; (void)w; (void)h; (void)screen; (void)out;
    return false;
}

void ocr_refresh(void) {}
void ocr_capture(bool copy) { (void)copy; }
void ocr_then(int mode) { (void)mode; }
void ocr_warm(void) {}
void ocr_panel(void) {}
void ocr_follow(void) {}
void ocr_hide(void) {}
void ocr_copy(void) {}
bool ocr_picture(const uint32_t *px, int w, int h, RECT beside, HWND owner)
{
    (void)px; (void)w; (void)h; (void)beside; (void)owner;
    return false;
}
bool ocr_picture_shown(void) { return false; }
void ocr_picture_hide(void) {}
int ocr_helper(int argc, WCHAR **argv) { (void)argc; (void)argv; return 1; }

void ocr_text(const OcrOut *o, WCHAR between, Str *s) { (void)o; (void)between; (void)s; }
bool ocr_table(const OcrOut *o, const uint32_t *px, int stride, int w, int h, Str *s)
{
    (void)o; (void)px; (void)stride; (void)w; (void)h; (void)s;
    return false;
}
void ocr_free(OcrOut *o) { (void)o; }
const WCHAR *ocr_error(void) { return L""; }

void notice_corner(const WCHAR *line, const WCHAR *path, POINT on_monitor, int stay_ms)
{
    (void)line; (void)path; (void)on_monitor; (void)stay_ms;
}
void notice_wait(void) {}
