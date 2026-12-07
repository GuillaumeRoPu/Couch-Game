// Fill out your copyright notice in the Description page of Project Settings.


#include "ReloadableActors.h"

// Sets default values
AReloadableActors::AReloadableActors()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void AReloadableActors::OnReloadActor_Implementation()
{
	OnReloadActorEvent.Broadcast();
}

// Called when the game starts or when spawned
void AReloadableActors::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AReloadableActors::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

