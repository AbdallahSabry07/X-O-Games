// =============================================================================
// Theme.h  -  the look of the whole app (dark navy + orange "arcade" style)
// -----------------------------------------------------------------------------
// Everything visual lives here so the game code never touches colours or fonts:
//   * colours and layout constants (the frame, the panel, where things sit)
//   * theme::font(px)         pixel font if available, otherwise Consolas
//   * theme::button(...)      creates an OWNER-DRAWN button (we paint it ourselves)
//   * theme::status_label(..) creates an owner-drawn status line
//   * theme::draw_item(...)   paints those controls (called from WM_DRAWITEM in GUI_Main.cpp)
//   * theme::paint_window(..) paints the background: orange frame, gradient banner, dark panel
//
// PIXEL FONT (optional): download any pixel font you like (e.g. "Press Start 2P" or "Silkscreen"
// from Google Fonts), copy the .ttf next to the .exe (or into the project folder) as PixelFont.ttf
// and write its family name in PIXEL_FONT_FACE below. If it is not found, Consolas is used.
// =============================================================================
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <map>
#include <string>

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

    // ---- layout (pixels) --------------------------------------------------------
    constexpr int UI_W = 540;                 // minimum window width (menu width)
    constexpr int OUTER = 24;                  // margin around the orange frame
    constexpr int BAR = 20;                  // thickness of the orange frame
    constexpr int GAPIN = 10;                  // navy gap between the frame and the panel
    constexpr int PANEL_L = OUTER + BAR + GAPIN;      // 54: left/right/bottom edge of the dark panel
    constexpr int CONTENT_L = PANEL_L + 14;            // 68: where content starts inside the panel
    constexpr int HUB_BANNER_H = 126;                  // height of the gradient title banner (menu)
    constexpr int HUB_PANEL_T = OUTER + HUB_BANNER_H + 22;   // top of the panel on the menu
    constexpr int GAME_BAR_H = 24;                   // thin gradient bar at the top of a game screen
    constexpr int GAME_PANEL_T = OUTER + GAME_BAR_H + 12;     // top of the panel on a game screen
    constexpr int BACK_Y = GAME_PANEL_T + 16;         // BACK button
    constexpr int BACK_W = 110;
    constexpr int BACK_H = 34;
    constexpr int GAME_TITLE_Y = GAME_PANEL_T + 58;   // game name text (centre line)
    constexpr int GAME_BOARD_TOP = GAME_PANEL_T + 116;  // where the board starts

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

    // Rounded rectangle with a fill and an (inside) border of width bw (0 = no border).
    inline void round_rect(HDC dc, const RECT& r, int radius, COLORREF fillc, COLORREF border, int bw) {
        HPEN pen = bw > 0 ? CreatePen(PS_INSIDEFRAME, bw, border) : (HPEN)GetStockObject(NULL_PEN);
        HBRUSH br = CreateSolidBrush(fillc);
        HGDIOBJ op = SelectObject(dc, pen);
        HGDIOBJ ob = SelectObject(dc, br);
        RoundRect(dc, r.left, r.top, r.right, r.bottom, radius, radius);
        SelectObject(dc, op);
        SelectObject(dc, ob);
        DeleteObject(br);
        if (bw > 0) DeleteObject(pen);
    }

    // Left-to-right colour gradient, drawn one pixel column at a time (no extra library needed).
    inline void gradient(HDC dc, const RECT& r, COLORREF a, COLORREF b) {
        int n = std::max(1, (int)(r.right - r.left));
        for (int i = 0; i < n; ++i) {
            int t = (n == 1) ? 0 : i * 255 / (n - 1);
            auto mix = [&](int ca, int cb) { return ca + (cb - ca) * t / 255; };
            COLORREF c = RGB(mix(GetRValue(a), GetRValue(b)), mix(GetGValue(a), GetGValue(b)),
                mix(GetBValue(a), GetBValue(b)));
            RECT col = { r.left + i, r.top, r.left + i + 1, r.bottom };
            fill(dc, col, c);
        }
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
        px = std::max(8, px);
        auto& m = font_cache();
        auto it = m.find(px);
        if (it != m.end()) return it->second;
        bool pixel = (face() == PIXEL_FONT_FACE);
        HFONT h = CreateFontA(-px, 0, 0, 0, pixel ? FW_NORMAL : FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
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

        HDC dc = d->hDC;
        const RECT r = d->rcItem;
        const int w = r.right - r.left, h = r.bottom - r.top;
        const bool pressed = (d->itemState & ODS_SELECTED) != 0;
        const bool disabled = (d->itemState & ODS_DISABLED) != 0;

        // "[X]" = highlighted: draw "X" on a highlighted background (4x4 selection, chosen picker button)
        bool hi = false;
        if (text.size() >= 3 && text.front() == '[' && text.back() == ']') {
            text = text.substr(1, text.size() - 2);
            hi = true;
        }

        switch (k) {
        case Kind::Cell: {                       // dark square, white grid lines, white rounded tile
            fill(dc, r, PANEL);
            const int L = 2;                     // grid line width (neighbours overlap by exactly this)
            RECT t = { r.left, r.top, r.right, r.top + L };       fill(dc, t, WHITE);
            RECT b = { r.left, r.bottom - L, r.right, r.bottom }; fill(dc, b, WHITE);
            RECT l = { r.left, r.top, r.left + L, r.bottom };     fill(dc, l, WHITE);
            RECT rt = { r.right - L, r.top, r.right, r.bottom };  fill(dc, rt, WHITE);
            int s = std::min(w, h);
            int inset = std::max(6, s * 10 / 100);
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
            round_rect(dc, r, 10, on ? ORANGE : PANEL, edge, 2);
            COLORREF fg = on ? PANEL : (disabled ? DIM : ORANGE);
            text_out(dc, r, up(text), 15, fg, DT_CENTER);
            break;
        }
        case Kind::Status: {                     // the status line under the board
            fill(dc, r, PANEL);
            text_out(dc, r, up(text), 12, ORANGE, DT_CENTER, true);
            break;
        }
        case Kind::Button:
        default: {                               // BACK / START / EXIT / player buttons
            fill(dc, r, PANEL);
            bool on = pressed;
            round_rect(dc, r, 12, on ? ORANGE : PANEL, ORANGE, 2);
            text_out(dc, r, up(text), 13, on ? PANEL : ORANGE, DT_CENTER);
            break;
        }
        }
    }

    // ---- painting the window background (call from WM_PAINT) ----------------------------
    // game = false: the menu ("TIC-TAC-TOE GAME HUB" banner). game = true: a game screen
    // (thin gradient bar on top and the game's name above the board).
    inline void paint_window(HDC hdc, const RECT& rc, bool game, const std::string& title) {
        const int W = rc.right - rc.left, H = rc.bottom - rc.top;
        HDC dc = CreateCompatibleDC(hdc);                       // draw off-screen, then copy: no flicker
        HBITMAP bmp = CreateCompatibleBitmap(hdc, W, H);
        HGDIOBJ oldbmp = SelectObject(dc, bmp);

        RECT all = { 0, 0, W, H };
        fill(dc, all, NAVY);

        const int bannerB = game ? OUTER + GAME_BAR_H : OUTER + HUB_BANNER_H;   // bottom of the gradient banner

        // orange frame: a big rounded orange rectangle with a navy hole under the banner
        RECT frame = { OUTER, OUTER, W - OUTER, H - OUTER };
        round_rect(dc, frame, 24, ORANGE, ORANGE, 0);
        RECT hole = { OUTER + BAR, bannerB, W - OUTER - BAR, H - OUTER - BAR };
        fill(dc, hole, NAVY);

        // gradient banner with rounded top corners (clipped)
        RECT ban = { OUTER, OUTER, W - OUTER, bannerB };
        HRGN rgn = CreateRoundRectRgn(ban.left, ban.top, ban.right + 1, ban.bottom + 24, 24, 24);
        SelectClipRgn(dc, rgn);
        gradient(dc, ban, ORANGE_A, ORANGE_B);
        SelectClipRgn(dc, nullptr);
        DeleteObject(rgn);

        // dark panel with a brown border
        RECT panel = { PANEL_L, game ? GAME_PANEL_T : HUB_PANEL_T, W - PANEL_L, H - PANEL_L };
        round_rect(dc, panel, 20, PANEL, BROWN, 3);

        if (!game) {
            // "TIC-TAC-TOE / GAME HUB": black letters with an orange outline
            const char* lines[2] = { "TIC-TAC-TOE", "GAME HUB" };
            for (int i = 0; i < 2; ++i) {
                RECT t = { OUTER, OUTER + 14 + i * 52, W - OUTER, OUTER + 62 + i * 52 };
                const int o[8][2] = { { -2,-2 },{ 2,-2 },{ -2,2 },{ 2,2 },{ 0,-2 },{ 0,2 },{ -2,0 },{ 2,0 } };
                for (auto& d : o) { RECT s = t; OffsetRect(&s, d[0], d[1]); text_out(dc, s, lines[i], 28, ORANGE, DT_CENTER); }
                text_out(dc, t, lines[i], 28, BLACK, DT_CENTER);
            }
        }
        else {
            RECT t = { CONTENT_L, GAME_TITLE_Y - 20, W - CONTENT_L, GAME_TITLE_Y + 20 };
            text_out(dc, t, up(title), 16, ORANGE, DT_CENTER);
        }

        BitBlt(hdc, 0, 0, W, H, dc, 0, 0, SRCCOPY);
        SelectObject(dc, oldbmp);
        DeleteObject(bmp);
        DeleteDC(dc);
    }

} // namespace theme