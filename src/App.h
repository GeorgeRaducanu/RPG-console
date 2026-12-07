#pragma once

#include <memory>
#include <iosfwd>

#include "core/Character.h"
#include "core/Enemy.h"
#include "core/Inventory.h"
#include "combat/AttackReceiver.h"
#include "combat/Command.h"
#include "combat/AttackStrategy.h"
#include "combat/SkillStrategy.h"
#include "combat/UseItemReceiver.h"
#include "factory/character/CharacterFactory.h"
#include "ui/ConsoleCombatObserver.h"
#include "ui/ConsoleUI.h"

class App
{
public:
    App(std::istream& input, std::ostream& output);
    ~App();
    int run();

private:
    class State;
    class MainMenuState;
    class ClassSelectionState;
    class ExplorationState;
    class BattleState;
    class EndState;

    static constexpr int totalRooms_ = 8;

    std::unique_ptr<State> handleClassSelection();
    std::unique_ptr<State> handleExplorationTurn(bool inBattle);
    void showStatus() const;
    void showInventory() const;
    void advanceRoom();
    void fleeEnemy();
    std::unique_ptr<State> stateAfterCombatAction();
    int currentAttack() const;
    int xpNeeded() const;

    std::unique_ptr<State> state_;
    int room_ = 0;
    std::unique_ptr<CharacterFactory> characterFactory_;
    std::unique_ptr<Character> character_;
    std::unique_ptr<Enemy> enemy_;
    std::unique_ptr<AttackStrategy> attackStrategy_;
    std::unique_ptr<SkillStrategy> skillStrategy_;
    Inventory inventory_;
    int hp_ = 0;
    int level_ = 1;
    int xp_ = 0;
    int elixirTurns_ = 0;
    bool inputEnded_ = false;
    bool defeated_ = false;
    bool won_ = false;
    ConsoleUI ui_;
    ConsoleCombatObserver combatObserver_;
    AttackReceiver attackReceiver_;
    std::unique_ptr<Command> attackCommand_;
    std::unique_ptr<Command> skillCommand_;
    UseItemReceiver useItemReceiver_;
    std::unique_ptr<Command> useItemCommand_;
};
