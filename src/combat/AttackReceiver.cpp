#include "combat/AttackReceiver.h"

#include <algorithm>

#include "combat/AttackStrategy.h"
#include "core/Character.h"
#include "core/Enemy.h"
#include "core/GameRules.h"
#include "ui/ConsoleUI.h"

AttackReceiver::AttackReceiver(
    std::unique_ptr<Enemy>& enemy,
    std::unique_ptr<Character>& character,
    std::unique_ptr<AttackStrategy>& strategy,
    int& hp,
    int& level,
    int& xp,
    int& elixirTurns,
    bool& defeated,
    ConsoleUI& ui)
    : enemy_(enemy),
      character_(character),
      strategy_(strategy),
      hp_(hp),
      level_(level),
      xp_(xp),
      elixirTurns_(elixirTurns),
      defeated_(defeated),
      ui_(ui)
{
}

void AttackReceiver::attack()
{
    if (defeated_)
    {
        return;
    }

    if (!enemy_ || !enemy_->isAlive())
    {
        ui_.showNoEnemy();
        return;
    }

    Stats effective = character_->getStats();
    if (elixirTurns_ > 0)
    {
        effective.attack += GameRules::elixirBonus;
    }

    const int damage = std::max(1, strategy_->calculateDamage(effective) - enemy_->getDefense());
    enemy_->takeDamage(damage);
    ui_.showAttack(enemy_->getName(), damage, enemy_->getHp());

    if (elixirTurns_ > 0)
    {
        --elixirTurns_;
        if (elixirTurns_ == 0)
        {
            ui_.showElixirExpired();
        }
    }

    if (!enemy_->isAlive())
    {
        ui_.showEnemyDefeated(enemy_->getName());
        const int xp = enemy_->getXp();
        enemy_.reset();
        gainXp(xp);
        return;
    }

    const int enemyDamage = std::max(1, enemy_->getAttack() - character_->getStats().defense);
    hp_ -= enemyDamage;
    if (hp_ < 0)
    {
        hp_ = 0;
    }
    ui_.showEnemyAttack(enemy_->getName(), enemyDamage, hp_);
    if (hp_ == 0)
    {
        defeated_ = true;
    }
}

void AttackReceiver::gainXp(const int amount)
{
    xp_ += amount;
    ui_.showXpGained(amount, xp_, GameRules::baseXpNeeded * level_);

    while (xp_ >= GameRules::baseXpNeeded * level_)
    {
        xp_ -= GameRules::baseXpNeeded * level_;
        ++level_;

        Stats& stats = character_->getStats();
        stats.maxHp += 10;
        hp_ = std::min(stats.maxHp, hp_ + 10);
        stats.attack += 2;
        stats.defense += 1;
        ui_.showLevelUp(level_, stats.maxHp, stats.attack, stats.defense);
    }
}
