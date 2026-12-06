#pragma once

#include "combat/AttackStrategy.h"

class AttackBonusDecorator final : public AttackStrategy
{
public:
    AttackBonusDecorator(const AttackStrategy& wrappedStrategy, int attackBonus);

    int calculateDamage(const Stats& stats) const override;

private:
    const AttackStrategy& wrappedStrategy_;
    int attackBonus_;
};
