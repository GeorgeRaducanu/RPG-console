#include "combat/FireballSkill.h"

const char* FireballSkill::getName() const
{
    return "Fireball";
}

int FireballSkill::getCost() const
{
    return 10;
}

int FireballSkill::calculateDamage(
    const int attackPower,
    const int /*enemyDefense*/) const
{
    // Magic damage ignores enemy DEF.
    return attackPower * 2;
}
