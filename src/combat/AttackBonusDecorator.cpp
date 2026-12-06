#include "combat/AttackBonusDecorator.h"

AttackBonusDecorator::AttackBonusDecorator(
    const AttackStrategy& wrappedStrategy,
    const int attackBonus)
    : wrappedStrategy_(wrappedStrategy),
      attackBonus_(attackBonus)
{
}

int AttackBonusDecorator::calculateDamage(const Stats& stats) const
{
    Stats enhancedStats = stats;
    enhancedStats.attack += attackBonus_;
    return wrappedStrategy_.calculateDamage(enhancedStats);
}
