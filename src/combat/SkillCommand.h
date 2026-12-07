#pragma once

#include "combat/Command.h"

class AttackReceiver;

class SkillCommand : public Command
{
public:
    explicit SkillCommand(AttackReceiver& receiver);
    void execute() override;

private:
    AttackReceiver& receiver_;
};
