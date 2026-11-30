#include "core/Orc.h"

const char* Orc::getName() const
{
    return "Orc";
}

int Orc::getHp() const
{
    return hp_;
}

int Orc::getAttack() const
{
    return 8;
}

int Orc::getDefense() const
{
    return 2;
}

int Orc::getXp() const
{
    return 35;
}

void Orc::takeDamage(const int damage)
{
    hp_ -= damage;
    if (hp_ < 0)
    {
        hp_ = 0;
    }
}

bool Orc::isAlive() const
{
    return hp_ > 0;
}
