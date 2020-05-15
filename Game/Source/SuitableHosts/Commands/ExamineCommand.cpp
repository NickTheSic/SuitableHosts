#include "ExamineCommand.h"
#include "Command.h"
#include "../Level/Region.h"
#include "../Base/SHPlayerPawn.h"

ExamineCommand::ExamineCommand(ARegion* region)
{
    Region = region;
}

Command* ExamineCommand::execute(UObject* executing_object, unsigned int tick_frame) {
    TickFrame = tick_frame;
    ExecutingObject = executing_object;


    Cast<ASHPlayerPawn>(executing_object)->PerformExamine(Region);

    return this;
}