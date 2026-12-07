// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ReloadableActors.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReloadActor);

UCLASS()
class RESPAWNRELOADACTORS_API AReloadableActors : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AReloadableActors();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Checkpoint")
	void OnReloadActor();
	
	UPROPERTY(BlueprintCallable, Category = "Checkpoint")
	FOnReloadActor OnReloadActorEvent;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
