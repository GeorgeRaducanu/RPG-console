#include "combat/PoisonDecorator.h"

#include <utility>

PoisonDecorator::PoisonDecorator(
    std::unique_ptr<Enemy> wrappedEnemy,
    const int damage,
    const int turns)
    : wrappedEnemy_(std::move(wrappedEnemy)),
      damage_(damage),
      turnsLeft_(turns)
{
}

const char* PoisonDecorator::getName() const
{
    return wrappedEnemy_->getName();
}

int PoisonDecorator::getHp() const
{
    return wrappedEnemy_->getHp();
}

int PoisonDecorator::getAttack() const
{
    return wrappedEnemy_->getAttack();
}

int PoisonDecorator::getDefense() const
{
    return wrappedEnemy_->getDefense();
}

int PoisonDecorator::getXp() const
{
    return wrappedEnemy_->getXp();
}

void PoisonDecorator::takeDamage(const int damage)
{
    wrappedEnemy_->takeDamage(damage);
}

bool PoisonDecorator::isAlive() const
{
    return wrappedEnemy_->isAlive();
}

int PoisonDecorator::applyTurnEffects()
{
    int total = wrappedEnemy_->applyTurnEffects();
    if (turnsLeft_ > 0 && wrappedEnemy_->isAlive())
    {
        wrappedEnemy_->takeDamage(damage_);
        --turnsLeft_;
        total += damage_;
    }
    return total;
}

void PoisonDecorator::resetDuration(const int turns)
{
    turnsLeft_ = turns;
}
