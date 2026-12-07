#include "ui/ConsoleCombatObserver.h"

#include <type_traits>
#include <variant>

#include "ui/ConsoleUI.h"

ConsoleCombatObserver::ConsoleCombatObserver(ConsoleUI& ui)
    : ui_(ui)
{
}

void ConsoleCombatObserver::onCombatEvent(const CombatEvent& event)
{
    std::visit(
        [this](const auto& value)
        {
            using Event = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<Event, NoEnemyEvent>)
            {
                ui_.showNoEnemy();
            }
            else if constexpr (std::is_same_v<Event, PlayerAttackEvent>)
            {
                ui_.showAttack(
                    value.enemy.c_str(), value.damage, value.remainingHp);
            }
            else if constexpr (std::is_same_v<Event, EnemyAttackEvent>)
            {
                ui_.showEnemyAttack(
                    value.enemy.c_str(), value.damage, value.remainingHp);
            }
            else if constexpr (std::is_same_v<Event, PlayerDefeatedEvent>)
            {
                // EndState owns the existing game-over presentation.
            }
            else if constexpr (std::is_same_v<Event, EnemyDefeatedEvent>)
            {
                ui_.showEnemyDefeated(value.enemy.c_str());
            }
            else if constexpr (std::is_same_v<Event, XpGainedEvent>)
            {
                ui_.showXpGained(value.amount, value.xp, value.xpNeeded);
            }
            else if constexpr (std::is_same_v<Event, LevelUpEvent>)
            {
                ui_.showLevelUp(
                    value.level,
                    value.maxHp,
                    value.maxMp,
                    value.attack,
                    value.defense);
            }
            else if constexpr (std::is_same_v<Event, ElixirExpiredEvent>)
            {
                ui_.showElixirExpired();
            }
            else if constexpr (std::is_same_v<Event, SkillUsedEvent>)
            {
                ui_.showSkillUsed(value.skill.c_str(), value.cost, value.mp);
            }
            else if constexpr (std::is_same_v<Event, NotEnoughMpEvent>)
            {
                ui_.showNotEnoughMp(value.skill.c_str(), value.cost, value.mp);
            }
            else if constexpr (std::is_same_v<Event, PoisonAppliedEvent>)
            {
                ui_.showPoisonApplied(value.enemy.c_str(), value.turns);
            }
            else if constexpr (std::is_same_v<Event, PoisonTickEvent>)
            {
                ui_.showPoisonTick(
                    value.enemy.c_str(), value.damage, value.remainingHp);
            }
            else
            {
                static_assert(
                    std::is_same_v<Event, void>, "Unhandled combat event");
            }
        },
        event);
}
