#pragma once

#include "CoreMinimal.h"
#include "Command.h"

#include "CommandQueue.generated.h"

USTRUCT()
struct FCommandQueue {
    GENERATED_BODY()
public:
    FCommandQueue() {};

    TArray<Command*> CommandQueue;

    void Push(Command* command) {
        CommandQueue.Push(command);
    }

    void Pop() {
        CommandQueue.Pop();
    }
};