// =============================================================================
// GameScreen.h
// -----------------------------------------------------------------------------
// The "contract" between the main window (GUI_Main.cpp) and any screen that can
// be shown inside it.
//
// WHY THIS FILE EXISTS
//   Our games use different cell types: char for most, int for Numerical XO.
//   GameEngine<char> and GameEngine<int> are DIFFERENT C++ types, so the main
//   window cannot hold "a game screen of type T" directly.
//   Solution: the main window only knows this NON-template base class.
//   The template class BoardScreen<T> (BoardScreen.h) inherits from it.
//
// CHANGED FOR RESIZING
//   client_width()/client_height() now mean the DESIGN size (at 100% scale). They are the
//   size the window opens at and the reference the main window scales from.
//   on_resize() is new: the main window calls it whenever the window size changes, and the
//   screen moves/resizes all of its controls to fit.
// =============================================================================
#pragma once
#ifndef NOMINMAX
#define NOMINMAX            // stop windows.h from defining min/max macros (they break std::max)
#endif
#include <windows.h>
#include <functional>
#include <memory>

// Who controls a side. The numbers match the positions in the menu combo boxes
// (0 = first item "Human", 1 = "Random Computer", 2 = "Smart AI").
enum class PlayerKind { HUMAN = 0, RANDOM = 1, SMART = 2 };

// Everything the menu hands to a game when it starts.
struct GameSetup {
    PlayerKind p1 = PlayerKind::HUMAN;   // first player
    PlayerKind p2 = PlayerKind::HUMAN;   // second player
};

// Ids / constants shared by the main window and the game screens.
constexpr int       ID_BACK = 10;   // the "Back to menu" button (handled by the main window)
constexpr UINT_PTR  TIMER_AI = 1;    // id of the timer that triggers computer moves

// The base class every screen implements.
class GameScreen {
public:
    virtual ~GameScreen() = default;

    virtual int  client_width()  const = 0;   // DESIGN size (96 dpi, scale 1.0) this screen is made for
    virtual int  client_height() const = 0;
    virtual void create(HWND parent) = 0;     // build this screen's buttons / labels
    virtual void on_resize() = 0;             // NEW: the window size changed -> re-place every control
    virtual void on_command(int id) = 0;      // a button was clicked (id = control id)
    virtual void on_timer() = 0;              // the timer ticked (used for computer turns)

    // OPTIONAL: draw decorations on the window background, BEHIND the buttons
    // (e.g. the white diamond outline). Called by the main window from WM_PAINT.
    virtual void paint_overlay(HDC dc) { (void)dc; }
};

// A menu entry is a function that builds a screen from the chosen setup.
using ScreenFactory = std::function<std::unique_ptr<GameScreen>(const GameSetup&)>;