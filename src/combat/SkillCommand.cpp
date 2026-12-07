#include "combat/SkillCommand.h"

#include "combat/AttackReceiver.h"

SkillCommand::SkillCommand(AttackReceiver& receiver)
    : receiver_(receiver)
{
}

void SkillCommand::execute()
{
    receiver_.useSkill();
}
