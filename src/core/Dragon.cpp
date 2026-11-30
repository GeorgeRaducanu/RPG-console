#include "core/Dragon.h"

const char* Dragon::getName() const
{
    return "Dragon";
}

int Dragon::getHp() const
{
    return hp_;
}

int Dragon::getAttack() const
{
    return 12;
}

int Dragon::getDefense() const
{
    return 3;
}

int Dragon::getXp() const
{
    return 60;
}

void Dragon::takeDamage(const int damage)
{
    hp_ -= damage;
    if (hp_ < 0)
    {
        hp_ = 0;
    }
}

bool Dragon::isAlive() const
{
    return hp_ > 0;
}
