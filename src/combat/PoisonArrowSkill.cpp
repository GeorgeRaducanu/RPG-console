#include "combat/PoisonArrowSkill.h"

#include <algorithm>

const char* PoisonArrowSkill::getName() const
{
    return "Poison Arrow";
}

int PoisonArrowSkill::getCost() const
{
    return 8;
}

int PoisonArrowSkill::calculateDamage(
    const int attackPower,
    const int enemyDefense) const
{
    return std::max(1, attackPower - enemyDefense);
}
