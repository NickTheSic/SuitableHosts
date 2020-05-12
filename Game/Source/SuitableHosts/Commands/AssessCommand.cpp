#include "AssessCommand.h"
#include "Command.h"
#include "../Level/Region.h"
#include "../Base/SHPlayerController.h"

AssessCommand::AssessCommand(ARegion* region)
{
    Region = region;
}

Command* AssessCommand::execute(UObject* executing_object, unsigned int tick_frame) {
    Cast<ASHPlayerController>(executing_object)->PerformAssess(Region);
    TickFrame = tick_frame;
    ExecutingObject = executing_object;

    return this;
}