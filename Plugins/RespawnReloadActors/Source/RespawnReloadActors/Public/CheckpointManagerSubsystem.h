// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCheckpoint.h"
#include "CustomPlayerStart.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CheckpointManagerSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRegisterCheckpoint, ABaseCheckpoint*, Checkpoint);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBaseCheckpointRegistered, ABaseCheckpoint*, Checkpoint);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLevelReload);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGetPlayerStart, APlayerStart*, PlayerStart);

/**
 * 
 */
UCLASS()
class RESPAWNRELOADACTORS_API UCheckpointManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	bool RegisterCheckpoint(ABaseCheckpoint* Checkpoint);
	
	void RegisterCheckpointAsBase(ABaseCheckpoint* Checkpoint);
	
	bool RegisterLobbyCheckpoint(ABaseCheckpoint* Checkpoint);
	
	bool AskToRespawnPlayer(AGameModeBase* CurrentGameMode, APlayerController* PlayerController, int PlayerId);
	
	bool AskToRespawnPlayerLobby(AGameModeBase* CurrentGameMode, APlayerController* PlayerController, int PlayerId);
	
	bool AskToReloadLevel();
	
	ABaseCheckpoint* GetCurrentCheckpoint() { return CurrentCheckpoint; }
	
	UPROPERTY(BlueprintAssignable)
	FOnRegisterCheckpoint OnRegisterCheckpoint;
	
	FOnBaseCheckpointRegistered OnRegisterBaseCheckpoint;
	
	UPROPERTY(BlueprintAssignable)
	FOnLevelReload OnLevelReload;
	
	FOnGetPlayerStart OnGetPlayerStart;
	
private:
	UPROPERTY()
	TObjectPtr<ACustomPlayerStart> PlayerStart;
	
	void TryToFindPlayerStart();
	
	UPROPERTY()
	TObjectPtr<ABaseCheckpoint> CurrentCheckpoint;
	
	UPROPERTY()
	TObjectPtr<ABaseCheckpoint> LobbyCheckpoint;
};
