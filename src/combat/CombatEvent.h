#pragma once

#include <string>
#include <variant>

struct NoEnemyEvent
{
};

struct PlayerAttackEvent
{
    std::string enemy;
    int damage;
    int remainingHp;
};

struct EnemyAttackEvent
{
    std::string enemy;
    int damage;
    int remainingHp;
};

struct PlayerDefeatedEvent
{
};

struct EnemyDefeatedEvent
{
    std::string enemy;
};

struct XpGainedEvent
{
    int amount;
    int xp;
    int xpNeeded;
};

struct LevelUpEvent
{
    int level;
    int maxHp;
    int attack;
    int defense;
};

struct ElixirExpiredEvent
{
};

using CombatEvent = std::variant<
    NoEnemyEvent,
    PlayerAttackEvent,
    EnemyAttackEvent,
    PlayerDefeatedEvent,
    EnemyDefeatedEvent,
    XpGainedEvent,
    LevelUpEvent,
    ElixirExpiredEvent>;
