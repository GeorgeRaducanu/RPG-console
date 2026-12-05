#pragma once

#include "combat/CombatEvent.h"

class CombatObserver
{
public:
    virtual ~CombatObserver() = default;
    virtual void onCombatEvent(const CombatEvent& event) = 0;
};
