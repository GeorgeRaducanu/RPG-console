#pragma once

#include <algorithm>
#include <vector>

#include "combat/CombatObserver.h"

class CombatSubject
{
public:
    void attachObserver(CombatObserver& observer)
    {
        CombatObserver* const candidate = &observer;
        if (std::find(observers_.begin(), observers_.end(), candidate) ==
            observers_.end())
        {
            observers_.push_back(candidate);
        }
    }

    void detachObserver(CombatObserver& observer)
    {
        CombatObserver* const candidate = &observer;
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), candidate),
            observers_.end());
    }

protected:
    void notifyObservers(const CombatEvent& event) const
    {
        for (CombatObserver* observer : observers_)
        {
            observer->onCombatEvent(event);
        }
    }

private:
    std::vector<CombatObserver*> observers_;
};
