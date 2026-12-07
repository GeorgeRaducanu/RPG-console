#pragma once

#include "combat/SkillStrategy.h"

class PoisonArrowSkill final : public SkillStrategy
{
public:
    const char* getName() const override;
    int getCost() const override;
    int calculateDamage(int attackPower, int enemyDefense) const override;
    bool appliesPoison() const override;
};
