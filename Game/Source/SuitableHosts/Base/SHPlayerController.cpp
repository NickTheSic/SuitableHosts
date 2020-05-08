// Fill out your copyright notice in the Description page of Project Settings.


#include "SHPlayerController.h"
#include "Engine/Engine.h"

ASHPlayerController::ASHPlayerController() 
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
}

void ASHPlayerController::MouseClick()
{
    FHitResult result;
    GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, result);

    //Do shit with the result
    if (result.GetActor() != nullptr)
        GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Blue, "You clicked - " + result.Actor->GetActorLabel());
}

void ASHPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("MouseClick", IE_Pressed, this, &ASHPlayerController::MouseClick);
}
