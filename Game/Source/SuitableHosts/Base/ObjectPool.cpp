// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectPool.h"

UObjectPool::UObjectPool()
{
}

UObjectPool::~UObjectPool()
{
}

UObject* UObjectPool::GetObjectFromPool()
{
    if (Objs.Num() > 0) {
        UObject* obj = Objs.Pop(false); // don't change the size.
        return obj;
    }
    // If things don't work out.
    return nullptr;
}

void UObjectPool::ReturnObjectToPool(UObject* obj)
{
    Objs.Push(obj);
}

int32 UObjectPool::Num()
{
    return Objs.Num();
}

void UObjectPool::Reserve(int32 size)
{

    Objs.Reserve(size);
}
