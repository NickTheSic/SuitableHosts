#include "StartEnableMutationCommand.h"
#include "Command.h"
#include "../Mutations/MutationComponent.h"

StartEnableMutationCommand::StartEnableMutationCommand(UMutationComponent* mutation)
{
    Mutation = mutation;
}

Command* StartEnableMutationCommand::execute(UObject* executing_object, unsigned int tick_frame) {
    Mutation->StartEnable();
    TickFrame = tick_frame;
    ExecutingObject = executing_object;

    return this;
}