#pragma once

#include "combat/SkillStrategy.h"

class PowerStrikeSkill final : public SkillStrategy
{
public:
    const char* getName() const override;
    int getCost() const override;
    int calculateDamage(int attackPower, int enemyDefense) const override;
};
