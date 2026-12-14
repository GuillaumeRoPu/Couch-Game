// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ReloadableActors.h"
#include "GameFramework/Actor.h"
#include "RespawnPoint.h"
#include "BaseCheckpoint.generated.h"

class UCheckpointManagerSubsystem;

UENUM(BlueprintType)
enum class ECheckpointType : uint8
{
	Single,
	Multiple,
	Random,
};

UCLASS()
class RESPAWNRELOADACTORS_API ABaseCheckpoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseCheckpoint();
	
	ECheckpointType GetCheckpointType() const { return CurrentCheckpointType; }
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Checkpoint Settings", meta = (Tooltip = "Type of checkpoint this behaves as"))
	ECheckpointType ChosenCheckpointType;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Checkpoint Settings", meta = (Tooltip = "Type of actor that needs to pass through to activate the checkpoint"))
	TSubclassOf<AActor> ActorOverlap;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Checkpoint Settings", meta = (Tooltip = "Respawn points used to respawn the players"))
	TArray<TObjectPtr<ARespawnPoint>> RespawnPoints;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Checkpoint Settings", meta = (Tooltip = "All actors linked to this checkpoint that get reloaded whenever the checkpoint respawns the players"))
	TArray<TObjectPtr<AReloadableActors>> ReloadableActors;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Checkpoint Settings", meta = (Tooltip = "If this value is lower than the one of the already registered checkpoint, this checkpoint CANT get registered"))
	int CheckpointStrength;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Checkpoint Settings", meta = (Tooltip = "Whether this checkpoint is the base checkpoint or not"))
	bool BaseCheckpoint;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Checkpoint Settings", meta = (Tooltip = "Whether this checkpoint is the checkpoint used in the lobby"))
	bool LobbyCheckpoint;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Checkpoint", meta = (ToolTip = "Root of the checkpoint"))
	TObjectPtr<UStaticMeshComponent> BaseComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Checkpoint", meta = (ToolTip = "Life component that tracks this character's health and death state."))
	TObjectPtr<class UBoxComponent> BoxComponent;
	
	FTransform GetRespawnTransform(int Id = 0);
	
	UFUNCTION()
	void ReloadActors();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	ECheckpointType CurrentCheckpointType;
	
	bool IsRegistered = false;
	
	UPROPERTY()
	UCheckpointManagerSubsystem* CheckpointSubsystem;
	
	UFUNCTION()
	void Registered(ABaseCheckpoint* Checkpoint);
	
	UFUNCTION()
	void OnCheckpointOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
