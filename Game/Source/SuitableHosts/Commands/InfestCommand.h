#pragma once

#include "CoreMinimal.h"
#include "Command.h"

class ARegion;

class InfestCommand : public Command
{
public:
    InfestCommand(ARegion* source_region, ARegion* target_region, int count = 0);
    virtual Command* execute(UObject* executing_object, unsigned int tick_frame) override;
private:
    ARegion* SourceRegion;
    ARegion* TargetRegion;
    int SymbioteCount;
};
