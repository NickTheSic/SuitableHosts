#pragma once

#include "CoreMinimal.h"
#include "Command.h"


class ARegion;

class AssessCommand : public Command
{
public:
    AssessCommand(ARegion* region);
    virtual Command* execute(UObject* executing_object, unsigned int tick_frame) override;
private:
    ARegion* Region;
};
