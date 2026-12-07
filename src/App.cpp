#include "App.h"

#include "core/GameRules.h"

#include "factory/character/ArcherFactory.h"
#include "factory/enemy/DragonFactory.h"
#include "factory/enemy/GoblinFactory.h"
#include "factory/character/MageFactory.h"
#include "factory/enemy/OrcFactory.h"
#include "factory/character/WarriorFactory.h"
#include "factory/item/ElixirFactory.h"
#include "factory/item/PotionFactory.h"
#include "factory/item/SwordFactory.h"
#include "combat/AttackBonusDecorator.h"
#include "combat/MagicAttackStrategy.h"
#include "combat/MeleeAttackStrategy.h"
#include "combat/RangedAttackStrategy.h"
#include "combat/AttackCommand.h"
#include "combat/FireballSkill.h"
#include "combat/PoisonArrowSkill.h"
#include "combat/PowerStrikeSkill.h"
#include "combat/SkillCommand.h"
#include "combat/UseItemCommand.h"

class App::State
{
public:
    virtual ~State() = default;
    virtual std::unique_ptr<State> handle(App& app) = 0;
};

class App::ClassSelectionState final : public App::State
{
public:
    std::unique_ptr<App::State> handle(App& app) override
    {
        return app.handleClassSelection();
    }
};

class App::MainMenuState final : public App::State
{
public:
    std::unique_ptr<App::State> handle(App& app) override
    {
        app.ui_.showMainMenu();

        int choice = 0;
        const ConsoleUI::InputResult result = app.ui_.readChoice(choice);
        if (result == ConsoleUI::InputResult::EndOfInput)
        {
            app.ui_.showInputEnded();
            return nullptr;
        }
        if (result == ConsoleUI::InputResult::Invalid)
        {
            app.ui_.showInvalidChoice();
            return std::make_unique<MainMenuState>();
        }

        if (choice == 1)
        {
            return std::make_unique<ClassSelectionState>();
        }
        if (choice == 2)
        {
            return nullptr;
        }

        app.ui_.showInvalidChoice();
        return std::make_unique<MainMenuState>();
    }
};

class App::ExplorationState final : public App::State
{
public:
    std::unique_ptr<App::State> handle(App& app) override
    {
        return app.handleExplorationTurn(false);
    }
};

class App::BattleState final : public App::State
{
public:
    std::unique_ptr<App::State> handle(App& app) override
    {
        return app.handleExplorationTurn(true);
    }
};

class App::EndState final : public App::State
{
public:
    std::unique_ptr<App::State> handle(App& app) override
    {
        if (app.won_)
        {
            app.ui_.showVictory();
        }
        else if (app.defeated_)
        {
            app.ui_.showGameOver();
        }

        return std::make_unique<MainMenuState>();
    }
};

App::App(std::istream& input, std::ostream& output)
    : ui_(input, output),
      combatObserver_(ui_),
      attackReceiver_(
          enemy_,
          character_,
          attackStrategy_,
          skillStrategy_,
          hp_,
          level_,
          xp_,
          elixirTurns_,
          defeated_),
      attackCommand_(std::make_unique<AttackCommand>(attackReceiver_)),
      skillCommand_(std::make_unique<SkillCommand>(attackReceiver_)),
      useItemReceiver_(inventory_, character_, hp_, elixirTurns_, inputEnded_, ui_),
      useItemCommand_(std::make_unique<UseItemCommand>(useItemReceiver_))
{
    attackReceiver_.attachObserver(combatObserver_);
}

App::~App()
{
    attackReceiver_.detachObserver(combatObserver_);
}

int App::run()
{
    ui_.showTitle();
    state_ = std::make_unique<MainMenuState>();

    while (state_)
    {
        std::unique_ptr<State> nextState = state_->handle(*this);
        state_.swap(nextState);
    }

    return 0;
}

std::unique_ptr<App::State> App::handleClassSelection()
{
    ui_.showClassMenu();

    int choice = 0;
    const ConsoleUI::InputResult result = ui_.readChoice(choice);
    if (result == ConsoleUI::InputResult::EndOfInput)
    {
        ui_.showInputEnded();
        return nullptr;
    }
    if (result == ConsoleUI::InputResult::Invalid ||
        choice < 1 || choice > 3)
    {
        ui_.showInvalidChoice();
        return std::make_unique<ClassSelectionState>();
    }

    switch (choice)
    {
    case 1:
        characterFactory_ = std::make_unique<WarriorFactory>();
        attackStrategy_ = std::make_unique<MeleeAttackStrategy>();
        skillStrategy_ = std::make_unique<PowerStrikeSkill>();
        break;
    case 2:
        characterFactory_ = std::make_unique<MageFactory>();
        attackStrategy_ = std::make_unique<MagicAttackStrategy>();
        skillStrategy_ = std::make_unique<FireballSkill>();
        break;
    case 3:
        characterFactory_ = std::make_unique<ArcherFactory>();
        attackStrategy_ = std::make_unique<RangedAttackStrategy>();
        skillStrategy_ = std::make_unique<PoisonArrowSkill>();
        break;
    }

    room_ = 0;
    enemy_.reset();
    inventory_.clear();
    defeated_ = false;
    won_ = false;
    level_ = 1;
    xp_ = 0;
    elixirTurns_ = 0;
    inputEnded_ = false;
    character_ = characterFactory_->create();
    hp_ = character_->getStats().maxHp;
    ui_.showClassSelected(character_->getClassName());
    return std::make_unique<ExplorationState>();
}

std::unique_ptr<App::State> App::handleExplorationTurn(const bool inBattle)
{
    const auto currentState = [inBattle]() -> std::unique_ptr<State>
    {
        if (inBattle)
        {
            return std::make_unique<BattleState>();
        }
        return std::make_unique<ExplorationState>();
    };

    if (won_ || defeated_)
    {
        return std::make_unique<EndState>();
    }

    ui_.showExplorationMenu();

    int choice = 0;
    const ConsoleUI::InputResult result = ui_.readChoice(choice);
    if (result == ConsoleUI::InputResult::EndOfInput)
    {
        ui_.showInputEnded();
        return nullptr;
    }
    if (result == ConsoleUI::InputResult::Invalid)
    {
        ui_.showInvalidChoice();
        return currentState();
    }

    if (choice == 1)
    {
        advanceRoom();
        if (enemy_ && enemy_->isAlive())
        {
            return std::make_unique<BattleState>();
        }
        return std::make_unique<ExplorationState>();
    }

    if (choice == 2)
    {
        showInventory();
        return currentState();
    }

    if (choice == 3)
    {
        showStatus();
        return currentState();
    }

    if (choice == 4)
    {
        return std::make_unique<MainMenuState>();
    }

    if (choice == 5)
    {
        attackCommand_->execute();
        return stateAfterCombatAction();
    }

    if (choice == 6)
    {
        useItemCommand_->execute();
        if (inputEnded_)
        {
            ui_.showInputEnded();
            return nullptr;
        }
        return currentState();
    }

    if (choice == 7)
    {
        fleeEnemy();
        if (enemy_ && enemy_->isAlive())
        {
            return std::make_unique<BattleState>();
        }
        return std::make_unique<ExplorationState>();
    }

    if (choice == 8)
    {
        skillCommand_->execute();
        return stateAfterCombatAction();
    }

    ui_.showInvalidChoice();
    return currentState();
}

std::unique_ptr<App::State> App::stateAfterCombatAction()
{
    if (room_ == totalRooms_ && !enemy_ && !defeated_)
    {
        won_ = true;
    }
    if (won_ || defeated_)
    {
        return std::make_unique<EndState>();
    }
    if (enemy_ && enemy_->isAlive())
    {
        return std::make_unique<BattleState>();
    }
    return std::make_unique<ExplorationState>();
}

void App::advanceRoom()
{
    if (enemy_ && enemy_->isAlive())
    {
        ui_.showEnemyBlocksPath(enemy_->getName());
        return;
    }

    if (room_ >= totalRooms_)
    {
        return;
    }

    ++room_;
    enemy_.reset();
    ui_.showRoom(room_);

    switch (room_)
    {
    case 1:
    {
        GoblinFactory factory;
        enemy_ = factory.create();
        break;
    }
    case 2:
        ui_.showEmptyRoom();
        return;
    case 3:
    {
        PotionFactory factory;
        inventory_.add(factory.create());
        ui_.showItemFound("Potion");
        return;
    }
    case 4:
    {
        OrcFactory factory;
        enemy_ = factory.create();
        break;
    }
    case 5:
    {
        SwordFactory factory;
        inventory_.add(factory.create());
        ui_.showItemFound("Sword");
        return;
    }
    case 6:
    {
        GoblinFactory factory;
        enemy_ = factory.create();
        break;
    }
    case 7:
    {
        ElixirFactory factory;
        inventory_.add(factory.create());
        ui_.showItemFound("Elixir");
        return;
    }
    case 8:
    {
        DragonFactory factory;
        enemy_ = factory.create();
        break;
    }
    }

    ui_.showEnemyAppeared(enemy_->getName(), enemy_->getHp());
}

void App::fleeEnemy()
{
    if (!enemy_ || !enemy_->isAlive())
    {
        ui_.showNoEnemy();
        return;
    }

    if (room_ == totalRooms_)
    {
        ui_.showCannotFlee(enemy_->getName());
        return;
    }

    ui_.showFled(enemy_->getName());
    enemy_.reset();
}

void App::showInventory() const
{
    ui_.showInventory(inventory_.getNames());
}

int App::currentAttack() const
{
    if (elixirTurns_ > 0)
    {
        const AttackBonusDecorator elixirDecorator(
            *attackStrategy_, GameRules::elixirBonus);
        return elixirDecorator.calculateDamage(character_->getStats());
    }
    return attackStrategy_->calculateDamage(character_->getStats());
}

int App::xpNeeded() const
{
    return GameRules::baseXpNeeded * level_;
}

void App::showStatus() const
{
    const Stats& stats = character_->getStats();
    ui_.showStatus(
        character_->getClassName(),
        level_,
        hp_,
        stats.maxHp,
        stats.mp,
        stats.maxMp,
        currentAttack(),
        stats.defense,
        xp_,
        xpNeeded(),
        elixirTurns_);
}
