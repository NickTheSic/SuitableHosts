// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerController.h"

ASHPlayerController::ASHPlayerController() {

}

void ASHPlayerController::MouseClick()
{
    FHitResult result;
    GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, result);

    //Do shit with the result
    if (result.GetActor() != nullptr)
        GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Blue, "You clicked - " + result.Actor->GetActorLabel());
}
