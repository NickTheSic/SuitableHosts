#include "AbsorbCommand.h"
#include "Command.h"
#include "../Level/Region.h"
#include "../Base/SHPlayerController.h"

AbsorbCommand::AbsorbCommand(ARegion* source_region, ARegion* target_region)
{
    SourceRegion = source_region;
    TargetRegion = target_region;
}

Command* AbsorbCommand::execute(UObject* executing_object, unsigned int tick_frame) {
    Cast<ASHPlayerController>(executing_object)->PerformAbsorb(SourceRegion, TargetRegion);
    TickFrame = tick_frame;
    ExecutingObject = executing_object;

    return this;
}