#include "InfestCommand.h"
#include "Command.h"
#include "../Level/Region.h"
#include "../Base/SHPlayerController.h"

InfestCommand::InfestCommand(ARegion* source_region, ARegion* target_region)
{
    SourceRegion = source_region;
    TargetRegion = target_region;
}

Command* InfestCommand::execute(UObject* executing_object, unsigned int tick_frame) {
    Cast<ASHPlayerController>(executing_object)->PerformInfest(SourceRegion, TargetRegion);
    TickFrame = tick_frame;
    ExecutingObject = executing_object;

    return this;
}