#pragma once

#include <memory>

#include "combat/CombatSubject.h"

class AttackStrategy;
class Character;
class Enemy;

class AttackReceiver : public CombatSubject
{
public:
    AttackReceiver(
        std::unique_ptr<Enemy>& enemy,
        std::unique_ptr<Character>& character,
        std::unique_ptr<AttackStrategy>& strategy,
        int& hp,
        int& level,
        int& xp,
        int& elixirTurns,
        bool& defeated);

    void attack();

private:
    void gainXp(int amount);

    std::unique_ptr<Enemy>& enemy_;
    std::unique_ptr<Character>& character_;
    std::unique_ptr<AttackStrategy>& strategy_;
    int& hp_;
    int& level_;
    int& xp_;
    int& elixirTurns_;
    bool& defeated_;
};
