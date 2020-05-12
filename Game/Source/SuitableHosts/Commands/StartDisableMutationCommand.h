#pragma once

#include "CoreMinimal.h"
#include "Command.h"

class StartDisableMutationCommand : public Command
{
public:
    StartDisableMutationCommand(class UMutationComponent* mutation);
    virtual Command* execute(UObject* executing_object, unsigned int tick_frame) override;
private:
    UMutationComponent* Mutation;
};
