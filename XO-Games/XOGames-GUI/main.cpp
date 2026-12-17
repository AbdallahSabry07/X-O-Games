// =============================================================================
// GUI_Main.cpp   (save the file under THIS name so it is not confused with the console main.cpp)
// -----------------------------------------------------------------------------
// The application shell: ONE window that swaps between the MENU screen ("TIC-TAC-TOE GAME HUB")
// and a GAME screen. All colours / fonts / drawing live in Theme.h.
//
// WHAT CHANGED
//   * The window is RESIZABLE and can be maximised. On every WM_SIZE we compute a scale factor
//     (current client size / design size), hand it to theme::set_scale(), and re-place all the
//     controls (LayoutMenu for the menu, GameScreen::on_resize for a game).
//   * DPI AWARE: without this Windows renders the app at 96 dpi and stretches the bitmap on
//     125% / 150% screens, which is what made everything look blurry.
//   * GDI+ is started once in WinMain (Theme.h uses it for smooth, anti-aliased shapes).
//
//   * The menu lists all games; two buttons choose Human / Random / Smart AI for each side
//     (click a button to cycle through the three kinds).
//   * "START GAME" (or a double-click on a game) builds a screen for the chosen game (see g_games).
//   * "BACK" (inside a game) destroys the game screen and shows the menu.  "EXIT" closes the app.
//
// PROJECT SETUP (Visual Studio): a Windows Desktop project (WinMain), NOT a Console project.
//   Add:      GUI_Main.cpp (this file), Theme.h, GameScreen.h, BoardScreen.h, AdapterHelpers.h,
//             Adapters.h, Adapter_*.h (one per game), BoardGame_Framework.h,
//             and every game's .h AND .cpp (SUS.cpp, FourInARow.cpp, ... word.cpp ...)
//   Exclude:  the console main.cpp and XO-Windows.cpp (the sample GUI): only ONE WinMain/main allowed.
//   Run from: the project folder (or put dic.txt and Silkscreen-Regular.ttf next to the .exe).
//   GDI+ needs no setup: Theme.h links gdiplus.lib with a #pragma.
// =============================================================================
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>
#include "GameScreen.h"
#include "Theme.h"
#include "Adapters.h"        // pulls in BoardScreen.h and every game's adapter file

// Control ids used on the MENU screen (cell ids start at 100, Back is 10, Exit is 24)
enum { ID_LIST = 20, ID_P1 = 21, ID_P2 = 22, ID_START = 23, ID_EXIT = 24 };

constexpr int ITEM_H = 34;      // DESIGN height of one row of the game list

// One row of the game list: the name shown + how to build its screen.
struct GameEntry { const char* name; ScreenFactory create; };

// -----------------------------------------------------------------------------
// THE GAME REGISTRY (same order as the design mock-up)
// GUI_XXX is a macro defined at the bottom of each game's Adapter_XXX.h:
//   - screen_of<...>() once that adapter is finished (its XXX_READY switch is 1)
//   - nullptr until then (the entry is dimmed and shows "coming soon" when started)
// So this list NEVER needs editing when a teammate finishes a game.
// -----------------------------------------------------------------------------
std::vector<GameEntry> g_games = {
    { "XO Game",                 GUI_XO },
    { "Numerical Tic-Tac-Toe",   GUI_NUMERICAL },
    { "Memory Tic-Tac-Toe",      GUI_MEMORY },
    { "SUS",                     GUI_SUS },
    { "Misere Tic-Tac-Toe",      GUI_MISERE },
    { "Word Tic-Tac-Toe",        GUI_WORD },
    { "Infinity Tic-Tac-Toe",    GUI_INFINITY },
    { "4x4 Tic-Tac-Toe",         GUI_FOURBYFOUR },
    { "5x5 Tic-Tac-Toe",         GUI_FIVEBYFIVE },
    { "Diamond Tic-Tac-Toe",     GUI_DIAMOND },
    { "Four-in-a-row",           GUI_FOURINAROW },
    { "Pyramid Tic-Tac-Toe",     GUI_PYRAMID },
};

std::unique_ptr<GameScreen> g_screen;     // the game currently on screen (null while on the menu)
std::string g_title;                      // name of that game (painted above the board)
HWND g_menuList = nullptr, g_p1Btn = nullptr, g_p2Btn = nullptr, g_startBtn = nullptr, g_exitBtn = nullptr;
PlayerKind g_kind1 = PlayerKind::HUMAN;   // the player types picked on the menu (kept when you come back)
PlayerKind g_kind2 = PlayerKind::HUMAN;
int g_lastGame = 0;                       // the game that was selected last
int g_rowH = ITEM_H;                      // current pixel height of one list row (changes when resizing)

// ---------- DPI helpers (loaded dynamically so old Windows / old SDKs still build) ----------

// Must run BEFORE any window is created.
void EnableDpiAwareness() {
    HMODULE u = GetModuleHandleA("user32.dll");
    using SetCtxFn = BOOL(WINAPI*)(HANDLE);
    auto setCtx = (SetCtxFn)GetProcAddress(u, "SetProcessDpiAwarenessContext");
    if (setCtx) {
        if (setCtx((HANDLE)(INT_PTR)-4)) return;      // PER_MONITOR_AWARE_V2 (Windows 10 1703+)
        if (setCtx((HANDLE)(INT_PTR)-3)) return;      // PER_MONITOR_AWARE
    }
    SetProcessDPIAware();                             // older Windows: system DPI aware
}

UINT DpiOf(HWND hwnd) {
    using GetDpiFn = UINT(WINAPI*)(HWND);
    static GetDpiFn f = (GetDpiFn)GetProcAddress(GetModuleHandleA("user32.dll"), "GetDpiForWindow");
    UINT dpi = (f && hwnd) ? f(hwnd) : 0;
    if (dpi == 0) {
        HDC dc = GetDC(nullptr);
        dpi = (UINT)GetDeviceCaps(dc, LOGPIXELSX);
        ReleaseDC(nullptr, dc);
    }
    return dpi ? dpi : 96;
}

// Convert a wanted CLIENT rectangle into the full window rectangle (title bar + borders), DPI-correct.
void AdjustForWindow(HWND hwnd, RECT& r) {
    const DWORD style = (DWORD)GetWindowLongA(hwnd, GWL_STYLE);
    const DWORD ex = (DWORD)GetWindowLongA(hwnd, GWL_EXSTYLE);
    using AdjFn = BOOL(WINAPI*)(LPRECT, DWORD, BOOL, DWORD, UINT);
    static AdjFn f = (AdjFn)GetProcAddress(GetModuleHandleA("user32.dll"), "AdjustWindowRectExForDpi");
    if (f) f(&r, style, FALSE, ex, DpiOf(hwnd));
    else   AdjustWindowRectEx(&r, style, FALSE, ex);
}

// ---------- helpers ----------

const char* KindName(PlayerKind k) {
    switch (k) {
    case PlayerKind::RANDOM: return "Random";
    case PlayerKind::SMART:  return "Smart AI";
    default:                 return "Human";
    }
}
PlayerKind NextKind(PlayerKind k) { return (PlayerKind)(((int)k + 1) % 3); }   // Human -> Random -> Smart -> Human
std::string PlayerLabel(int n, PlayerKind k) { return "P" + std::to_string(n) + ": " + KindName(k); }

// Called once for every child window by EnumChildWindows below.
BOOL CALLBACK DestroyChild(HWND child, LPARAM) {
    DestroyWindow(child);
    return TRUE;                          // TRUE = keep enumerating
}

// Remove everything currently on screen (menu OR game).
void ClearScreen(HWND hwnd) {
    EnumChildWindows(hwnd, DestroyChild, 0);   // destroy every button / label / list FIRST ...
    g_menuList = g_p1Btn = g_p2Btn = g_startBtn = g_exitBtn = nullptr;
    g_screen.reset();                          // ... then delete the game screen (its destructor stops timers)
}

// DESIGN height of the menu (scale 1.0): banner + list + two rows of buttons.
int MenuDesignHeight() {
    return theme::D_HUB_PANEL_T + 14 + (int)g_games.size() * ITEM_H + 12 + 36 + 8 + 40 + 14 + theme::D_PANEL_L;
}

// The design size of whatever is on screen right now (the reference for the scale factor).
void RefSize(int& w, int& h) {
    if (g_screen) { w = g_screen->client_width(); h = g_screen->client_height(); }
    else { w = theme::UI_W;               h = MenuDesignHeight(); }
}

// Scale = how much bigger/smaller the window is than the design size (limited by the tighter side).
void UpdateScale(HWND hwnd) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    if (rc.right <= 0 || rc.bottom <= 0) return;           // minimised
    int rw, rh;
    RefSize(rw, rh);
    theme::set_scale(std::min((double)rc.right / rw, (double)rc.bottom / rh));
}

// Make the CLIENT area the design size of the current screen at the monitor's DPI.
// (A maximised window is left alone: the layout simply adapts to it.)
void ResizeClient(HWND hwnd) {
    if (IsZoomed(hwnd)) return;
    int rw, rh;
    RefSize(rw, rh);
    const double s = DpiOf(hwnd) / 96.0;
    RECT r = { 0, 0, (int)std::lround(rw * s), (int)std::lround(rh * s) };
    AdjustForWindow(hwnd, r);
    SetWindowPos(hwnd, nullptr, 0, 0, r.right - r.left, r.bottom - r.top,
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// ---------- the two screens ----------

// Place the menu controls for the current window size. The list takes all the free height.
void LayoutMenu(HWND hwnd) {
    if (!g_menuList || !IsWindow(g_menuList)) return;      // menu not built (yet)
    RECT rc;
    GetClientRect(hwnd, &rc);
    const int W = rc.right, H = rc.bottom;
    const int n = (int)g_games.size();

    const int x = theme::content_l();
    const int w = std::max(10, W - 2 * x);
    const int half = (w - theme::S(8)) / 2;
    const int h2 = theme::S(40), h1 = theme::S(36), gap = theme::S(8);

    const int y2 = H - theme::panel_l() - theme::S(14) - h2;     // EXIT / START row sits at the bottom
    const int y1 = y2 - gap - h1;                                 // player pickers above it
    const int top = theme::hub_panel_t() + theme::S(14);

    g_rowH = std::max(theme::S(14), (y1 - theme::S(12) - top) / n);   // rows share the free height
    const int listH = g_rowH * n;                                      // exact: no blank strip at the bottom

    SetWindowPos(g_menuList, nullptr, x, top, w, listH, SWP_NOZORDER | SWP_NOACTIVATE);
    SendMessageA(g_menuList, LB_SETITEMHEIGHT, 0, g_rowH);
    InvalidateRect(g_menuList, nullptr, FALSE);

    SetWindowPos(g_p1Btn, nullptr, x, y1, half, h1, SWP_NOZORDER | SWP_NOACTIVATE);
    SetWindowPos(g_p2Btn, nullptr, x + half + theme::S(8), y1, half, h1, SWP_NOZORDER | SWP_NOACTIVATE);
    SetWindowPos(g_startBtn, nullptr, x, y2, half, h2, SWP_NOZORDER | SWP_NOACTIVATE);
    SetWindowPos(g_exitBtn, nullptr, x + half + theme::S(8), y2, half, h2, SWP_NOZORDER | SWP_NOACTIVATE);
}

void ShowMenu(HWND hwnd) {
    ClearScreen(hwnd);
    g_title.clear();
    ResizeClient(hwnd);                                    // window = menu design size (x DPI)
    UpdateScale(hwnd);

    // The game list: OWNER-DRAWN (we paint each row, see DrawGameItem). Real size is set in LayoutMenu.
    g_menuList = CreateWindowA("LISTBOX", "",
        WS_VISIBLE | WS_CHILD | LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
        0, 0, 10, 10, hwnd, (HMENU)ID_LIST, nullptr, nullptr);
    for (const auto& g : g_games)
        SendMessageA(g_menuList, LB_ADDSTRING, 0, (LPARAM)g.name);
    SendMessageA(g_menuList, LB_SETCURSEL, g_lastGame, 0);

    // Player pickers: a button that cycles Human -> Random -> Smart AI
    g_p1Btn = theme::button(hwnd, PlayerLabel(1, g_kind1).c_str(), 0, 0, 10, 10, ID_P1);
    g_p2Btn = theme::button(hwnd, PlayerLabel(2, g_kind2).c_str(), 0, 0, 10, 10, ID_P2);
    g_startBtn = theme::button(hwnd, "START GAME", 0, 0, 10, 10, ID_START);
    g_exitBtn = theme::button(hwnd, "EXIT", 0, 0, 10, 10, ID_EXIT);

    LayoutMenu(hwnd);
    InvalidateRect(hwnd, nullptr, FALSE);                  // repaint the background for the menu
}

// Read the menu choices and switch to the selected game.
void StartSelected(HWND hwnd) {
    int idx = (int)SendMessageA(g_menuList, LB_GETCURSEL, 0, 0);
    if (idx == LB_ERR) return;                             // nothing selected
    g_lastGame = idx;

    GameSetup setup;
    setup.p1 = g_kind1;
    setup.p2 = g_kind2;

    if (!g_games[idx].create) {
        MessageBoxA(hwnd, "This game isn't connected to the GUI yet.", "Coming soon", MB_OK);
        return;
    }

    auto screen = g_games[idx].create(setup);              // 1. build the screen object
    ClearScreen(hwnd);                                     // 2. remove the menu
    g_screen = std::move(screen);                          // 3. keep it alive
    g_title = g_games[idx].name;                           //    (the title is painted by WM_PAINT)
    ResizeClient(hwnd);                                    // 4. fit the window (design size x DPI)
    UpdateScale(hwnd);                                     //    scale for the new screen
    g_screen->create(hwnd);                                // 5. let it add and place its buttons
    InvalidateRect(hwnd, nullptr, FALSE);                  // 6. repaint the background for the game
}

// Paint one row of the game list (called from WM_DRAWITEM).
void DrawGameItem(const DRAWITEMSTRUCT* d) {
    if ((int)d->itemID < 0 || d->itemID >= g_games.size()) return;
    const GameEntry& g = g_games[d->itemID];
    const bool sel = (d->itemState & ODS_SELECTED) != 0;

    const int w = std::max(1, (int)(d->rcItem.right - d->rcItem.left));
    const int h = std::max(1, (int)(d->rcItem.bottom - d->rcItem.top));
    theme::Buffer buf(d->hDC, d->rcItem);                  // off-screen: no flicker
    HDC dc = buf.dc;

    RECT r = { 0, 0, w, h };
    theme::fill(dc, r, theme::PANEL);
    if (sel) {                                             // the selected game: smooth orange bar
        RECT s = r;
        InflateRect(&s, -theme::S(2), -theme::S(2));
        theme::round_rect(dc, s, theme::S(12), theme::ORANGE, theme::ORANGE, 0);
    }
    COLORREF col = sel ? theme::PANEL : (g.create ? theme::ORANGE : theme::DIM);   // dim = "coming soon"
    std::string label = std::to_string(d->itemID + 1) + ". " + theme::up(g.name);
    RECT t = r;
    t.left += theme::S(12);
    theme::text_out(dc, t, label, theme::S(14), col, DT_LEFT);
}

// ---------- window procedure: Windows calls this for every event ----------

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:                                        // the window was just created
        ShowMenu(hwnd);
        return 0;

    case WM_ERASEBKGND:                                    // WM_PAINT paints everything (no flicker)
        return 1;

    case WM_GETMINMAXINFO: {                               // smallest size the user may drag to
        auto* m = (MINMAXINFO*)lParam;
        int rw, rh;
        RefSize(rw, rh);
        const double s = DpiOf(hwnd) / 96.0 * 0.6;         // 60% of the design size
        RECT r = { 0, 0, (int)(rw * s), (int)(rh * s) };
        AdjustForWindow(hwnd, r);
        m->ptMinTrackSize.x = r.right - r.left;
        m->ptMinTrackSize.y = r.bottom - r.top;
        return 0;
    }

    case WM_SIZE:                                          // the window got bigger / smaller / maximised
        if (wParam != SIZE_MINIMIZED) {
            UpdateScale(hwnd);                             // 1. new scale factor
            if (g_screen) g_screen->on_resize();           // 2. re-place the game controls ...
            else          LayoutMenu(hwnd);                //    ... or the menu controls
            InvalidateRect(hwnd, nullptr, FALSE);          // 3. repaint the background
        }
        return 0;

    case WM_DPICHANGED: {                                  // dragged to a monitor with another DPI
        const RECT* r = (const RECT*)lParam;               // Windows' suggested new window rectangle
        SetWindowPos(hwnd, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top,
            SWP_NOZORDER | SWP_NOACTIVATE);                // -> WM_SIZE -> everything re-scales
        return 0;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        {
            theme::Buffer buf(dc, rc);                     // background + overlay in one flicker-free copy
            theme::paint_window(buf.dc, rc, g_screen != nullptr, g_title);
            if (g_screen) g_screen->paint_overlay(buf.dc); // e.g. the diamond outline (behind the buttons)
        }
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_MEASUREITEM: {                                 // row height of the owner-drawn list
        auto* m = (MEASUREITEMSTRUCT*)lParam;
        if (m->CtlType == ODT_LISTBOX) { m->itemHeight = (UINT)g_rowH; return TRUE; }
        break;
    }

    case WM_DRAWITEM: {                                    // paint an owner-drawn control
        auto* d = (DRAWITEMSTRUCT*)lParam;
        if (d->CtlType == ODT_LISTBOX) DrawGameItem(d);
        else                           theme::draw_item(d);   // buttons and the status line
        return TRUE;
    }

    case WM_COMMAND: {                                     // a button / list was used
        int id = LOWORD(wParam);                           // which control
        if (id == ID_START)                                         StartSelected(hwnd);
        else if (id == ID_LIST && HIWORD(wParam) == LBN_DBLCLK)     StartSelected(hwnd);   // double-click a game
        else if (id == ID_P1) { g_kind1 = NextKind(g_kind1); SetWindowTextA(g_p1Btn, PlayerLabel(1, g_kind1).c_str()); }
        else if (id == ID_P2) { g_kind2 = NextKind(g_kind2); SetWindowTextA(g_p2Btn, PlayerLabel(2, g_kind2).c_str()); }
        else if (id == ID_EXIT)                                     DestroyWindow(hwnd);
        else if (id == ID_BACK)                                     ShowMenu(hwnd);
        else if (g_screen)                                          g_screen->on_command(id);  // a cell, etc.
        return 0;
    }

    case WM_TIMER:                                         // used for computer moves
        if (g_screen) g_screen->on_timer();
        return 0;

    case WM_DESTROY:                                       // the window is closing
        g_screen.reset();
        theme::release_fonts();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);      // everything else: default behaviour
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    EnableDpiAwareness();                                  // first: before any window exists

    Gdiplus::GdiplusStartupInput gdiplusInput;             // smooth shapes (Theme.h)
    ULONG_PTR gdiplusToken = 0;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusInput, nullptr);

    WNDCLASSA wc = {};
    wc.style = CS_HREDRAW | CS_VREDRAW;                    // repaint the whole window when it is resized
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "BoardGameSuite";
    wc.hbrBackground = CreateSolidBrush(theme::NAVY);      // no white flash while the window opens
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    // WS_OVERLAPPEDWINDOW = resizable border + maximise button. The real size is set by ShowMenu().
    HWND hwnd = CreateWindowA("BoardGameSuite", "Tic-Tac-Toe Game Hub",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, 600, 820,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;                                               // the message loop
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    Gdiplus::GdiplusShutdown(gdiplusToken);                // after every GDI+ object is gone
    return 0;
}