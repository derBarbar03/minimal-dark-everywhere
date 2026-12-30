// ==WindhawkMod==
// @id              minimal-dark-explorer-sidebar
// @name            Minimal Dark Seitenleiste
// @description     Seitenleiste des Explorers im Minimal-Dark-Look: Pfeile und Trennlinien im Akzent, Pins grau, Akzentrahmen bei Hover
// @version         0.3.0
// @author          Minimal Dark
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Minimal Dark Seitenleiste

Färbt die Seitenleiste des Explorers, also den Ordnerbaum links, passend zu Minimal Dark:

- Ausklapp-Pfeile im Akzent
- Trennlinien zwischen den Bereichen im Akzent
- Pins grau `#8b929a`, 4 px weiter links, damit sie nicht am Hover-Rahmen kleben
- Hover: Fläche `#1e1e1e`, 1-px-Rahmen im Akzent, Ecken 5 px, wie bei den Knöpfen oben

Die Seitenleiste ist kein XAML, deshalb kann der Explorer Styler sie nicht erreichen. Dieser Mod
greift beim Zeichnen ein. Dateien werden nicht verändert. Wird der Mod ausgeschaltet, kommt das
Windows-Aussehen zurück.

Für die Trennlinien lädt Windhawk beim ersten Start die Symbole von `explorerframe.dll`. Das kann
einen Moment dauern. Klappt das nicht, funktioniert der Rest trotzdem.

Vorgehen bei Pins und Trennlinien nach "File Explorer navigation pane: thin divider, even padding"
von NDruce (MIT).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- accentColor: "#CA5010"
  $name: Akzent
  $description: Pfeile, Trennlinien und Rahmen bei Hover, als Hex-Farbe
- arrows: true
  $name: Pfeile im Akzent
- separators: true
  $name: Trennlinien im Akzent
- pinColor: "#8B929A"
  $name: Farbe der Pins
  $description: Hex-Farbe. Leer lassen, um die Pins nicht zu ändern
- pinShift: 4
  $name: Pins nach links rücken
  $description: Abstand in px bei 100 %, damit der Pin nicht am Rahmen klebt. 0 = Windows-Lage
- hoverBorder: true
  $name: Akzentrahmen bei Hover
- hoverFill: "#1E1E1E"
  $name: Fläche bei Hover
  $description: Hex-Farbe wie bei den Knöpfen oben. Leer lassen, um die Fläche von Windows zu behalten
- cornerRadius: 5
  $name: Ecken bei Hover
  $description: Radius in px bei 100 %
- debugLog: false
  $name: Protokoll
  $description: Schreibt Diagnosezeilen ins Windhawk-Log
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <vssym32.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <map>
#include <vector>

// ---------------------------------------------------------------- settings

struct Settings {
    COLORREF accent = RGB(0xCA, 0x50, 0x10);
    bool arrows = true;
    bool separators = true;
    bool pinsOn = true;
    COLORREF pin = RGB(0x8B, 0x92, 0x9A);
    int pinShift = 4;
    bool hoverBorder = true;
    bool hoverFillOn = true;
    COLORREF hoverFill = RGB(0x1E, 0x1E, 0x1E);
    int radius = 5;
    bool log = false;
};

static Settings g_s;
static std::atomic<bool> g_unloading{false};

#define LOG(...)                 \
    do {                         \
        if (g_s.log)             \
            Wh_Log(__VA_ARGS__); \
    } while (0)

static bool ParseHexColor(PCWSTR s, COLORREF* out) {
    if (!s) {
        return false;
    }
    while (*s == L' ') {
        s++;
    }
    if (*s == L'#') {
        s++;
    }
    unsigned v = 0;
    for (int i = 0; i < 6; i++) {
        wchar_t c = s[i];
        int d;
        if (c >= L'0' && c <= L'9') {
            d = c - L'0';
        } else if (c >= L'a' && c <= L'f') {
            d = c - L'a' + 10;
        } else if (c >= L'A' && c <= L'F') {
            d = c - L'A' + 10;
        } else {
            return false;
        }
        v = v * 16 + d;
    }
    if (s[6] != 0 && s[6] != L' ') {
        return false;
    }
    *out = RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
    return true;
}

static void LoadSettings() {
    Settings s;
    PCWSTR v = Wh_GetStringSetting(L"accentColor");
    ParseHexColor(v, &s.accent);
    Wh_FreeStringSetting(v);
    v = Wh_GetStringSetting(L"pinColor");
    s.pinsOn = ParseHexColor(v, &s.pin);
    Wh_FreeStringSetting(v);
    v = Wh_GetStringSetting(L"hoverFill");
    s.hoverFillOn = ParseHexColor(v, &s.hoverFill);
    Wh_FreeStringSetting(v);
    s.pinShift = std::clamp(Wh_GetIntSetting(L"pinShift"), 0, 16);
    s.arrows = Wh_GetIntSetting(L"arrows") != 0;
    s.separators = Wh_GetIntSetting(L"separators") != 0;
    s.hoverBorder = Wh_GetIntSetting(L"hoverBorder") != 0;
    s.radius = std::clamp(Wh_GetIntSetting(L"cornerRadius"), 0, 16);
    s.log = Wh_GetIntSetting(L"debugLog") != 0;
    g_s = s;
}

// ---------------------------------------------------------------- windows

static bool IsTreeWindow(HWND hWnd) {
    WCHAR cls[32];
    return hWnd && GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) && wcscmp(cls, L"SysTreeView32") == 0;
}

static bool IsNavPaneTree(HWND hWnd) {
    WCHAR cls[32];
    return IsTreeWindow(hWnd) && GetClassNameW(GetParent(hWnd), cls, ARRAYSIZE(cls)) &&
           wcscmp(cls, L"NamespaceTreeControl") == 0;
}

// The tree that is being painted by this thread, set between BeginPaint and EndPaint.
static thread_local HWND t_paintTree;
static thread_local bool t_paintNav;
static thread_local int t_paintDpi;
static std::atomic<int> g_lastDpi{0};

using BeginPaint_t = HDC(WINAPI*)(HWND, LPPAINTSTRUCT);
using EndPaint_t = BOOL(WINAPI*)(HWND, const PAINTSTRUCT*);
static BeginPaint_t BeginPaint_Orig;
static EndPaint_t EndPaint_Orig;

static HDC WINAPI BeginPaint_Hook(HWND hWnd, LPPAINTSTRUCT ps) {
    HDC dc = BeginPaint_Orig(hWnd, ps);
    if (dc && IsTreeWindow(hWnd)) {
        t_paintTree = hWnd;
        t_paintNav = IsNavPaneTree(hWnd);
        t_paintDpi = (int)GetDpiForWindow(hWnd);
        if (t_paintNav && t_paintDpi > 0) {
            g_lastDpi = t_paintDpi;
        }
    }
    return dc;
}

static BOOL WINAPI EndPaint_Hook(HWND hWnd, const PAINTSTRUCT* ps) {
    if (hWnd && hWnd == t_paintTree) {
        t_paintTree = nullptr;
        t_paintNav = false;
        t_paintDpi = 0;
    }
    return EndPaint_Orig(hWnd, ps);
}

static int DpiForDc(HDC hdc) {
    if (t_paintDpi > 0) {
        return t_paintDpi;
    }
    if (HWND w = WindowFromDC(hdc)) {
        int d = (int)GetDpiForWindow(w);
        if (d > 0) {
            return d;
        }
    }
    int d = g_lastDpi;
    return d > 0 ? d : 96;
}

// ---------------------------------------------------------------- drawing helpers

struct Dib {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    DWORD* bits = nullptr;
    int w = 0, h = 0;
};

static bool DibCreate(Dib& d, int w, int h) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    d.dc = CreateCompatibleDC(nullptr);
    if (!d.dc) {
        return false;
    }
    void* bits = nullptr;
    d.bmp = CreateDIBSection(d.dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!d.bmp || !bits) {
        if (d.bmp) {
            DeleteObject(d.bmp);
        }
        DeleteDC(d.dc);
        d = Dib{};
        return false;
    }
    d.old = SelectObject(d.dc, d.bmp);
    d.bits = (DWORD*)bits;
    d.w = w;
    d.h = h;
    memset(d.bits, 0, (size_t)w * h * 4);
    return true;
}

static void DibFree(Dib& d) {
    if (d.dc) {
        SelectObject(d.dc, d.old);
        DeleteDC(d.dc);
    }
    if (d.bmp) {
        DeleteObject(d.bmp);
    }
    d = Dib{};
}

// Blends a premultiplied DIB onto the target, as uxtheme does with its own images.
static bool BlendToDc(HDC hdc, const RECT& rc, const RECT* clip, const Dib& d) {
    int saved = SaveDC(hdc);
    if (clip) {
        IntersectClipRect(hdc, clip->left, clip->top, clip->right, clip->bottom);
    }
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    BOOL ok = GdiAlphaBlend(hdc, rc.left, rc.top, d.w, d.h, d.dc, 0, 0, d.w, d.h, bf);
    RestoreDC(hdc, saved);
    return ok != FALSE;
}

static inline DWORD Premul(COLORREF c, int a) {
    if (a <= 0) {
        return 0;
    }
    if (a > 255) {
        a = 255;
    }
    DWORD r = GetRValue(c) * a / 255, g = GetGValue(c) * a / 255, b = GetBValue(c) * a / 255;
    return ((DWORD)a << 24) | (r << 16) | (g << 8) | b;
}

// Signed distance to a rounded rectangle centred at (cx, cy), half size (hx, hy), radius r.
static inline float RoundRectSd(float px, float py, float cx, float cy, float hx, float hy, float r) {
    float qx = fabsf(px - cx) - (hx - r);
    float qy = fabsf(py - cy) - (hy - r);
    float ox = qx > 0 ? qx : 0, oy = qy > 0 ? qy : 0;
    float outside = sqrtf(ox * ox + oy * oy);
    float inside = qx > qy ? qx : qy;
    if (inside > 0) {
        inside = 0;
    }
    return outside + inside - r;
}

static inline float Clamp01(float v) {
    return v < 0 ? 0 : (v > 1 ? 1 : v);
}

// ---------------------------------------------------------------- uxtheme

static BOOL(WINAPI* IsThemePartDefined_Fn)(HTHEME, int, int);
using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, LPWSTR, int);
static GetThemeClass_t GetThemeClass_Fn;  // exported by ordinal 74 only

using DrawThemeBackground_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, LPCRECT);
using DrawThemeBackgroundEx_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCRECT, const DTBGOPTS*);
static DrawThemeBackground_t DrawThemeBackground_Orig;
static DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Orig;

static thread_local int t_inDraw;

static bool IsTreeTheme(HTHEME th) {
    if (!th) {
        return false;
    }
    if (GetThemeClass_Fn) {
        WCHAR cls[64] = {};
        if (SUCCEEDED(GetThemeClass_Fn(th, cls, ARRAYSIZE(cls)))) {
            cls[ARRAYSIZE(cls) - 1] = 0;
            size_t n = wcslen(cls);
            if (n > 0) {
                return n >= 8 && _wcsicmp(cls + n - 8, L"TreeView") == 0;
            }
        }
    }
    return IsThemePartDefined_Fn && IsThemePartDefined_Fn(th, TVP_TREEITEM, 0) &&
           IsThemePartDefined_Fn(th, TVP_HOTGLYPH, 0) && !IsThemePartDefined_Fn(th, TVP_HOTGLYPH + 1, 0);
}

// Draws the stock image into a transparent DIB.
static bool DrawStock(HTHEME th, int part, int state, Dib& d) {
    RECT r0 = {0, 0, d.w, d.h};
    HRESULT hr = DrawThemeBackground_Orig(th, d.dc, part, state, &r0, nullptr);
    GdiFlush();
    return SUCCEEDED(hr);
}

static std::atomic<int> g_logGlyph{0}, g_logItem{0}, g_logLine{0};

// Expand arrow: the stock arrow in the accent colour, with its own shape and edges.
static bool DrawGlyph(HTHEME th, HDC hdc, int part, int state, const RECT* rc, const RECT* clip) {
    int w = rc->right - rc->left, h = rc->bottom - rc->top;
    if (w <= 0 || h <= 0 || w > 256 || h > 256) {
        return false;
    }
    Dib d;
    if (!DibCreate(d, w, h)) {
        return false;
    }
    bool ok = DrawStock(th, part, state, d);
    if (ok) {
        int n = w * h;
        bool anyAlpha = false;
        for (int i = 0; i < n && !anyAlpha; i++) {
            anyAlpha = (d.bits[i] >> 24) != 0;
        }
        COLORREF c = g_s.accent;
        int painted = 0;
        for (int i = 0; i < n; i++) {
            DWORD p = d.bits[i];
            int a;
            if (anyAlpha) {
                a = (int)(p >> 24);
            } else {
                int r = (p >> 16) & 255, g = (p >> 8) & 255, b = p & 255;
                a = std::max(r, std::max(g, b));
            }
            d.bits[i] = Premul(c, a);
            painted += a > 0;
        }
        ok = painted > 0 && BlendToDc(hdc, *rc, clip, d);
        if (ok && g_logGlyph++ < 3) {
            LOG(L"[Pfeil] Teil %d Zustand %d, %dx%d px, Alpha %d", part, state, w, h, (int)anyAlpha);
        }
    }
    DibFree(d);
    return ok;
}

// Hover: the stock highlight is measured, then drawn again with an accent border.
static bool DrawHotItem(HTHEME th, HDC hdc, int state, const RECT* rc, const RECT* clip) {
    int w = rc->right - rc->left, h = rc->bottom - rc->top;
    if (w <= 4 || h <= 4 || w > 8192 || h > 1024) {
        return false;
    }
    Dib d;
    if (!DibCreate(d, w, h)) {
        return false;
    }
    if (!DrawStock(th, TVP_TREEITEM, state, d)) {
        DibFree(d);
        return false;
    }

    int n = w * h;
    bool anyAlpha = false;
    for (int i = 0; i < n && !anyAlpha; i++) {
        anyAlpha = (d.bits[i] >> 24) != 0;
    }
    auto coverage = [&](DWORD p) {
        if (anyAlpha) {
            return (int)(p >> 24);
        }
        return (p & 0xFFFFFF) ? 255 : 0;
    };

    // Bounds of the stock highlight; faint edges are left out. The highlight can be a light colour
    // with low opacity, so the threshold follows the strongest pixel.
    int maxA = 0;
    for (int i = 0; i < n; i++) {
        maxA = std::max(maxA, coverage(d.bits[i]));
    }
    int threshold = std::max(2, maxA / 3);
    int x0 = w, y0 = h, x1 = -1, y1 = -1;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (coverage(d.bits[y * w + x]) >= threshold) {
                x0 = std::min(x0, x);
                x1 = std::max(x1, x);
                y0 = std::min(y0, y);
                y1 = std::max(y1, y);
            }
        }
    }
    if (x1 < x0 + 2 || y1 < y0 + 2) {
        DibFree(d);
        return false;
    }

    // Fill colour of the stock highlight, taken from its centre.
    DWORD centre = d.bits[((y0 + y1) / 2) * w + (x0 + x1) / 2];
    int fa = anyAlpha ? (int)(centre >> 24) : 255;
    COLORREF fill = RGB(0, 0, 0);
    if (fa > 0) {
        int r = ((centre >> 16) & 255) * 255 / fa, g = ((centre >> 8) & 255) * 255 / fa, b = (centre & 255) * 255 / fa;
        fill = RGB(std::min(r, 255), std::min(g, 255), std::min(b, 255));
    }
    if (g_s.hoverFillOn) {
        fill = g_s.hoverFill;
        fa = 255;
    }

    int dpi = DpiForDc(hdc);
    float bw = (float)std::max(1, dpi / 96);
    float left = (float)x0, top = (float)y0, right = (float)(x1 + 1), bottom = (float)(y1 + 1);
    float cx = (left + right) / 2, cy = (top + bottom) / 2, hx = (right - left) / 2, hy = (bottom - top) / 2;
    float r = g_s.radius * dpi / 96.0f;
    r = std::min(r, std::min(hx, hy));
    float ri = std::max(0.0f, r - bw);
    COLORREF accent = g_s.accent;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            float px = x + 0.5f, py = y + 0.5f;
            float outer = Clamp01(0.5f - RoundRectSd(px, py, cx, cy, hx, hy, r));
            float inner = Clamp01(0.5f - RoundRectSd(px, py, cx, cy, hx - bw, hy - bw, ri));
            float border = outer - inner;
            if (border < 0) {
                border = 0;
            }
            float aBorder = border * 255.0f;
            float aFill = inner * fa;
            int a = (int)(aBorder + aFill + 0.5f);
            if (a <= 0) {
                d.bits[y * w + x] = 0;
                continue;
            }
            float rr = GetRValue(accent) * border + GetRValue(fill) * inner * fa / 255.0f;
            float gg = GetGValue(accent) * border + GetGValue(fill) * inner * fa / 255.0f;
            float bb = GetBValue(accent) * border + GetBValue(fill) * inner * fa / 255.0f;
            DWORD R = (DWORD)std::min(255.0f, rr + 0.5f), G = (DWORD)std::min(255.0f, gg + 0.5f),
                  B = (DWORD)std::min(255.0f, bb + 0.5f);
            d.bits[y * w + x] = ((DWORD)std::min(a, 255) << 24) | (R << 16) | (G << 8) | B;
        }
    }

    bool ok = BlendToDc(hdc, *rc, clip, d);
    if (ok && g_logItem++ < 3) {
        LOG(L"[Hover] Zustand %d, Feld %dx%d, Fläche %d,%d bis %d,%d, Farbe #%02X%02X%02X Alpha %d, dpi %d", state, w, h,
            x0, y0, x1, y1, GetRValue(fill), GetGValue(fill), GetBValue(fill), fa, dpi);
    }
    DibFree(d);
    return ok;
}

static bool TryHandle(HTHEME th, HDC hdc, int part, int state, LPCRECT rc, LPCRECT clip) {
    if (t_inDraw || g_unloading || !rc || !hdc) {
        return false;
    }
    bool glyph = (part == TVP_GLYPH || part == TVP_HOTGLYPH) && g_s.arrows;
    bool item = part == TVP_TREEITEM && (state == TREIS_HOT || state == TREIS_HOTSELECTED) && g_s.hoverBorder;
    if (!glyph && !item) {
        return false;
    }
    if (t_paintTree && !t_paintNav) {
        return false;  // another tree view, not the navigation pane
    }
    if (!IsTreeTheme(th)) {
        return false;
    }
    t_inDraw++;
    bool ok = glyph ? DrawGlyph(th, hdc, part, state, rc, clip) : DrawHotItem(th, hdc, state, rc, clip);
    t_inDraw--;
    return ok;
}

static HRESULT WINAPI DrawThemeBackground_Hook(HTHEME th, HDC hdc, int part, int state, LPCRECT rc, LPCRECT clip) {
    if (TryHandle(th, hdc, part, state, rc, clip)) {
        return S_OK;
    }
    return DrawThemeBackground_Orig(th, hdc, part, state, rc, clip);
}

static HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME th, HDC hdc, int part, int state, LPCRECT rc,
                                                 const DTBGOPTS* opts) {
    DWORD flags = opts ? opts->dwFlags : 0;
    if (!(flags & ~(DWORD)DTBG_CLIPRECT)) {
        LPCRECT clip = (flags & DTBG_CLIPRECT) ? &opts->rcClip : nullptr;
        if (TryHandle(th, hdc, part, state, rc, clip)) {
            return S_OK;
        }
    }
    return DrawThemeBackgroundEx_Orig(th, hdc, part, state, rc, opts);
}

// ---------------------------------------------------------------- separators

// CNscTree::DrawDivider draws the line between two groups with Polyline.
static void(WINAPI* DrawDivider_Orig)(void* pThis, HDC hdc, HTREEITEM item);
static thread_local bool t_drawingDivider;

static void WINAPI DrawDivider_Hook(void* pThis, HDC hdc, HTREEITEM item) {
    t_drawingDivider = true;
    DrawDivider_Orig(pThis, hdc, item);
    t_drawingDivider = false;
}

using Polyline_t = BOOL(WINAPI*)(HDC, const POINT*, int);
static Polyline_t Polyline_Orig;

static BOOL WINAPI Polyline_Hook(HDC hdc, const POINT* pts, int count) {
    if (!t_drawingDivider || !g_s.separators || g_unloading) {
        return Polyline_Orig(hdc, pts, count);
    }
    COLORREF accent = g_s.accent;
    HGDIOBJ cur = GetCurrentObject(hdc, OBJ_PEN);
    if (cur == GetStockObject(DC_PEN)) {
        COLORREF old = SetDCPenColor(hdc, accent);
        BOOL r = Polyline_Orig(hdc, pts, count);
        SetDCPenColor(hdc, old);
        return r;
    }
    int width = 1;
    int size = cur ? GetObjectW(cur, 0, nullptr) : 0;
    if (size == (int)sizeof(LOGPEN)) {
        LOGPEN lp{};
        if (GetObjectW(cur, sizeof(lp), &lp)) {
            width = std::max(1, (int)lp.lopnWidth.x);
        }
    } else if (size >= (int)offsetof(EXTLOGPEN, elpNumEntries) && size < 4096) {
        std::vector<BYTE> buf(size);
        if (GetObjectW(cur, size, buf.data())) {
            EXTLOGPEN* elp = (EXTLOGPEN*)buf.data();
            if ((elp->elpPenStyle & PS_TYPE_MASK) == PS_GEOMETRIC) {
                width = std::max(1, (int)elp->elpWidth);
            }
        }
    }
    HPEN pen = CreatePen(PS_SOLID, width, accent);
    if (!pen) {
        return Polyline_Orig(hdc, pts, count);
    }
    HGDIOBJ old = SelectObject(hdc, pen);
    BOOL r = Polyline_Orig(hdc, pts, count);
    SelectObject(hdc, old);
    DeleteObject(pen);
    if (g_logLine++ < 3) {
        LOG(L"[Trennlinie] %d Punkte, Breite %d", count, width);
    }
    return r;
}

// ---------------------------------------------------------------- pins

// A pin is the state image of a tree item. The tree gets a copy of its state image list with
// recoloured images. File Explorer keeps owning its own list and gets it back when it asks for it.
struct StateImages {
    HIMAGELIST original;
    HIMAGELIST adjusted;
};

static SRWLOCK g_imagesLock = SRWLOCK_INIT;
static std::map<HWND, StateImages> g_images;

using SendMessageW_t = LRESULT(WINAPI*)(HWND, UINT, WPARAM, LPARAM);
static SendMessageW_t SendMessageW_Orig;

static LRESULT SendRaw(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    return SendMessageW_Orig ? SendMessageW_Orig(hWnd, msg, wParam, lParam) : SendMessageW(hWnd, msg, wParam, lParam);
}

// shift: px at 100% (16 px images) the image moves to the left inside its cell, limited by its
// transparent margin so nothing is cut off.
static HICON CreateTintedIcon(HICON icon, COLORREF color, int shift) {
    ICONINFO info{};
    if (!GetIconInfo(icon, &info)) {
        return nullptr;
    }
    HICON result = nullptr;
    BITMAP bm{};
    if (info.hbmColor && GetObjectW(info.hbmColor, sizeof(bm), &bm) && bm.bmWidth > 0 && bm.bmHeight > 0 &&
        bm.bmWidth <= 256 && bm.bmHeight <= 256) {
        int width = bm.bmWidth, height = bm.bmHeight;
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = width;
        bi.bmiHeader.biHeight = -height;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        std::vector<DWORD> pixels(width * height), mask(width * height);
        HDC dc = GetDC(nullptr);
        BITMAPINFO biColor = bi, biMask = bi;
        bool hasColor = GetDIBits(dc, info.hbmColor, 0, height, pixels.data(), &biColor, DIB_RGB_COLORS) == height;
        bool hasMask =
            info.hbmMask && GetDIBits(dc, info.hbmMask, 0, height, mask.data(), &biMask, DIB_RGB_COLORS) == height;
        void* bits = nullptr;
        HBITMAP newColor = hasColor ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
        ReleaseDC(nullptr, dc);

        if (newColor && bits) {
            bool hasAlpha = false;
            for (DWORD p : pixels) {
                if (p >> 24) {
                    hasAlpha = true;
                    break;
                }
            }
            DWORD rgb = ((DWORD)GetRValue(color) << 16) | ((DWORD)GetGValue(color) << 8) | GetBValue(color);
            auto alphaAt = [&](int x, int y) {
                DWORD p = pixels[y * width + x];
                return hasAlpha ? (int)(p >> 24) : (hasMask && (mask[y * width + x] & 0xFFFFFF) ? 0 : 255);
            };
            int leftMargin = width;
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    if (alphaAt(x, y) > 0) {
                        leftMargin = std::min(leftMargin, x);
                        break;
                    }
                }
            }
            int dx = std::min((shift * width + 8) / 16, leftMargin == width ? 0 : leftMargin);
            static std::atomic<int> logged{0};
            if (logged++ < 2) {
                LOG(L"[Pins] Bild %dx%d, Rand links %d, verschoben um %d", width, height, leftMargin, dx);
            }
            int maskStride = ((width + 15) / 16) * 2;
            std::vector<BYTE> newMask(maskStride * height, 0);
            DWORD* out = (DWORD*)bits;
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    int sx = x + dx;
                    int alpha = sx < width ? alphaAt(sx, y) : 0;
                    if (alpha <= 0) {
                        out[y * width + x] = 0;
                        newMask[y * maskStride + x / 8] |= (BYTE)(0x80 >> (x % 8));
                    } else {
                        out[y * width + x] = ((DWORD)alpha << 24) | rgb;
                    }
                }
            }
            HBITMAP maskBmp = CreateBitmap(width, height, 1, 1, newMask.data());
            if (maskBmp) {
                ICONINFO ni{};
                ni.fIcon = TRUE;
                ni.hbmMask = maskBmp;
                ni.hbmColor = newColor;
                result = CreateIconIndirect(&ni);
                DeleteObject(maskBmp);
            }
        }
        if (newColor) {
            DeleteObject(newColor);
        }
    }
    if (info.hbmColor) {
        DeleteObject(info.hbmColor);
    }
    if (info.hbmMask) {
        DeleteObject(info.hbmMask);
    }
    return result;
}

static HIMAGELIST CreateTintedImageList(HIMAGELIST source, COLORREF color) {
    HIMAGELIST copy = ImageList_Duplicate(source);
    if (!copy) {
        return nullptr;
    }
    int count = ImageList_GetImageCount(copy);
    for (int i = 0; i < count; i++) {
        HICON icon = ImageList_GetIcon(source, i, ILD_TRANSPARENT);
        if (!icon) {
            continue;
        }
        if (HICON tinted = CreateTintedIcon(icon, color, g_s.pinShift)) {
            ImageList_ReplaceIcon(copy, i, tinted);
            DestroyIcon(tinted);
        }
        DestroyIcon(icon);
    }
    LOG(L"[Pins] %d Bilder umgefärbt", count);
    return copy;
}

static bool PinsWanted() {
    return !g_unloading && g_s.pinsOn;
}

// Replaces the state image list of a tree with a recoloured copy, or gives back the original.
static void ApplyPins(HWND tree, bool apply) {
    StateImages previous{};
    AcquireSRWLockExclusive(&g_imagesLock);
    if (auto it = g_images.find(tree); it != g_images.end()) {
        previous = it->second;
        g_images.erase(it);
    }
    ReleaseSRWLockExclusive(&g_imagesLock);

    HIMAGELIST current = (HIMAGELIST)SendRaw(tree, TVM_GETIMAGELIST, TVSIL_STATE, 0);
    if (previous.adjusted) {
        if (current == previous.adjusted) {
            SendRaw(tree, TVM_SETIMAGELIST, TVSIL_STATE, (LPARAM)previous.original);
            current = previous.original;
        }
        ImageList_Destroy(previous.adjusted);
    }

    if (apply && PinsWanted() && current) {
        if (HIMAGELIST adjusted = CreateTintedImageList(current, g_s.pin)) {
            SendRaw(tree, TVM_SETIMAGELIST, TVSIL_STATE, (LPARAM)adjusted);
            AcquireSRWLockExclusive(&g_imagesLock);
            g_images[tree] = StateImages{current, adjusted};
            ReleaseSRWLockExclusive(&g_imagesLock);
        }
    }
}

static LRESULT StateImageListMessage(HWND hWnd, UINT msg, LPARAM lParam) {
    if (msg == TVM_GETIMAGELIST) {
        LRESULT result = SendMessageW_Orig(hWnd, msg, TVSIL_STATE, lParam);
        AcquireSRWLockExclusive(&g_imagesLock);
        if (auto it = g_images.find(hWnd); it != g_images.end() && (HIMAGELIST)result == it->second.adjusted) {
            result = (LRESULT)it->second.original;
        }
        ReleaseSRWLockExclusive(&g_imagesLock);
        return result;
    }

    HIMAGELIST newList = (HIMAGELIST)lParam;
    HIMAGELIST adjusted = newList && PinsWanted() ? CreateTintedImageList(newList, g_s.pin) : nullptr;
    LRESULT result = SendMessageW_Orig(hWnd, msg, TVSIL_STATE, (LPARAM)(adjusted ? adjusted : newList));

    StateImages previous{};
    AcquireSRWLockExclusive(&g_imagesLock);
    if (auto it = g_images.find(hWnd); it != g_images.end()) {
        previous = it->second;
        g_images.erase(it);
    }
    if (adjusted) {
        // Copies of trees that are gone; nothing else destroys them.
        std::erase_if(g_images, [](const auto& entry) {
            if (IsWindow(entry.first)) {
                return false;
            }
            ImageList_Destroy(entry.second.adjusted);
            return true;
        });
        g_images[hWnd] = StateImages{newList, adjusted};
    }
    ReleaseSRWLockExclusive(&g_imagesLock);

    if (previous.adjusted) {
        if ((HIMAGELIST)result == previous.adjusted) {
            result = (LRESULT)previous.original;
        }
        ImageList_Destroy(previous.adjusted);
    }
    return result;
}

static LRESULT WINAPI SendMessageW_Hook(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if ((msg == TVM_SETIMAGELIST || msg == TVM_GETIMAGELIST) && wParam == TVSIL_STATE && IsNavPaneTree(hWnd)) {
        return StateImageListMessage(hWnd, msg, lParam);
    }
    return SendMessageW_Orig(hWnd, msg, wParam, lParam);
}

static void FreeStateImages() {
    std::map<HWND, StateImages> images;
    AcquireSRWLockExclusive(&g_imagesLock);
    images.swap(g_images);
    ReleaseSRWLockExclusive(&g_imagesLock);
    for (const auto& [tree, entry] : images) {
        DWORD pid = 0;
        bool own = IsWindow(tree) && GetWindowThreadProcessId(tree, &pid) && pid == GetCurrentProcessId() &&
                   IsNavPaneTree(tree);
        if (!own || (HIMAGELIST)SendRaw(tree, TVM_GETIMAGELIST, TVSIL_STATE, 0) != entry.adjusted) {
            ImageList_Destroy(entry.adjusted);
        }
    }
}

// ---------------------------------------------------------------- open windows

static BOOL CALLBACK CollectTreesChild(HWND hWnd, LPARAM lParam) {
    if (IsNavPaneTree(hWnd)) {
        ((std::vector<HWND>*)lParam)->push_back(hWnd);
    }
    return TRUE;
}

static BOOL CALLBACK CollectTreesTop(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) {
        EnumChildWindows(hWnd, CollectTreesChild, lParam);
    }
    return TRUE;
}

static void ApplyToOpenWindows(bool apply) {
    std::vector<HWND> trees;
    EnumWindows(CollectTreesTop, (LPARAM)&trees);
    for (HWND tree : trees) {
        ApplyPins(tree, apply);
        InvalidateRect(tree, nullptr, TRUE);
    }
    LOG(L"[Fenster] %d Seitenleisten %s", (int)trees.size(), apply ? L"angepasst" : L"zurückgesetzt");
}

// ---------------------------------------------------------------- setup

static HMODULE g_explorerFrame;

static bool SetupHooks() {
    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (!uxtheme) {
        uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    HMODULE gdi32 = GetModuleHandleW(L"gdi32.dll");
    if (!uxtheme || !user32 || !gdi32) {
        Wh_Log(L"Module fehlen");
        return false;
    }

    IsThemePartDefined_Fn = (decltype(IsThemePartDefined_Fn))GetProcAddress(uxtheme, "IsThemePartDefined");
    GetThemeClass_Fn = (GetThemeClass_t)GetProcAddress(uxtheme, MAKEINTRESOURCEA(74));
    auto dtb = (DrawThemeBackground_t)GetProcAddress(uxtheme, "DrawThemeBackground");
    auto dtbEx = (DrawThemeBackgroundEx_t)GetProcAddress(uxtheme, "DrawThemeBackgroundEx");
    auto beginPaint = (BeginPaint_t)GetProcAddress(user32, "BeginPaint");
    auto endPaint = (EndPaint_t)GetProcAddress(user32, "EndPaint");
    auto sendMessageW = (SendMessageW_t)GetProcAddress(user32, "SendMessageW");
    auto polyline = (Polyline_t)GetProcAddress(gdi32, "Polyline");
    if (!dtb || !dtbEx || !beginPaint || !endPaint || !sendMessageW || !polyline) {
        Wh_Log(L"Funktionen fehlen");
        return false;
    }

    WindhawkUtils::SetFunctionHook(dtb, DrawThemeBackground_Hook, &DrawThemeBackground_Orig);
    WindhawkUtils::SetFunctionHook(dtbEx, DrawThemeBackgroundEx_Hook, &DrawThemeBackgroundEx_Orig);
    WindhawkUtils::SetFunctionHook(beginPaint, BeginPaint_Hook, &BeginPaint_Orig);
    WindhawkUtils::SetFunctionHook(endPaint, EndPaint_Hook, &EndPaint_Orig);
    WindhawkUtils::SetFunctionHook(sendMessageW, SendMessageW_Hook, &SendMessageW_Orig);
    WindhawkUtils::SetFunctionHook(polyline, Polyline_Hook, &Polyline_Orig);

    // Separators: optional, needs the symbols of explorerframe.dll.
    g_explorerFrame = LoadLibraryExW(L"explorerframe.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_explorerFrame) {
        WindhawkUtils::SYMBOL_HOOK hooks[] = {
            {
                {LR"(private: void __cdecl CNscTree::DrawDivider(struct HDC__ *,struct _TREEITEM *))"},
                &DrawDivider_Orig,
                DrawDivider_Hook,
                false,
            },
        };
        if (WindhawkUtils::HookSymbols(g_explorerFrame, hooks, ARRAYSIZE(hooks))) {
            LOG(L"Trennlinien: Symbol gefunden");
        } else {
            Wh_Log(L"Trennlinien: Symbol CNscTree::DrawDivider nicht gefunden, sie bleiben grau");
        }
    } else {
        Wh_Log(L"explorerframe.dll nicht geladen");
    }
    return true;
}

BOOL Wh_ModInit() {
    LoadSettings();
    LOG(L"Start");
    return SetupHooks() ? TRUE : FALSE;
}

void Wh_ModAfterInit() {
    ApplyToOpenWindows(true);
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    ApplyToOpenWindows(false);
    FreeStateImages();
}

void Wh_ModUninit() {
    if (g_explorerFrame) {
        FreeLibrary(g_explorerFrame);
        g_explorerFrame = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    ApplyToOpenWindows(false);
    LoadSettings();
    ApplyToOpenWindows(true);
}
