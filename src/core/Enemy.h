#pragma once

class Enemy
{
public:
    virtual ~Enemy() = default;
    virtual const char* getName() const = 0;
    virtual int getHp() const = 0;
    virtual int getAttack() const = 0;
    virtual int getDefense() const = 0;
    virtual int getXp() const = 0;
    virtual void takeDamage(int damage) = 0;
    virtual bool isAlive() const = 0;

    // End-of-turn effects (e.g. poison added by a decorator).
    // Returns the damage the enemy took from them.
    virtual int applyTurnEffects()
    {
        return 0;
    }
};
