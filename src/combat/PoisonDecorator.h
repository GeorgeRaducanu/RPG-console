#pragma once

#include <memory>

#include "core/Enemy.h"

// Decorator: wraps an Enemy and adds a poison effect that deals damage at
// the end of each turn. All other behaviour is delegated to the wrapped enemy.
class PoisonDecorator final : public Enemy
{
public:
    PoisonDecorator(std::unique_ptr<Enemy> wrappedEnemy, int damage, int turns);

    const char* getName() const override;
    int getHp() const override;
    int getAttack() const override;
    int getDefense() const override;
    int getXp() const override;
    void takeDamage(int damage) override;
    bool isAlive() const override;
    int applyTurnEffects() override;

    void resetDuration(int turns);

private:
    std::unique_ptr<Enemy> wrappedEnemy_;
    int damage_;
    int turnsLeft_;
};
