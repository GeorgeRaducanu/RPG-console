#include "combat/PowerStrikeSkill.h"

#include <algorithm>

const char* PowerStrikeSkill::getName() const
{
    return "Power Strike";
}

int PowerStrikeSkill::getCost() const
{
    return 5;
}

int PowerStrikeSkill::calculateDamage(
    const int attackPower,
    const int enemyDefense) const
{
    // Double attack, enemy DEF still applies.
    return std::max(1, attackPower * 2 - enemyDefense);
}
