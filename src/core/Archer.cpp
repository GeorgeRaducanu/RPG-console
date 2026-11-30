#include "core/Archer.h"

Character::Class Archer::getClass() const
{
    return Class::Archer;
}

Stats& Archer::getStats()
{
    return stats_;
}

const char* Archer::getClassName() const
{
    return "Archer";
}
