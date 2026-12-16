// =============================================================================
// GUI_Main.cpp   (save the file under THIS name so it is not confused with the console main.cpp)
// -----------------------------------------------------------------------------
// The application shell: ONE window that swaps between the MENU screen ("TIC-TAC-TOE GAME HUB")
// and a GAME screen. All colours / fonts / drawing live in Theme.h.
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
//   Run from: the project folder (or put dic.txt and PixelFont.ttf next to the .exe).
// =============================================================================
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <memory>
#include <string>
#include <vector>
#include "GameScreen.h"
#include "Theme.h"
#include "Adapters.h"        // pulls in BoardScreen.h and every game's adapter file

// Control ids used on the MENU screen (cell ids start at 100, Back is 10, Exit is 24)
enum { ID_LIST = 20, ID_P1 = 21, ID_P2 = 22, ID_START = 23, ID_EXIT = 24 };

constexpr int ITEM_H = 34;      // height of one row of the game list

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
HWND g_menuList, g_p1Btn, g_p2Btn;        // menu controls we need later
PlayerKind g_kind1 = PlayerKind::HUMAN;   // the player types picked on the menu (kept when you come back)
PlayerKind g_kind2 = PlayerKind::HUMAN;
int g_lastGame = 0;                       // the game that was selected last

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
    g_screen.reset();                          // ... then delete the game screen (its destructor stops timers)
}

// Resize the window so the CLIENT area (inside the borders) is w x h pixels.
void ResizeClient(HWND hwnd, int w, int h) {
    RECT r = { 0, 0, w, h };
    AdjustWindowRect(&r, (DWORD)GetWindowLongA(hwnd, GWL_STYLE), FALSE);   // add title bar + borders
    SetWindowPos(hwnd, nullptr, 0, 0, r.right - r.left, r.bottom - r.top,
        SWP_NOMOVE | SWP_NOZORDER);
}

// Height of the menu window: banner + list + two rows of buttons.
int MenuHeight() {
    return theme::HUB_PANEL_T + 14 + (int)g_games.size() * ITEM_H + 12 + 36 + 8 + 40 + 14 + theme::PANEL_L;
}

// ---------- the two screens ----------

void ShowMenu(HWND hwnd) {
    ClearScreen(hwnd);
    g_title.clear();
    ResizeClient(hwnd, theme::UI_W, MenuHeight());

    const int x = theme::CONTENT_L;
    const int w = theme::UI_W - 2 * x;
    const int n = (int)g_games.size();
    int y = theme::HUB_PANEL_T + 14;

    // The game list: OWNER-DRAWN (we paint each row, see DrawGameItem), exact height = n rows.
    g_menuList = CreateWindowA("LISTBOX", "",
        WS_VISIBLE | WS_CHILD | LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
        x, y, w, n * ITEM_H, hwnd, (HMENU)ID_LIST, nullptr, nullptr);
    for (const auto& g : g_games)
        SendMessageA(g_menuList, LB_ADDSTRING, 0, (LPARAM)g.name);
    SendMessageA(g_menuList, LB_SETITEMHEIGHT, 0, ITEM_H);
    SendMessageA(g_menuList, LB_SETCURSEL, g_lastGame, 0);
    y += n * ITEM_H + 12;

    // Player pickers: a button that cycles Human -> Random -> Smart AI
    const int half = (w - 8) / 2;
    g_p1Btn = theme::button(hwnd, PlayerLabel(1, g_kind1).c_str(), x, y, half, 36, ID_P1);
    g_p2Btn = theme::button(hwnd, PlayerLabel(2, g_kind2).c_str(), x + half + 8, y, half, 36, ID_P2);
    y += 36 + 8;

    theme::button(hwnd, "START GAME", x, y, half, 40, ID_START);
    theme::button(hwnd, "EXIT", x + half + 8, y, half, 40, ID_EXIT);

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
    ResizeClient(hwnd, g_screen->client_width(), g_screen->client_height());   // 4. fit the window
    g_screen->create(hwnd);                                // 5. let it add its buttons
    InvalidateRect(hwnd, nullptr, FALSE);                  // 6. repaint the background for the game
}

// Paint one row of the game list (called from WM_DRAWITEM).
void DrawGameItem(const DRAWITEMSTRUCT* d) {
    if ((int)d->itemID < 0 || d->itemID >= g_games.size()) return;
    const GameEntry& g = g_games[d->itemID];
    const bool sel = (d->itemState & ODS_SELECTED) != 0;

    RECT r = d->rcItem;
    theme::fill(d->hDC, r, theme::PANEL);
    if (sel) {                                             // the selected game: orange bar
        RECT s = r;
        InflateRect(&s, -2, -2);
        theme::round_rect(d->hDC, s, 12, theme::ORANGE, theme::ORANGE, 0);
    }
    COLORREF col = sel ? theme::PANEL : (g.create ? theme::ORANGE : theme::DIM);   // dim = "coming soon"
    std::string label = std::to_string(d->itemID + 1) + ". " + theme::up(g.name);
    RECT t = r;
    t.left += 12;
    theme::text_out(d->hDC, t, label, 14, col, DT_LEFT);
}

// ---------- window procedure: Windows calls this for every event ----------

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:                                        // the window was just created
        ShowMenu(hwnd);
        return 0;

    case WM_ERASEBKGND:                                    // WM_PAINT paints everything (no flicker)
        return 1;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        theme::paint_window(dc, rc, g_screen != nullptr, g_title);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_MEASUREITEM: {                                 // row height of the owner-drawn list
        auto* m = (MEASUREITEMSTRUCT*)lParam;
        if (m->CtlType == ODT_LISTBOX) { m->itemHeight = ITEM_H; return TRUE; }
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
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "BoardGameSuite";
    wc.hbrBackground = CreateSolidBrush(theme::NAVY);      // no white flash while the window opens
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("BoardGameSuite", "Tic-Tac-Toe Game Hub",
        (WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX) | WS_CLIPCHILDREN,   // fixed size, children not overpainted
        CW_USEDEFAULT, CW_USEDEFAULT, 600, 820,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;                                               // the message loop
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}