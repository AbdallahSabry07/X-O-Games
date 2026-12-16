// =============================================================================
// Adapters.h  -  the hub: includes every game's adapter file
// -----------------------------------------------------------------------------
// Each game has its OWN file (Adapter_XXX.h), so teammates never edit the same
// file. An adapter does NOT contain game rules; it only tells the GUI: board
// size, which cells exist, how to build the board and the players, and (if
// needed) how a mouse click becomes a Move.
//
// HOW IT FITS TOGETHER
//   Every Adapter_XXX.h has a switch at the top:   #define XXX_READY 0
//     0 -> the adapter code is skipped and the macro GUI_XXX becomes `nullptr`
//          (the menu shows "coming soon" for that game)
//     1 -> the adapter is compiled and GUI_XXX becomes screen_of<..., XxxAdapter>()
//   GUI_Main.cpp lists the games using these GUI_XXX macros, so it NEVER needs
//   editing when a game is finished.
//
// WORKFLOW FOR ONE GAME (owner)
//   1. Open your Adapter_XXX.h and follow its numbered TODOs.
//   2. Set XXX_READY to 1.
//   3. Enable ONE game at a time: all game headers end up in the same translation unit, so two
//      games declaring the same global names (e.g. BLANK) would clash. Fix the clash, then enable the next.
//   4. Build and test:  human vs human, human vs Random, human vs Smart AI,
//      and play until a win AND a draw to see the end-of-game pop-up.
//
// SUGGESTED OWNERS (from the assignment)
//   Student 1: SUS, Four-in-a-row      Student 2: 5x5, Word
//   Student 3: Misere, Diamond         Student 4: 4x4, Pyramid
//   Group games: Numerical, Infinity, Memory
//
// GAMES THAT NEED A PICKER (SUS: S/U, Word: A-Z, Numerical: 1-9) just override picker_values():
// BoardScreen draws the buttons and the default click_to_move uses the picked value.
// =============================================================================
#pragma once
#include "AdapterHelpers.h"

#include "Adapter_XO.h"          // DONE (the sample, used to test the whole pipeline)
#include "Adapter_SUS.h"
#include "Adapter_FourInARow.h"
#include "Adapter_FiveByFive.h"
#include "Adapter_Word.h"
#include "Adapter_Misere.h"
#include "Adapter_Diamond.h"
#include "Adapter_FourByFour.h"
#include "Adapter_Pyramid.h"
#include "Adapter_Numerical.h"
#include "Adapter_Infinity.h"
#include "Adapter_Memory.h"