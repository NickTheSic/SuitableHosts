#pragma once

#include "CoreMinimal.h"
#include "Command.h"

class ARegion;

class AbsorbCommand : public Command
{
public:
    AbsorbCommand(ARegion* source_region, ARegion* target_region);
    virtual Command* execute(UObject* executing_object, unsigned int tick_frame) override;
private:
    ARegion* SourceRegion;
    ARegion* TargetRegion;
};
