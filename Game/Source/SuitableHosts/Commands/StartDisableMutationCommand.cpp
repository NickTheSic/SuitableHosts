#include "StartDisableMutationCommand.h"
#include "Command.h"
#include "../Mutations/MutationComponent.h"

StartDisableMutationCommand::StartDisableMutationCommand(UMutationComponent* mutation)
{
    Mutation = mutation;
}

Command* StartDisableMutationCommand::execute(UObject* executing_object, unsigned int tick_frame) {
    Mutation->StartDisable();
    TickFrame = tick_frame;
    ExecutingObject = executing_object;

    return this;
}