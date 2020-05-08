// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ObjectPool.generated.h"

/**
 * 
 */
UCLASS()
class SUITABLEHOSTS_API UObjectPool : public UObject
{
	GENERATED_BODY()
public:
    UObjectPool();
    virtual ~UObjectPool();
private:
    TArray<UObject*> Objs;

public:
    UObject* GetObjectFromPool();
    void ReturnObjectToPool(UObject* obj);
    int32 Num();
    void Reserve(int32 size);

};
