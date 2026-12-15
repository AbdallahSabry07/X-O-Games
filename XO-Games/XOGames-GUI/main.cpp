// =============================================================================
// GUI_Main.cpp
// -----------------------------------------------------------------------------
// The application shell: ONE window that swaps between the MENU screen and a
// GAME screen.
//
//   * The menu lists all games and lets you pick Human / Random / Smart AI for
//     each side.
//   * "Start" builds a screen for the chosen game (see g_games) and shows it.
//   * "Back to menu" (inside a game) destroys the game screen and shows the menu.
//
// PROJECT SETUP (Visual Studio): a Windows Desktop project (WinMain), NOT a Console project.
//   Add:      GUI_Main.cpp, GameScreen.h, BoardScreen.h, Adapters.h,
//             BoardGame_Framework.h, and every game's .h/.cpp
//   Exclude:  main.cpp (console menu) and XO-Windows.cpp (the sample GUI)
// =============================================================================
#define NOMINMAX
#include <windows.h>
#include <memory>
#include <vector>
#include "GameScreen.h"
#include "BoardScreen.h"
#include "Adapters.h"

// Control ids used on the MENU screen (cell ids start at 100, Back is 10)
enum { ID_LIST = 20, ID_P1 = 21, ID_P2 = 22, ID_START = 23 };

// -----------------------------------------------------------------------------
// screen_of<T, AdapterT>() : builds a "factory" - a function that creates the
// screen for one game. T is the cell type (char or int), AdapterT is the game's
// adapter class from Adapters.h.
// -----------------------------------------------------------------------------
template <typename T, typename AdapterT>
ScreenFactory screen_of() {
    return [](const GameSetup& setup) -> std::unique_ptr<GameScreen> {
        return std::make_unique<BoardScreen<T>>(std::make_shared<AdapterT>(), setup);
        };
}

// One row of the game list: the name shown + how to build its screen.
// nullptr = not connected yet (the menu says "coming soon").
struct GameEntry { const char* name; ScreenFactory create; };

// -----------------------------------------------------------------------------
// THE GAME REGISTRY - wire each game here.
// For every game you finish in Adapters.h, replace its `nullptr` with
//     screen_of<char, TheAdapterName>()        (screen_of<int, ...> for Numerical)
// -----------------------------------------------------------------------------
std::vector<GameEntry> g_games = {
    { "Tic-Tac-Toe (XO)",        screen_of<char, XOAdapter>() },   // DONE
    { "SUS",                     nullptr },   // TODO: screen_of<char, SUSAdapter>()
    { "Four-in-a-row",           nullptr },   // TODO: screen_of<char, FourInRowAdapter>()
    { "5 x 5 Tic-Tac-Toe",       nullptr },   // TODO: screen_of<char, FiveByFiveAdapter>()
    { "Word Tic-Tac-Toe",        nullptr },   // TODO: screen_of<char, WordAdapter>()
    { "Misere Tic-Tac-Toe",      nullptr },   // TODO: screen_of<char, MisereAdapter>()
    { "Diamond Tic-Tac-Toe",     nullptr },   // TODO: screen_of<char, DiamondAdapter>()
    { "4 x 4 Tic-Tac-Toe",       nullptr },   // TODO: screen_of<char, FourByFourAdapter>()
    { "Pyramid Tic-Tac-Toe",     nullptr },   // TODO: screen_of<char, PyramidAdapter>()
    { "Numerical Tic-Tac-Toe",   nullptr },   // TODO: screen_of<int,  NumericalAdapter>()
    { "Infinity Tic-Tac-Toe",    nullptr },   // TODO: screen_of<char, InfinityAdapter>()
    { "Memory Tic-Tac-Toe",      nullptr },   // TODO: screen_of<char, MemoryAdapter>()
};

std::unique_ptr<GameScreen> g_screen;     // the game currently on screen (null while on the menu)
HWND g_menuList, g_p1Combo, g_p2Combo;    // menu controls we need to read when Start is pressed

// ---------- helpers ----------

// Give a control the standard Windows font (the default one looks old-fashioned).
HWND Styled(HWND h) {
    SendMessageA(h, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
    return h;
}

// Called once for every child window by EnumChildWindows below.
BOOL CALLBACK DestroyChild(HWND child, LPARAM) {
    DestroyWindow(child);
    return TRUE;                          // TRUE = keep enumerating
}

// Remove everything currently on screen (menu OR game).
void ClearScreen(HWND hwnd) {
    g_screen.reset();                     // deletes the game screen (its destructor stops timers)
    EnumChildWindows(hwnd, DestroyChild, 0);   // destroy every button / label / list
}

// Resize the window so the CLIENT area (inside the borders) is w x h pixels.
void ResizeClient(HWND hwnd, int w, int h) {
    RECT r = { 0, 0, w, h };
    AdjustWindowRect(&r, (DWORD)GetWindowLongA(hwnd, GWL_STYLE), FALSE);   // add title bar + borders
    SetWindowPos(hwnd, nullptr, 0, 0, r.right - r.left, r.bottom - r.top,
        SWP_NOMOVE | SWP_NOZORDER);
}

// ---------- the two screens ----------

void ShowMenu(HWND hwnd) {
    ClearScreen(hwnd);
    ResizeClient(hwnd, 360, 440);

    Styled(CreateWindowA("STATIC", "Board Game Suite", WS_VISIBLE | WS_CHILD | SS_CENTER,
        20, 15, 320, 22, hwnd, nullptr, nullptr, nullptr));

    // The game list. LBS_NOTIFY makes it send click/double-click messages.
    g_menuList = Styled(CreateWindowA("LISTBOX", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | LBS_NOTIFY,
        20, 45, 320, 230, hwnd, (HMENU)ID_LIST, nullptr, nullptr));
    for (const auto& g : g_games)
        SendMessageA(g_menuList, LB_ADDSTRING, 0, (LPARAM)g.name);
    SendMessageA(g_menuList, LB_SETCURSEL, 0, 0);          // select the first game

    // Player type pickers. The order MUST match the PlayerKind enum (Human, Random, Smart).
    const char* kinds[] = { "Human", "Random Computer", "Smart AI" };

    Styled(CreateWindowA("STATIC", "Player 1:", WS_VISIBLE | WS_CHILD,
        20, 292, 80, 20, hwnd, nullptr, nullptr, nullptr));
    g_p1Combo = Styled(CreateWindowA("COMBOBOX", "",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,           // drop-down you cannot type into
        110, 288, 230, 120, hwnd, (HMENU)ID_P1, nullptr, nullptr));   // 120 = height of the OPEN list

    Styled(CreateWindowA("STATIC", "Player 2:", WS_VISIBLE | WS_CHILD,
        20, 327, 80, 20, hwnd, nullptr, nullptr, nullptr));
    g_p2Combo = Styled(CreateWindowA("COMBOBOX", "",
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
        110, 323, 230, 120, hwnd, (HMENU)ID_P2, nullptr, nullptr));

    for (const char* k : kinds) {
        SendMessageA(g_p1Combo, CB_ADDSTRING, 0, (LPARAM)k);
        SendMessageA(g_p2Combo, CB_ADDSTRING, 0, (LPARAM)k);
    }
    SendMessageA(g_p1Combo, CB_SETCURSEL, 0, 0);           // default: Human
    SendMessageA(g_p2Combo, CB_SETCURSEL, 0, 0);

    Styled(CreateWindowA("BUTTON", "Start Game", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        20, 375, 320, 40, hwnd, (HMENU)ID_START, nullptr, nullptr));
}

// Read the menu choices and switch to the selected game.
void StartSelected(HWND hwnd) {
    int idx = (int)SendMessageA(g_menuList, LB_GETCURSEL, 0, 0);
    if (idx == LB_ERR) return;                             // nothing selected

    // Read the pickers BEFORE clearing: clearing destroys those controls.
    GameSetup setup;
    setup.p1 = (PlayerKind)SendMessageA(g_p1Combo, CB_GETCURSEL, 0, 0);
    setup.p2 = (PlayerKind)SendMessageA(g_p2Combo, CB_GETCURSEL, 0, 0);

    if (!g_games[idx].create) {
        MessageBoxA(hwnd, "This game isn't connected to the GUI yet.", "Coming soon", MB_OK);
        return;
    }

    auto screen = g_games[idx].create(setup);              // 1. build the screen object
    ClearScreen(hwnd);                                     // 2. remove the menu
    g_screen = std::move(screen);                          // 3. keep it alive
    ResizeClient(hwnd, g_screen->client_width(), g_screen->client_height());   // 4. fit the window
    g_screen->create(hwnd);                                // 5. let it add its buttons
}

// ---------- window procedure: Windows calls this for every event ----------

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:                                        // the window was just created
        ShowMenu(hwnd);
        return 0;

    case WM_COMMAND: {                                     // a button / list / combo was used
        int id = LOWORD(wParam);                           // which control
        if (id == ID_START)                                         StartSelected(hwnd);
        else if (id == ID_LIST && HIWORD(wParam) == LBN_DBLCLK)     StartSelected(hwnd);   // double-click a game
        else if (id == ID_BACK)                                     ShowMenu(hwnd);
        else if (g_screen)                                          g_screen->on_command(id);  // a cell, etc.
        return 0;
    }

    case WM_TIMER:                                         // used for computer moves
        if (g_screen) g_screen->on_timer();
        return 0;

    case WM_DESTROY:                                       // the window is closing
        g_screen.reset();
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
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("BoardGameSuite", "Board Game Suite",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,    // fixed-size window, like the sample
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 500,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;                                               // the message loop
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
