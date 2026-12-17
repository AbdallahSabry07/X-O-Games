// =============================================================================
// Theme.h  -  the look of the whole app (dark navy + orange "arcade" style)
// -----------------------------------------------------------------------------
// WHAT CHANGED (quality + resizing)
//   1. ANTI-ALIASING: rounded shapes and the gradient are now drawn with GDI+
//      (smooth edges) instead of plain GDI RoundRect (jagged edges).
//   2. NO FLICKER / NO BLUR: every owner-drawn control is painted off-screen and copied once.
//      Text uses ANTIALIASED_QUALITY (grey-scale smoothing) instead of ClearType colour fringes.
//   3. RESIZABLE: nothing is a fixed pixel number any more. All sizes are DESIGN units
//      (the old pixel values) multiplied by a scale factor:  theme::S(units).
//      The main window recomputes the scale on every resize (theme::set_scale).
//   4. The real cause of the blur on many screens is DPI scaling: the main window now opts in to
//      DPI awareness (see GUI_Main.cpp), so Windows stops stretching a low-res bitmap.
//
// Everything visual lives here so the game code never touches colours or fonts:
//   * colours and layout metrics (the frame, the panel, where things sit)
//   * theme::font(px)         pixel font if available, otherwise Consolas
//   * theme::button(...)      creates an OWNER-DRAWN button (we paint it ourselves)
//   * theme::status_label(..) creates an owner-drawn status line
//   * theme::draw_item(...)   paints those controls (called from WM_DRAWITEM in GUI_Main.cpp)
//   * theme::paint_window(..) paints the background: orange frame, gradient banner, dark panel
//
// PIXEL FONT (optional): put Silkscreen-Regular.ttf next to the .exe (or in the project folder).
// If it is not found, Consolas is used.
// Project setup: GDI+ is linked automatically by the #pragma below (Visual Studio / MSVC).
// =============================================================================
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <map>
#include <string>

// gdiplus.h uses unqualified min/max; with NOMINMAX they must come from std.
using std::min;
using std::max;
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

namespace theme {

    // ---- font settings ----------------------------------------------------------
    constexpr const char* PIXEL_FONT_FILE = "Silkscreen-Regular.ttf";
    constexpr const char* PIXEL_FONT_FACE = "Silkscreen";

    // ---- colours ----------------------------------------------------------------
    const COLORREF NAVY = RGB(0, 38, 61);        // window background
    const COLORREF PANEL = RGB(21, 23, 56);       // dark panel and button background
    const COLORREF ORANGE = RGB(255, 116, 31);     // frame, text, borders
    const COLORREF ORANGE_A = RGB(255, 128, 76);     // banner gradient: left colour
    const COLORREF ORANGE_B = RGB(255, 205, 130);    // banner gradient: right colour
    const COLORREF BROWN = RGB(100, 70, 50);      // panel border, disabled border
    const COLORREF DIM = RGB(150, 90, 50);      // disabled text
    const COLORREF WHITE = RGB(255, 255, 255);
    const COLORREF HILITE = RGB(255, 220, 190);    // highlighted / pressed cell
    const COLORREF BLACK = RGB(0, 0, 0);

    // ---- scale ------------------------------------------------------------------
    // 1.0 = the original design size. The main window sets this on every resize.
    inline double& scale_ref() { static double k = 1.0; return k; }
    inline void   set_scale(double k) { scale_ref() = std::min(6.0, std::max(0.3, k)); }
    inline double scale() { return scale_ref(); }
    inline int    S(int units) { return (int)std::lround(units * scale()); }   // design units -> pixels

    // ---- layout in DESIGN units (what the old pixel constants were) -------------------
    constexpr int UI_W = 540;                              // design width of the menu
    constexpr int D_OUTER = 24;                            // margin around the orange frame
    constexpr int D_BAR = 20;                              // thickness of the orange frame
    constexpr int D_GAPIN = 10;                            // navy gap between the frame and the panel
    constexpr int D_PANEL_L = D_OUTER + D_BAR + D_GAPIN;   // 54
    constexpr int D_CONTENT_L = D_PANEL_L + 14;            // 68
    constexpr int D_HUB_BANNER_H = 126;
    constexpr int D_HUB_PANEL_T = D_OUTER + D_HUB_BANNER_H + 22;
    constexpr int D_GAME_BAR_H = 24;
    constexpr int D_GAME_PANEL_T = D_OUTER + D_GAME_BAR_H + 12;
    constexpr int D_BACK_Y = D_GAME_PANEL_T + 16;
    constexpr int D_BACK_W = 110;
    constexpr int D_BACK_H = 34;
    constexpr int D_GAME_TITLE_Y = D_GAME_PANEL_T + 58;
    constexpr int D_GAME_BOARD_TOP = D_GAME_PANEL_T + 116;

    // ---- the same values in real PIXELS for the current scale --------------------------
    inline int outer() { return S(D_OUTER); }
    inline int bar() { return S(D_BAR); }
    inline int panel_l() { return S(D_PANEL_L); }
    inline int content_l() { return S(D_CONTENT_L); }
    inline int hub_banner_h() { return S(D_HUB_BANNER_H); }
    inline int hub_panel_t() { return S(D_HUB_PANEL_T); }
    inline int game_bar_h() { return S(D_GAME_BAR_H); }
    inline int game_panel_t() { return S(D_GAME_PANEL_T); }
    inline int back_y() { return S(D_BACK_Y); }
    inline int back_w() { return S(D_BACK_W); }
    inline int back_h() { return S(D_BACK_H); }
    inline int game_title_y() { return S(D_GAME_TITLE_Y); }
    inline int game_board_top() { return S(D_GAME_BOARD_TOP); }
    inline int line() { return std::max(2, S(2)); }   // white grid line / border width

    enum class Kind : LONG_PTR { Button = 1, Cell = 2, Pick = 3, Status = 4 };

    // ---- small helpers ----------------------------------------------------------
    inline std::string up(std::string s) {
        for (char& c : s) c = (char)std::toupper((unsigned char)c);
        return s;
    }

    inline void fill(HDC dc, const RECT& r, COLORREF c) {
        SetDCBrushColor(dc, c);
        FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
    }

    // Off-screen drawing: draw into buf.dc (origin 0,0), and the destructor copies it to the
    // real DC in ONE step. This removes flicker.
    class Buffer {
    public:
        HDC dc = nullptr;
        Buffer(HDC target, const RECT& area) : tgt(target), a(area) {
            w = std::max(1, (int)(a.right - a.left));
            h = std::max(1, (int)(a.bottom - a.top));
            dc = CreateCompatibleDC(target);
            bmp = CreateCompatibleBitmap(target, w, h);
            old = SelectObject(dc, bmp);
        }
        ~Buffer() {
            BitBlt(tgt, a.left, a.top, w, h, dc, 0, 0, SRCCOPY);
            SelectObject(dc, old);
            DeleteObject(bmp);
            DeleteDC(dc);
        }
        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;
    private:
        HDC tgt; RECT a; int w = 1, h = 1; HBITMAP bmp = nullptr; HGDIOBJ old = nullptr;
    };

    // ---- anti-aliased shapes (GDI+) ---------------------------------------------------
    inline Gdiplus::Color gcol(COLORREF c) { return Gdiplus::Color(255, GetRValue(c), GetGValue(c), GetBValue(c)); }

    // Rounded-rectangle outline as a path. d = corner DIAMETER (same meaning as GDI RoundRect).
    inline void rr_path(Gdiplus::GraphicsPath& p, float x, float y, float w, float h, float d) {
        d = std::min(d, std::min(w, h));
        if (d <= 0.5f) { p.AddRectangle(Gdiplus::RectF(x, y, w, h)); return; }
        p.AddArc(x, y, d, d, 180.f, 90.f);
        p.AddArc(x + w - d, y, d, d, 270.f, 90.f);
        p.AddArc(x + w - d, y + h - d, d, d, 0.f, 90.f);
        p.AddArc(x, y + h - d, d, d, 90.f, 90.f);
        p.CloseFigure();
    }

    // Smooth rounded rectangle with a fill and an (inside) border of width bw (0 = no border).
    inline void round_rect(HDC dc, const RECT& r, int radius, COLORREF fillc, COLORREF border, int bw) {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        const float x = (float)r.left, y = (float)r.top;
        const float w = (float)(r.right - r.left), h = (float)(r.bottom - r.top);
        {
            Gdiplus::GraphicsPath p;
            rr_path(p, x, y, w, h, (float)radius);
            Gdiplus::SolidBrush br(gcol(fillc));
            g.FillPath(&br, &p);
        }
        if (bw > 0) {
            const float hb = bw / 2.0f;
            Gdiplus::GraphicsPath p;
            rr_path(p, x + hb, y + hb, w - bw, h - bw, std::max(0.f, (float)radius - bw));
            Gdiplus::Pen pen(gcol(border), (float)bw);
            g.DrawPath(&pen, &p);
        }
    }

    // White (or any colour) diamond outline centred at (cx, cy); `half` = distance from the
    // centre to each tip. Used behind the Diamond board.
    inline void diamond_outline(HDC dc, int cx, int cy, int half, int width, COLORREF c) {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::PointF pts[4] = {
            { (float)cx, (float)(cy - half) },{ (float)(cx + half), (float)cy },
            { (float)cx, (float)(cy + half) },{ (float)(cx - half), (float)cy } };
        Gdiplus::Pen pen(gcol(c), (float)width);
        pen.SetLineJoin(Gdiplus::LineJoinRound);
        g.DrawPolygon(&pen, pts, 4);
    }

    // Rounded rectangle filled with a smooth diagonal gradient (the banner / top bar).
    inline void gradient_round_rect(HDC dc, const RECT& r, int radius, COLORREF a, COLORREF b) {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        Gdiplus::GraphicsPath p;
        rr_path(p, (float)r.left, (float)r.top, (float)(r.right - r.left), (float)(r.bottom - r.top), (float)radius);
        Gdiplus::LinearGradientBrush br(Gdiplus::PointF((float)r.left, (float)r.top),
            Gdiplus::PointF((float)std::max(r.right, r.left + 1), (float)r.bottom), gcol(a), gcol(b));
        g.FillPath(&br, &p);
    }

    // ---- fonts ------------------------------------------------------------------
    // The family actually used: the pixel font if Windows knows it, otherwise Consolas.
    inline const std::string& face() {
        static const std::string f = [] {
            AddFontResourceExA(PIXEL_FONT_FILE, FR_PRIVATE, nullptr);   // harmless if the file is missing
            HDC dc = GetDC(nullptr);
            HFONT h = CreateFontA(-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, PIXEL_FONT_FACE);
            HGDIOBJ old = SelectObject(dc, h);
            char name[64] = { 0 };
            GetTextFaceA(dc, 64, name);                                  // what Windows really gave us
            SelectObject(dc, old);
            DeleteObject(h);
            ReleaseDC(nullptr, dc);
            return (_stricmp(name, PIXEL_FONT_FACE) == 0) ? std::string(PIXEL_FONT_FACE) : std::string("Consolas");
            }();
        return f;
    }

    inline std::map<int, HFONT>& font_cache() { static std::map<int, HFONT> m; return m; }

    inline HFONT font(int px) {
        px = std::max(6, px);
        auto& m = font_cache();
        auto it = m.find(px);
        if (it != m.end()) return it->second;
        bool pixel = (face() == PIXEL_FONT_FACE);
        HFONT h = CreateFontA(-px, 0, 0, 0, pixel ? FW_NORMAL : FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY,                                  // smooth grey-scale text (no ClearType fringes)
            DEFAULT_PITCH | FF_SWISS, face().c_str());
        m[px] = h;
        return h;
    }

    inline void release_fonts() {
        for (auto& kv : font_cache()) DeleteObject(kv.second);
        font_cache().clear();
    }

    // Draws text in a rectangle. wrap = allow several lines (centred vertically by hand).
    inline void text_out(HDC dc, RECT r, const std::string& t, int px, COLORREF c, UINT flags, bool wrap = false) {
        HGDIOBJ of = SelectObject(dc, font(px));
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, c);
        if (wrap) {
            RECT calc = r;
            DrawTextA(dc, t.c_str(), -1, &calc, flags | DT_CALCRECT | DT_WORDBREAK);
            int h = calc.bottom - calc.top;
            int free_h = (r.bottom - r.top) - h;
            if (free_h > 0) r.top += free_h / 2;
            DrawTextA(dc, t.c_str(), -1, &r, flags | DT_WORDBREAK);
        }
        else {
            DrawTextA(dc, t.c_str(), -1, &r, flags | DT_SINGLELINE | DT_VCENTER);
        }
        SelectObject(dc, of);
    }

    // ---- creating controls --------------------------------------------------------
    // The position/size given here is only a starting point: the screens place every control
    // properly in their layout code (on_resize), so 0,0,10,10 is fine.
    inline HWND make_control(HWND parent, const char* cls, const char* text, DWORD style,
        int x, int y, int w, int h, int id, Kind k)
    {
        HWND hw = CreateWindowA(cls, text, WS_VISIBLE | WS_CHILD | style, x, y, w, h,
            parent, (HMENU)(INT_PTR)id, nullptr, nullptr);
        SetWindowLongPtrA(hw, GWLP_USERDATA, (LONG_PTR)k);   // remember what it is, for draw_item
        return hw;
    }

    inline HWND button(HWND parent, const char* text, int x, int y, int w, int h, int id, Kind k = Kind::Button) {
        return make_control(parent, "BUTTON", text, BS_OWNERDRAW, x, y, w, h, id, k);
    }

    inline HWND status_label(HWND parent, int x, int y, int w, int h) {
        return make_control(parent, "STATIC", "", SS_OWNERDRAW, x, y, w, h, 0, Kind::Status);
    }

    // ---- painting an owner-drawn control (call from WM_DRAWITEM) ------------------------
    inline void draw_item(const DRAWITEMSTRUCT* d) {
        const Kind k = (Kind)GetWindowLongPtrA(d->hwndItem, GWLP_USERDATA);
        char buf[256] = { 0 };
        GetWindowTextA(d->hwndItem, buf, (int)sizeof(buf));
        std::string text = buf;

        const int w = std::max(1, (int)(d->rcItem.right - d->rcItem.left));
        const int h = std::max(1, (int)(d->rcItem.bottom - d->rcItem.top));
        const bool pressed = (d->itemState & ODS_SELECTED) != 0;
        const bool disabled = (d->itemState & ODS_DISABLED) != 0;

        Buffer b(d->hDC, d->rcItem);          // everything below is drawn off-screen
        HDC dc = b.dc;
        const RECT r = { 0, 0, w, h };

        // "[X]" = highlighted: draw "X" on a highlighted background (4x4 selection, chosen picker button)
        bool hi = false;
        if (text.size() >= 3 && text.front() == '[' && text.back() == ']') {
            text = text.substr(1, text.size() - 2);
            hi = true;
        }

        switch (k) {
        case Kind::Cell: {                       // dark square, white grid lines, white rounded tile
            fill(dc, r, PANEL);
            const int L = line();                // grid line width (neighbours overlap by exactly this)
            RECT t = { r.left, r.top, r.right, r.top + L };       fill(dc, t, WHITE);
            RECT bt = { r.left, r.bottom - L, r.right, r.bottom }; fill(dc, bt, WHITE);
            RECT l = { r.left, r.top, r.left + L, r.bottom };     fill(dc, l, WHITE);
            RECT rt = { r.right - L, r.top, r.right, r.bottom };  fill(dc, rt, WHITE);
            int s = std::min(w, h);
            int inset = std::max(4, s * 10 / 100);
            RECT in = { r.left + inset, r.top + inset, r.right - inset, r.bottom - inset };
            COLORREF bg = (hi || pressed) ? HILITE : WHITE;
            round_rect(dc, in, inset * 2, bg, bg, 0);
            if (!text.empty()) {
                COLORREF fg = (text == "X") ? ORANGE : (text == "?") ? RGB(140, 140, 160) : PANEL;
                text_out(dc, in, text, s * 45 / 100, fg, DT_CENTER);
            }
            break;
        }
        case Kind::Pick: {                       // small picker button (S/U, A-Z, 1-9)
            fill(dc, r, PANEL);
            bool on = hi || pressed;
            COLORREF edge = disabled ? BROWN : ORANGE;
            round_rect(dc, r, S(10), on ? ORANGE : PANEL, edge, line());
            COLORREF fg = on ? PANEL : (disabled ? DIM : ORANGE);
            text_out(dc, r, up(text), std::min(S(15), h * 55 / 100), fg, DT_CENTER);
            break;
        }
        case Kind::Status: {                     // the status line under the board
            fill(dc, r, PANEL);
            text_out(dc, r, up(text), S(12), ORANGE, DT_CENTER, true);
            break;
        }
        case Kind::Button:
        default: {                               // BACK / START / EXIT / player buttons
            fill(dc, r, PANEL);
            bool on = pressed;
            round_rect(dc, r, S(12), on ? ORANGE : PANEL, ORANGE, line());
            text_out(dc, r, up(text), S(13), on ? PANEL : ORANGE, DT_CENTER);
            break;
        }
        }
    }

    // ---- painting the window background (call from WM_PAINT) ----------------------------
    // game = false: the menu ("TIC-TAC-TOE GAME HUB" banner). game = true: a game screen
    // (thin gradient bar on top and the game's name above the board).
    // Everything stretches with the window; thicknesses and text scale with theme::scale().
    inline void paint_window(HDC hdc, const RECT& rc, bool game, const std::string& title) {
        const int W = rc.right - rc.left, H = rc.bottom - rc.top;
        Buffer buf(hdc, rc);                                    // draw off-screen, then copy: no flicker
        HDC dc = buf.dc;

        RECT all = { 0, 0, W, H };
        fill(dc, all, NAVY);

        const int out = outer(), bw = bar();
        const int bannerB = game ? out + game_bar_h() : out + hub_banner_h();   // bottom of the banner

        // orange frame: a big rounded orange rectangle with a navy hole under the banner
        RECT frame = { out, out, W - out, H - out };
        round_rect(dc, frame, S(24), ORANGE, ORANGE, 0);
        RECT hole = { out + bw, bannerB, W - out - bw, H - out - bw };
        fill(dc, hole, NAVY);

        // smooth gradient banner with rounded corners
        RECT ban = { out, out, W - out, bannerB };
        gradient_round_rect(dc, ban, S(20), ORANGE_A, ORANGE_B);

        // dark panel with a brown border
        RECT panel = { panel_l(), game ? game_panel_t() : hub_panel_t(), W - panel_l(), H - panel_l() };
        round_rect(dc, panel, S(20), PANEL, BROWN, std::max(2, S(3)));

        if (!game) {
            // "TIC-TAC-TOE / GAME HUB": black letters with an orange outline
            const char* lines[2] = { "TIC-TAC-TOE", "GAME HUB" };
            const int o = std::max(1, S(2));
            for (int i = 0; i < 2; ++i) {
                RECT t = { out, out + S(14) + i * S(52), W - out, out + S(62) + i * S(52) };
                const int off[8][2] = { { -o,-o },{ o,-o },{ -o,o },{ o,o },{ 0,-o },{ 0,o },{ -o,0 },{ o,0 } };
                for (auto& d : off) { RECT s = t; OffsetRect(&s, d[0], d[1]); text_out(dc, s, lines[i], S(28), ORANGE, DT_CENTER); }
                text_out(dc, t, lines[i], S(28), BLACK, DT_CENTER);
            }
        }
        else {
            RECT t = { content_l(), game_title_y() - S(20), W - content_l(), game_title_y() + S(20) };
            text_out(dc, t, up(title), S(16), ORANGE, DT_CENTER);
        }
    }

} // namespace theme