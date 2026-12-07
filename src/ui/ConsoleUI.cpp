#include "ui/ConsoleUI.h"

#include <iostream>
#include <sstream>
#include <string>

ConsoleUI::ConsoleUI(std::istream& input, std::ostream& output)
    : input_(input), output_(output)
{
}

void ConsoleUI::showTitle() const
{
    output_ << "=== Dungeon of Echoes ===" << '\n';
}

void ConsoleUI::showMainMenu() const
{
    output_ << "1) New Game" << '\n'
            << "2) Quit" << '\n'
            << "Choose:" << '\n';
}

void ConsoleUI::showClassMenu() const
{
    output_ << "Choose your class:" << '\n'
            << "1) Warrior (HP 120, ATK 15, DEF 8, MP 10)" << '\n'
            << "2) Mage (HP 80, ATK 8, DEF 3, MP 50)" << '\n'
            << "3) Archer (HP 95, ATK 12, DEF 5, MP 20)" << '\n'
            << "Choose:" << '\n';
}

void ConsoleUI::showClassSelected(const char* className) const
{
    output_ << "You chose " << className << "." << '\n';
}

void ConsoleUI::showExplorationMenu() const
{
    output_ << "1) Advance" << '\n'
            << "2) Inventory" << '\n'
            << "3) Status" << '\n'
            << "4) Quit" << '\n'
            << "5) Attack" << '\n'
            << "6) Use Item" << '\n'
            << "7) Flee" << '\n'
            << "8) Skill" << '\n'
            << "Choose:" << '\n';
}

void ConsoleUI::showNoEnemy() const
{
    output_ << "There is no enemy here." << '\n';
}

void ConsoleUI::showEnemyBlocksPath(const char* enemy) const
{
    output_ << "The " << enemy << " blocks your way. Defeat it first." << '\n';
}

void ConsoleUI::showAttack(
    const char* enemy,
    const int damage,
    const int remainingHp) const
{
    output_ << "You attack the " << enemy << " for " << damage
            << " damage. (HP " << remainingHp << ")" << '\n';
}

void ConsoleUI::showEnemyDefeated(const char* enemy) const
{
    output_ << enemy << " defeated!" << '\n';
}

void ConsoleUI::showEnemyAttack(const char* enemy, const int damage, const int remainingHp) const
{
    output_ << "The " << enemy << " hits you for " << damage
            << " damage. (HP " << remainingHp << ")" << '\n';
}

void ConsoleUI::showPlayerDefeated() const
{
    output_ << "You were defeated." << '\n';
}

void ConsoleUI::showFled(const char* enemy) const
{
    output_ << "You flee from the " << enemy << "." << '\n';
}

void ConsoleUI::showCannotFlee(const char* enemy) const
{
    output_ << "You cannot flee from the " << enemy << "!" << '\n';
}

void ConsoleUI::showXpGained(const int amount, const int xp, const int xpNeeded) const
{
    output_ << "You gained " << amount << " XP. (XP " << xp << '/'
            << xpNeeded << ")" << '\n';
}

void ConsoleUI::showLevelUp(
    const int level,
    const int maxHp,
    const int maxMp,
    const int attack,
    const int defense) const
{
    output_ << "Level up! You are now Lv " << level << ". (Max HP "
            << maxHp << " | Max MP " << maxMp << " | ATK " << attack
            << " | DEF " << defense << ")" << '\n'
            << "Your MP is fully restored." << '\n';
}

void ConsoleUI::showSkillUsed(const char* skill, const int cost, const int mp) const
{
    output_ << "You use " << skill << "! (-" << cost << " MP, MP " << mp
            << ")" << '\n';
}

void ConsoleUI::showNotEnoughMp(const char* skill, const int cost, const int mp) const
{
    output_ << "Not enough MP for " << skill << ". (needs " << cost
            << ", you have " << mp << ")" << '\n';
}

void ConsoleUI::showPoisonApplied(const char* enemy, const int turns) const
{
    output_ << "The " << enemy << " is poisoned for " << turns << " turns."
            << '\n';
}

void ConsoleUI::showPoisonTick(
    const char* enemy,
    const int damage,
    const int remainingHp) const
{
    output_ << "Poison deals " << damage << " damage to the " << enemy
            << ". (HP " << remainingHp << ")" << '\n';
}

void ConsoleUI::showVictory() const
{
    output_ << "=== VICTORY ===" << '\n'
            << "The Dragon is slain. You escape the Dungeon of Echoes!"
            << '\n';
}

void ConsoleUI::showGameOver() const
{
    output_ << "=== GAME OVER ===" << '\n'
            << "You were defeated. The dungeon claims another hero."
            << '\n';
}

void ConsoleUI::showItemMenu(const std::vector<std::string>& items) const
{
    output_ << "Use which item?" << '\n';
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        output_ << i + 1 << ") " << items[i] << '\n';
    }
    output_ << "0) Cancel" << '\n'
            << "Choose:" << '\n';
}

void ConsoleUI::showNoItem(const char* item) const
{
    output_ << "You have no " << item << "." << '\n';
}

void ConsoleUI::showUnknownItem(const char* item) const
{
    output_ << "You don't know how to use the " << item << "." << '\n';
}

void ConsoleUI::showItemAtFullHealth() const
{
    output_ << "You are already at full HP." << '\n';
}

void ConsoleUI::showItemUsed(const char* item, const int healed, const int hp) const
{
    output_ << "You used a " << item << " and restored " << healed
            << " HP. (HP " << hp << ")" << '\n';
}

void ConsoleUI::showSwordEquipped(const int bonus, const int attack) const
{
    output_ << "You equip the Sword. ATK +" << bonus << " permanently. (ATK "
            << attack << ")" << '\n';
}

void ConsoleUI::showElixirUsed(const int bonus, const int turns) const
{
    output_ << "You drink the Elixir. ATK +" << bonus << " for the next "
            << turns << " attacks." << '\n';
}

void ConsoleUI::showElixirAlreadyActive() const
{
    output_ << "An Elixir is already active." << '\n';
}

void ConsoleUI::showElixirExpired() const
{
    output_ << "The Elixir's effect fades." << '\n';
}

void ConsoleUI::showRoom(const int room) const
{
    output_ << "--- Room " << room << "/8 ---" << '\n';
}

void ConsoleUI::showEnemyAppeared(const char* enemy, const int hp) const
{
    output_ << "A " << enemy << " appears! (HP " << hp << ")" << '\n';
}

void ConsoleUI::showEmptyRoom() const
{
    output_ << "The room is empty." << '\n';
}

void ConsoleUI::showItemFound(const char* item) const
{
    output_ << "You found a " << item << "." << '\n';
}

void ConsoleUI::showInventory(const std::vector<std::string>& items) const
{
    output_ << "Inventory:" << '\n';
    if (items.empty())
    {
        output_ << "  (empty)" << '\n';
        return;
    }

    for (const std::string& item : items)
    {
        output_ << "- " << item << '\n';
    }
}

void ConsoleUI::showStatus(
    const char* playerClass,
    const int level,
    const int hp,
    const int maxHp,
    const int mp,
    const int maxMp,
    const int attack,
    const int defense,
    const int xp,
    const int xpNeeded,
    const int elixirTurns) const
{
    output_ << "Hero (" << playerClass << ") Lv " << level << " | HP " << hp
            << '/' << maxHp << " | MP " << mp << '/' << maxMp << " | ATK "
            << attack << " | DEF " << defense << " | XP " << xp << '/'
            << xpNeeded << '\n';

    if (elixirTurns > 0)
    {
        output_ << "Effects: Elixir (" << elixirTurns << " attacks left)"
                << '\n';
    }
    else
    {
        output_ << "Effects: none" << '\n';
    }
}

void ConsoleUI::showInvalidChoice() const
{
    output_ << "Invalid choice." << '\n';
}

void ConsoleUI::showInputEnded() const
{
    output_ << "Input ended." << '\n';
}

ConsoleUI::InputResult ConsoleUI::readChoice(int& choice) const
{
    std::string line;
    if (!std::getline(input_, line))
    {
        return InputResult::EndOfInput;
    }

    std::istringstream input(line);
    char extra = '\0';

    const bool parsedInteger = static_cast<bool>(input >> choice);
    if (!parsedInteger)
    {
        return InputResult::Invalid;
    }

    const bool hasExtraInput = static_cast<bool>(input >> extra);
    if (hasExtraInput)
    {
        return InputResult::Invalid;
    }

    return InputResult::Valid;
}
