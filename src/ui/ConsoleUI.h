#pragma once

#include <iosfwd>
#include <string>
#include <vector>

class ConsoleUI
{
public:
    ConsoleUI(std::istream& input, std::ostream& output);

    enum class InputResult
    {
        Valid,
        Invalid,
        EndOfInput
    };

    void showTitle() const;
    void showMainMenu() const;
    void showClassMenu() const;
    void showClassSelected(const char* className) const;
    void showExplorationMenu() const;
    void showNoEnemy() const;
    void showEnemyBlocksPath(const char* enemy) const;
    void showAttack(const char* enemy, int damage, int remainingHp) const;
    void showEnemyDefeated(const char* enemy) const;
    void showEnemyAttack(const char* enemy, int damage, int remainingHp) const;
    void showPlayerDefeated() const;
    void showFled(const char* enemy) const;
    void showCannotFlee(const char* enemy) const;
    void showXpGained(int amount, int xp, int xpNeeded) const;
    void showLevelUp(int level, int maxHp, int maxMp, int attack, int defense) const;
    void showSkillUsed(const char* skill, int cost, int mp) const;
    void showNotEnoughMp(const char* skill, int cost, int mp) const;
    void showPoisonApplied(const char* enemy, int turns) const;
    void showPoisonTick(const char* enemy, int damage, int remainingHp) const;
    void showVictory() const;
    void showGameOver() const;
    void showItemMenu(const std::vector<std::string>& items) const;
    void showNoItem(const char* item) const;
    void showUnknownItem(const char* item) const;
    void showItemAtFullHealth() const;
    void showItemUsed(const char* item, int healed, int hp) const;
    void showSwordEquipped(int bonus, int attack) const;
    void showElixirUsed(int bonus, int turns) const;
    void showElixirAlreadyActive() const;
    void showElixirExpired() const;
    void showRoom(int room) const;
    void showEnemyAppeared(const char* enemy, int hp) const;
    void showEmptyRoom() const;
    void showItemFound(const char* item) const;
    void showInventory(const std::vector<std::string>& items) const;
    void showStatus(
        const char* playerClass,
        int level,
        int hp,
        int maxHp,
        int mp,
        int maxMp,
        int attack,
        int defense,
        int xp,
        int xpNeeded,
        int elixirTurns) const;
    void showInvalidChoice() const;
    void showInputEnded() const;
    InputResult readChoice(int& choice) const;

private:
    std::istream& input_;
    std::ostream& output_;
};
