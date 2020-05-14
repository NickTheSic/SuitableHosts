#include "AssessCommand.h"
#include "Command.h"
#include "../Level/Region.h"
#include "../Base/SHPlayerPawn.h"

AssessCommand::AssessCommand(ARegion* region)
{
    Region = region;
}

Command* AssessCommand::execute(UObject* executing_object, unsigned int tick_frame) {
    TickFrame = tick_frame;
    ExecutingObject = executing_object;


    Cast<ASHPlayerPawn>(executing_object)->PerformAssess(Region);

    return this;
}