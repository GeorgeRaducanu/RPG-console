#pragma once

class SkillStrategy
{
public:
    virtual ~SkillStrategy() = default;
    virtual const char* getName() const = 0;
    virtual int getCost() const = 0;
    virtual int calculateDamage(int attackPower, int enemyDefense) const = 0;
    virtual bool appliesPoison() const
    {
        return false;
    }
};
