// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPlayerStart.h"
#include "GameFramework/PlayerStart.h"
#include "Components/CapsuleComponent.h"

ACustomPlayerStart::ACustomPlayerStart(const FObjectInitializer& InitializerModule)
: Super(InitializerModule)
{
	GetCapsuleComponent()->SetMobility(EComponentMobility::Movable);
}

void ACustomPlayerStart::BeginPlay()
{
	Super::BeginPlay();
	GetCapsuleComponent()->SetMobility(EComponentMobility::Movable);
}
