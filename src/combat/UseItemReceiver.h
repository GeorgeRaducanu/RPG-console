#pragma once

#include <memory>
#include <string>

#include "core/Inventory.h"

class Character;
class ConsoleUI;

class UseItemReceiver
{
public:
    UseItemReceiver(
        Inventory& inventory,
        std::unique_ptr<Character>& character,
        int& hp,
        int& elixirTurns,
        bool& inputEnded,
        ConsoleUI& ui);

    void useItem();

private:
    void useItemByName(const std::string& item);

    Inventory& inventory_;
    std::unique_ptr<Character>& character_;
    int& hp_;
    int& elixirTurns_;
    bool& inputEnded_;
    ConsoleUI& ui_;
};
