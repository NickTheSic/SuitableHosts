#pragma once
#include <string>

class UObject;

class Command
{
public:
    virtual ~Command() {};
    virtual Command* execute(UObject* executing_object, unsigned int tick_frame) = 0;
    UObject* ExecutingObject = nullptr;
    unsigned int TickFrame;
};

