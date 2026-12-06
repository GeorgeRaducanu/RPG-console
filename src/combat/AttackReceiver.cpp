#include "combat/AttackReceiver.h"

#include <algorithm>

#include "combat/AttackBonusDecorator.h"
#include "combat/AttackStrategy.h"
#include "combat/CombatEvent.h"
#include "core/Character.h"
#include "core/Enemy.h"
#include "core/GameRules.h"

AttackReceiver::AttackReceiver(
    std::unique_ptr<Enemy>& enemy,
    std::unique_ptr<Character>& character,
    std::unique_ptr<AttackStrategy>& strategy,
    int& hp,
    int& level,
    int& xp,
    int& elixirTurns,
    bool& defeated)
    : enemy_(enemy),
      character_(character),
      strategy_(strategy),
      hp_(hp),
      level_(level),
      xp_(xp),
      elixirTurns_(elixirTurns),
      defeated_(defeated)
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
        notifyObservers(NoEnemyEvent{});
        return;
    }

    int attackPower = 0;
    if (elixirTurns_ > 0)
    {
        const AttackBonusDecorator elixirDecorator(
            *strategy_, GameRules::elixirBonus);
        attackPower = elixirDecorator.calculateDamage(character_->getStats());
    }
    else
    {
        attackPower = strategy_->calculateDamage(character_->getStats());
    }

    const int damage = std::max(1, attackPower - enemy_->getDefense());
    enemy_->takeDamage(damage);
    notifyObservers(PlayerAttackEvent{
        enemy_->getName(), damage, enemy_->getHp()});

    if (elixirTurns_ > 0)
    {
        --elixirTurns_;
        if (elixirTurns_ == 0)
        {
            notifyObservers(ElixirExpiredEvent{});
        }
    }

    if (!enemy_->isAlive())
    {
        notifyObservers(EnemyDefeatedEvent{enemy_->getName()});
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
    notifyObservers(EnemyAttackEvent{
        enemy_->getName(), enemyDamage, hp_});
    if (hp_ == 0)
    {
        defeated_ = true;
        notifyObservers(PlayerDefeatedEvent{});
    }
}

void AttackReceiver::gainXp(const int amount)
{
    xp_ += amount;
    notifyObservers(XpGainedEvent{
        amount, xp_, GameRules::baseXpNeeded * level_});

    while (xp_ >= GameRules::baseXpNeeded * level_)
    {
        xp_ -= GameRules::baseXpNeeded * level_;
        ++level_;

        Stats& stats = character_->getStats();
        stats.maxHp += 10;
        hp_ = std::min(stats.maxHp, hp_ + 10);
        stats.attack += 2;
        stats.defense += 1;
        notifyObservers(LevelUpEvent{
            level_, stats.maxHp, stats.attack, stats.defense});
    }
}
