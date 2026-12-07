#include "combat/AttackReceiver.h"

#include <algorithm>
#include <utility>

#include "combat/AttackBonusDecorator.h"
#include "combat/AttackStrategy.h"
#include "combat/CombatEvent.h"
#include "combat/PoisonDecorator.h"
#include "combat/SkillStrategy.h"
#include "core/Character.h"
#include "core/Enemy.h"
#include "core/GameRules.h"

AttackReceiver::AttackReceiver(
    std::unique_ptr<Enemy>& enemy,
    std::unique_ptr<Character>& character,
    std::unique_ptr<AttackStrategy>& strategy,
    std::unique_ptr<SkillStrategy>& skill,
    int& hp,
    int& level,
    int& xp,
    int& elixirTurns,
    bool& defeated)
    : enemy_(enemy),
      character_(character),
      strategy_(strategy),
      skill_(skill),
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

    dealDamage(std::max(1, currentAttackPower() - enemy_->getDefense()));
    consumeElixirTurn();
    finishTurn();
}

void AttackReceiver::useSkill()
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

    Stats& stats = character_->getStats();
    const SkillStrategy& skill = *skill_;
    const int cost = skill.getCost();
    if (stats.mp < cost)
    {
        notifyObservers(NotEnoughMpEvent{skill.getName(), cost, stats.mp});
        return;
    }

    stats.mp -= cost;
    notifyObservers(SkillUsedEvent{skill.getName(), cost, stats.mp});

    dealDamage(skill.calculateDamage(
        currentAttackPower(), enemy_->getDefense()));
    if (skill.appliesPoison() && enemy_->isAlive())
    {
        applyPoison();
    }

    consumeElixirTurn();
    finishTurn();
}

int AttackReceiver::currentAttackPower() const
{
    if (elixirTurns_ > 0)
    {
        const AttackBonusDecorator elixirDecorator(
            *strategy_, GameRules::elixirBonus);
        return elixirDecorator.calculateDamage(character_->getStats());
    }
    return strategy_->calculateDamage(character_->getStats());
}

void AttackReceiver::dealDamage(const int damage)
{
    enemy_->takeDamage(damage);
    notifyObservers(PlayerAttackEvent{
        enemy_->getName(), damage, enemy_->getHp()});
}

void AttackReceiver::applyPoison()
{
    // Re-poisoning refreshes the duration instead of stacking a second layer.
    if (auto* poisoned = dynamic_cast<PoisonDecorator*>(enemy_.get()))
    {
        poisoned->resetDuration(GameRules::poisonDuration);
    }
    else
    {
        enemy_ = std::make_unique<PoisonDecorator>(
            std::move(enemy_),
            GameRules::poisonDamage,
            GameRules::poisonDuration);
    }

    notifyObservers(PoisonAppliedEvent{
        enemy_->getName(), GameRules::poisonDuration});
}

void AttackReceiver::consumeElixirTurn()
{
    if (elixirTurns_ > 0)
    {
        --elixirTurns_;
        if (elixirTurns_ == 0)
        {
            notifyObservers(ElixirExpiredEvent{});
        }
    }
}

void AttackReceiver::finishTurn()
{
    if (enemy_->isAlive())
    {
        const int effectDamage = enemy_->applyTurnEffects();
        if (effectDamage > 0)
        {
            notifyObservers(PoisonTickEvent{
                enemy_->getName(), effectDamage, enemy_->getHp()});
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
        stats.maxMp += GameRules::levelUpMpBonus;
        stats.mp = stats.maxMp;
        notifyObservers(LevelUpEvent{
            level_, stats.maxHp, stats.maxMp, stats.attack, stats.defense});
    }
}
