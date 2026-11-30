#include "core/Mage.h"

Character::Class Mage::getClass() const
{
    return Class::Mage;
}

Stats& Mage::getStats()
{
    return stats_;
}

const char* Mage::getClassName() const
{
    return "Mage";
}
