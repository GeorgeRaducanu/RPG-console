#include "combat/UseItemReceiver.h"

#include <algorithm>
#include <vector>

#include "core/Character.h"
#include "core/GameRules.h"
#include "ui/ConsoleUI.h"

UseItemReceiver::UseItemReceiver(
    Inventory& inventory,
    std::unique_ptr<Character>& character,
    int& hp,
    int& elixirTurns,
    bool& inputEnded,
    ConsoleUI& ui)
    : inventory_(inventory),
      character_(character),
      hp_(hp),
      elixirTurns_(elixirTurns),
      inputEnded_(inputEnded),
      ui_(ui)
{
}

void UseItemReceiver::useItem()
{
    const std::vector<std::string> items = inventory_.getNames();
    if (items.empty())
    {
        ui_.showInventory(items);
        return;
    }

    ui_.showItemMenu(items);

    int choice = 0;
    const ConsoleUI::InputResult result = ui_.readChoice(choice);
    if (result == ConsoleUI::InputResult::EndOfInput)
    {
        inputEnded_ = true;
        return;
    }

    if (result == ConsoleUI::InputResult::Invalid ||
        choice < 0 || choice > static_cast<int>(items.size()))
    {
        ui_.showInvalidChoice();
        return;
    }

    if (choice == 0)
    {
        return;
    }

    useItemByName(items[static_cast<std::size_t>(choice - 1)]);
}

void UseItemReceiver::useItemByName(const std::string& item)
{
    Stats& stats = character_->getStats();

    if (item == "Potion")
    {
        if (hp_ == stats.maxHp)
        {
            ui_.showItemAtFullHealth();
            return;
        }

        const int oldHp = hp_;
        hp_ = std::min(stats.maxHp, hp_ + GameRules::potionHeal);
        inventory_.removeFirst("Potion");
        ui_.showItemUsed("Potion", hp_ - oldHp, hp_);
        return;
    }

    if (item == "Sword")
    {
        stats.attack += GameRules::swordBonus;
        inventory_.removeFirst("Sword");
        ui_.showSwordEquipped(GameRules::swordBonus, stats.attack);
        return;
    }

    if (item == "Elixir")
    {
        if (elixirTurns_ > 0)
        {
            ui_.showElixirAlreadyActive();
            return;
        }

        elixirTurns_ = GameRules::elixirDuration;
        inventory_.removeFirst("Elixir");
        ui_.showElixirUsed(GameRules::elixirBonus, GameRules::elixirDuration);
        return;
    }

    ui_.showUnknownItem(item.c_str());
}
