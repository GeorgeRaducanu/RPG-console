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
    int maxMp;
    int attack;
    int defense;
};

struct ElixirExpiredEvent
{
};

struct SkillUsedEvent
{
    std::string skill;
    int cost;
    int mp;
};

struct NotEnoughMpEvent
{
    std::string skill;
    int cost;
    int mp;
};

struct PoisonAppliedEvent
{
    std::string enemy;
    int turns;
};

struct PoisonTickEvent
{
    std::string enemy;
    int damage;
    int remainingHp;
};

using CombatEvent = std::variant<
    NoEnemyEvent,
    PlayerAttackEvent,
    EnemyAttackEvent,
    PlayerDefeatedEvent,
    EnemyDefeatedEvent,
    XpGainedEvent,
    LevelUpEvent,
    ElixirExpiredEvent,
    SkillUsedEvent,
    NotEnoughMpEvent,
    PoisonAppliedEvent,
    PoisonTickEvent>;
