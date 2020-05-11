#pragma once

#include "CoreMinimal.h"
#include "Command.h"

class StartEnableMutationCommand : public Command
{
public:
    StartEnableMutationCommand(class UMutation* mutation);
    virtual Command* execute(UObject* executing_object, unsigned int tick_frame) override;
private:
    UMutation* Mutation;
};
