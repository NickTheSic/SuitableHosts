#include "StartEnableMutationCommand.h"
#include "Command.h"
#include "../Mutations/Mutation.h"

StartEnableMutationCommand::StartEnableMutationCommand(UMutation* mutation)
{
    Mutation = mutation;
}

Command* StartEnableMutationCommand::execute(UObject* executing_object, unsigned int tick_frame) {
    Mutation->StartEnable();
    TickFrame = tick_frame;
    ExecutingObject = executing_object;

    return this;
}