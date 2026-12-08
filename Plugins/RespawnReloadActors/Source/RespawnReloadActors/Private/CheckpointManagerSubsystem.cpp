// Fill out your copyright notice in the Description page of Project Settings.


#include "CheckpointManagerSubsystem.h"

#include "EngineUtils.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerStart.h"


bool UCheckpointManagerSubsystem::RegisterCheckpoint(ABaseCheckpoint* Checkpoint)
{
	TryToFindPlayerStart();
	if (Checkpoint != CurrentCheckpoint)
	{
		if (CurrentCheckpoint && CurrentCheckpoint->CheckpointStrength > Checkpoint->CheckpointStrength)
		{
			GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Blue, TEXT("Your new checkpoint SUCKS"));
			return false;
		}
		CurrentCheckpoint = Checkpoint;
		OnRegisterCheckpoint.Broadcast(CurrentCheckpoint);
		return true;
	}
	return false;
}

void UCheckpointManagerSubsystem::RegisterCheckpointAsBase(ABaseCheckpoint* Checkpoint)
{
	if (RegisterCheckpoint(Checkpoint))
	{
		OnRegisterBaseCheckpoint.Broadcast(CurrentCheckpoint);
	}
}

bool UCheckpointManagerSubsystem::AskToRespawnPlayer(AGameModeBase* CurrentGameMode, APlayerController* PlayerController, int PlayerId)
{
	if (CurrentCheckpoint != nullptr)
	{
		FVector RespawnLocation = CurrentCheckpoint->GetRespawnLocation(PlayerId);
		PlayerStart->SetActorLocation(RespawnLocation);
		CurrentGameMode->RestartPlayer(PlayerController);
	}
	return false;
}

void UCheckpointManagerSubsystem::TryToFindPlayerStart()
{
	if (PlayerStart)
	{
		return;
	}
	
	if (TActorIterator<ACustomPlayerStart> It(GetWorld()); It)
	{
		if (It)
		{
			for (TActorIterator<APlayerStart> PlayerStartIt(GetWorld()); PlayerStartIt; ++PlayerStartIt)
			{
				(*PlayerStartIt)->Destroy();
			}
			PlayerStart = *It;
			return;
		}
	}
	
	for (TActorIterator<APlayerStart> PlayerStartIt(GetWorld()); PlayerStartIt; ++PlayerStartIt)
	{
		(*PlayerStartIt)->Destroy();
	}
	
	FVector Location(0.0f, 0.0f, 0.0f);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	FActorSpawnParameters SpawnInfo;
	PlayerStart = GetWorld()->SpawnActor<ACustomPlayerStart>(Location, Rotation, SpawnInfo);
}

bool UCheckpointManagerSubsystem::AskToReloadLevel()
{
	OnLevelReload.Broadcast();
	if (CurrentCheckpoint != nullptr)
	{
		CurrentCheckpoint->ReloadActors();
		return true;
	}
	return false;
}
