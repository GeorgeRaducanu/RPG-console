#include "core/Warrior.h"

Character::Class Warrior::getClass() const
{
    return Class::Warrior;
}

Stats& Warrior::getStats()
{
    return stats_;
}

const char* Warrior::getClassName() const
{
    return "Warrior";
}
