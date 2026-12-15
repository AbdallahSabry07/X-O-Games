// =============================================================================
// AdapterHelpers.h
// -----------------------------------------------------------------------------
// Two small helpers shared by every game's adapter file (Adapter_XXX.h).
// Nobody needs to edit this file when adding a game.
// =============================================================================
#pragma once
#include "BoardScreen.h"
#include <functional>
#include <memory>
#include <string>

// -----------------------------------------------------------------------------
// build_player: creates a Human / Random / Smart player so each adapter's
// make_player() stays short.
//   - make_smart builds the game's OWN smart AI class. If a game has no smart AI,
//     leave it out: the "Smart AI" choice silently becomes a Random player.
//   - Always write the type explicitly: build_player<char>(...) or build_player<int>(...)
// -----------------------------------------------------------------------------
template <typename T>
std::shared_ptr<bgf::Player<T>> build_player(
    const std::string& name, T symbol, PlayerKind kind,
    std::function<std::shared_ptr<bgf::Player<T>>()> make_smart = nullptr)
{
    switch (kind) {
    case PlayerKind::RANDOM:
        return std::make_shared<bgf::RandomPlayer<T>>(name, symbol);
    case PlayerKind::SMART:
        if (make_smart) return make_smart();
        return std::make_shared<bgf::RandomPlayer<T>>(name, symbol);   // no smart AI written for this game
    default:
        return std::make_shared<bgf::Player<T>>(name, symbol, bgf::PlayerType::HUMAN);
    }
}

// -----------------------------------------------------------------------------
// screen_of<T, AdapterT>() : builds a "factory" - a function that creates the
// screen for one game. T is the cell type (char or int), AdapterT is the game's
// adapter class. The menu calls the factory when you press Start.
// -----------------------------------------------------------------------------
template <typename T, typename AdapterT>
ScreenFactory screen_of() {
    return [](const GameSetup& setup) -> std::unique_ptr<GameScreen> {
        return std::make_unique<BoardScreen<T>>(std::make_shared<AdapterT>(), setup);
    };
}
