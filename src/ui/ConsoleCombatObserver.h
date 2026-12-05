#pragma once

#include "combat/CombatObserver.h"

class ConsoleUI;

class ConsoleCombatObserver final : public CombatObserver
{
public:
    explicit ConsoleCombatObserver(ConsoleUI& ui);
    void onCombatEvent(const CombatEvent& event) override;

private:
    ConsoleUI& ui_;
};
