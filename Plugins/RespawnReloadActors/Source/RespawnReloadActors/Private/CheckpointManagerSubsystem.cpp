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

bool UCheckpointManagerSubsystem::RegisterLobbyCheckpoint(ABaseCheckpoint* Checkpoint)
{
	if (LobbyCheckpoint && LobbyCheckpoint->CheckpointStrength <= Checkpoint->CheckpointStrength)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Blue, TEXT("This lobby checkpoint can't get registered"));
		return false;
	}
	LobbyCheckpoint = Checkpoint;
	OnRegisterCheckpoint.Broadcast(LobbyCheckpoint);
	return true;
}

bool UCheckpointManagerSubsystem::AskToRespawnPlayer(AGameModeBase* CurrentGameMode, APlayerController* PlayerController, int PlayerId)
{
	if (CurrentCheckpoint != nullptr)
	{
		FTransform RespawnLocation = CurrentCheckpoint->GetRespawnTransform(PlayerId);
		PlayerStart->SetActorLocation(RespawnLocation.GetLocation());
		PlayerStart->SetActorRotation(RespawnLocation.GetRotation());
		CurrentGameMode->RestartPlayerAtTransform(PlayerController, PlayerStart->GetActorTransform());
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Purple, TEXT("Respawn Player at checkpoint"));
		return true;
	}
	return false;
}

bool UCheckpointManagerSubsystem::AskToRespawnPlayerLobby(AGameModeBase* CurrentGameMode, APlayerController* PlayerController, int PlayerId)
{
	if (LobbyCheckpoint != nullptr)
	{
		FTransform RespawnLocation = LobbyCheckpoint->GetRespawnTransform(PlayerId);
		PlayerStart->SetActorLocation(RespawnLocation.GetLocation());
		PlayerStart->SetActorRotation(RespawnLocation.GetRotation());
		CurrentGameMode->RestartPlayerAtTransform(PlayerController, PlayerStart->GetActorTransform());
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Purple, TEXT("Respawn Player at lobby"));
		return true;
	}
	return AskToRespawnPlayer(CurrentGameMode, PlayerController, PlayerId);
}

void UCheckpointManagerSubsystem::TryToFindPlayerStart()
{
	if (PlayerStart)
	{
		return;
	}
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Purple, TEXT("Finding Player Start"));

	if (TActorIterator<ACustomPlayerStart> It(GetWorld()); It)
	{
		if (It)
		{
			for (TActorIterator<APlayerStart> PlayerStartIt(GetWorld()); PlayerStartIt; ++PlayerStartIt)
			{
				if ((*PlayerStartIt) != (*It))
				{
					(*PlayerStartIt)->Destroy();
				}
			}
			PlayerStart = *It;
			OnGetPlayerStart.Broadcast(PlayerStart);
			return;
		}
	}
	
	FVector PlayerStartLocation(0.0f, 0.0f, 0.0f);
	
	for (TActorIterator<APlayerStart> PlayerStartIt(GetWorld()); PlayerStartIt; ++PlayerStartIt)
	{
		PlayerStartLocation = (*PlayerStartIt)->GetActorLocation();
		(*PlayerStartIt)->Destroy();
	}
	
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	FActorSpawnParameters SpawnInfo;
	PlayerStart = GetWorld()->SpawnActor<ACustomPlayerStart>(PlayerStartLocation, Rotation, SpawnInfo);
	OnGetPlayerStart.Broadcast(PlayerStart);
}

bool UCheckpointManagerSubsystem::AskToReloadLevel()
{
	OnLevelReload.Broadcast();
	//if (CurrentCheckpoint != nullptr)
	//{
	//	CurrentCheckpoint->ReloadActors();
	//	return true;
	//}
	return true;
}
