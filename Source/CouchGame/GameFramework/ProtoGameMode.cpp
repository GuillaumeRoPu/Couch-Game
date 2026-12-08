// Fill out your copyright notice in the Description page of Project Settings.


#include "ProtoGameMode.h"

#include "ProtoGameHUD.h"
#include "Backend/Subsystem/CouchLobbySubsystem.h"
#include "Components/DecalComponent.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Players/ProtoPlayerState.h"
#include "Players/ProtoPlayerController.h"
#include "Players/ProtoCharacter.h"

AProtoGameMode::AProtoGameMode()
{
	DefaultPawnClass = AProtoCharacter::StaticClass();
	PlayerControllerClass = AProtoPlayerController::StaticClass();
	PlayerStateClass = AProtoPlayerState::StaticClass();
	HUDClass = AProtoGameHUD::StaticClass();
}

void AProtoGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

#if WITH_EDITOR
	if (!bConnectOnEditor)
	{
		return;
	}
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (LobbySubsystem)
		{
			if (LobbySubsystem->GetJoinedPlayerCount() == 0)
			{
				LobbySubsystem->EnsurePIEPlayers();
			}
		}
	}
#endif
}

void AProtoGameMode::HUDSpawned()
{
	bHUDAlreadySpawned = true;
}

void AProtoGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	GetGameInstance()->GetSubsystem<UCouchGameFlowSubsystem>()->OnGameModeBeginPlay(this);
	CheckpointManagerSubsystem = GetGameInstance()->GetSubsystem<UCheckpointManagerSubsystem>();
	LobbySubsystem = GetGameInstance()->GetSubsystem<UCouchLobbySubsystem>();
	
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (LobbySubsystem)
		{
			const int32 ExtraPlayersToCreate = LobbySubsystem->GetJoinedPlayerCount() - 1;
			for (int32 PlayerIndex = 0; PlayerIndex < ExtraPlayersToCreate; ++PlayerIndex)
			{
				// -1 lets the engine assign the next available controller id. Controller id and
				// Couch player index are independent, the lobby ties a local player to a Couch
				// slot, not this id, so it doesn't matter which id lands where.
			}
		}
	}

	//Disable the split screen
	GetGameInstance()->GetGameViewportClient()->SetForceDisableSplitscreen(true);;
}

void AProtoGameMode::FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation)
{
	Super::FinishRestartPlayer(NewPlayer, StartRotation);
	
	if (APlayerController* PlayerController = Cast<APlayerController>(NewPlayer))
	{
		if (AProtoCharacter* Character = Cast<AProtoCharacter>(PlayerController->GetPawn()))
		{
			ActivePlayerPawns.AddUnique(Character);
			Character->LifeComponent->OnDied.AddUniqueDynamic(this, &AProtoGameMode::OnPlayerDied);
			
			AProtoPlayerState* ProtoPlayerState = Character->GetCouchPlayerState();
			
			if (!ProtoPlayerState)
			{
				return;
			}
			
			if (!LobbySubsystem)
			{
				return;
			}
			
			

			int32 CouchPlayerIndex = INDEX_NONE;
			if (LobbySubsystem->ClaimNextUnassignedLocalPlayer(PlayerController->GetLocalPlayer(), CouchPlayerIndex))
			{
				ProtoPlayerState->SetCouchPlayerIndex(CouchPlayerIndex);
			}
			// Only use code below if you want to delete extra players that don't get registered, basically preventing the spawn of characters over the max player limit. Buggy since it also deletes characters that don't have an IMC yet
			//else
			//{
			//	if (!LobbySubsystem->IsPlayerIndexClaimed(ProtoPlayerState->GetCouchPlayerIndex()))
			//	{
			//		PlayerController->GetPawn()->Destroy();
			//		PlayerController->UnPossess();
			//	}
			//}
			
			
			//Here we set every single thing we need to apply on the player from dev settings Avatar Data
			CouchPlayerIndex = ProtoPlayerState->GetCouchPlayerIndex();
			if (UCouchPlayerAvatarData* Avatar = LobbySubsystem->GetAvatarForPlayerIndex(CouchPlayerIndex))
			{
				if (USkeletalMesh* AvatarMesh = Avatar->LoadSkeletalMesh())
				{
					Character->GetMesh()->SetSkeletalMesh(AvatarMesh);
					Character->GetMesh()->SetCustomDepthStencilValue(100 + CouchPlayerIndex);
					GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Found Chara"));
					if (UAnimBlueprint* ABP = Avatar->LoadAnimationBlueprint())
					{
						Character->GetMesh()->SetAnimInstanceClass(ABP->GeneratedClass);
					}
				}
				if (UMagnetComponent* MagnetComponent = Character->GetComponentByClass<UMagnetComponent>())
				{
					MagnetComponent->PowerType = Avatar->PowerType;
					MagnetComponent->CollisionType = Avatar->CollisionType;
					MagnetComponent->ForceDirection = Avatar->ForceDirection;
					
					switch (Avatar->CollisionType)
					{
						case E_MagnetCollisionType::TRAPEZOID_COLLISION:
							MagnetComponent->Height = Avatar->Height;
							MagnetComponent->DistanceFront = Avatar->DistanceFront;
							MagnetComponent->DistanceFrontSides = Avatar->DistanceFrontSides;
							MagnetComponent->DistanceBackSides = Avatar->DistanceBackSides;
						
						case E_MagnetCollisionType::SPHERE_COLLISION:
							MagnetComponent->Radius = Avatar->Radius;
					
						case E_MagnetCollisionType::BOX_COLLISION:
							MagnetComponent->TargetClasses = Avatar->TargetClasses;
					}
					
					MagnetComponent->PowerOnChara = Avatar->PowerOnChara;
					MagnetComponent->PowerOnObj = Avatar->PowerOnObj;
					MagnetComponent->isForceConstOnObj = Avatar->isForceConstOnObj;
					MagnetComponent->isForceConstOnChara = Avatar->isForceConstOnChara;
					
					MagnetComponent->Burst = Avatar->Burst;
					if (Avatar->Burst)
					{
						MagnetComponent->Timer = Avatar->Timer;
					}
				}
				if (UDecalComponent* DecalComponent = Character->GetComponentByClass<UDecalComponent>())
				{
					if (UMaterialInstanceDynamic* MI = UKismetMaterialLibrary::CreateDynamicMaterialInstance(GetWorld(), Avatar->LoadDropShadowMaterial()))
					{
						MI->SetVectorParameterValue(TEXT("Color"), Avatar->DropShadowColor);
						DecalComponent->SetDecalMaterial(MI);
						GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("HELP"));
					}
				}
			}
		}
	}
}

void AProtoGameMode::RespawnPlayers()
{
	for (int i = 0; i < LobbySubsystem->GetJoinedPlayerCount(); i++)
	{
		APlayerController* PC = LobbySubsystem->GetPlayerControllerForPlayerIndex(i);
		if (PC)
		{
			if (APawn* DeadPawn = PC->GetPawn())
			{
				PC->UnPossess();
				DeadPawn->Destroy();
			}
	
			CheckpointManagerSubsystem->AskToRespawnPlayer(this, PC, i);
		}
	}
	for (FTimerHandle Handle : DeathTimerHandles)
	{
		if (GetWorldTimerManager().TimerExists(Handle))
		{
			GetWorldTimerManager().ClearTimer(Handle);
		}
	}
	DeathTimerHandles.Empty();
	CheckpointManagerSubsystem->AskToReloadLevel();
}

void AProtoGameMode::OnPlayerDied(ACharacter* Character, AController* DamageInstigator, AActor* DamageCauser, FCouchDamageContext Context)
{
	if (AProtoCharacter* CouchCharacter = Cast<AProtoCharacter>(Character))
	{
		CouchCharacter->LifeComponent->OnDied.RemoveDynamic(this, &AProtoGameMode::OnPlayerDied);
		
		ActivePlayerPawns.Remove(CouchCharacter);
		
		if (bRespawnOnDeath)
		{
			if (AController* PlayerController = CouchCharacter->GetController())
			{
				if (RespawnDelay <= 0.0f)
				{
					RespawnPlayers();
				}
				else
				{
					FTimerHandle RespawnTimerHandle;
					FTimerDelegate RespawnDelegate;
					RespawnDelegate.BindUObject(this,&AProtoGameMode::RespawnPlayers);
					GetWorldTimerManager().SetTimer(RespawnTimerHandle, RespawnDelegate,RespawnDelay,false);
					DeathTimerHandles.Add(RespawnTimerHandle);
				}
			}
			if (IsValid(CouchCharacter))
			{
				const float MinimumRagdollLifetime = bRespawnOnDeath ? RespawnDelay : 0.0f;
				const float RagdollLifetime = FMath::Max(DeadPawnLifetime, MinimumRagdollLifetime);
				CouchCharacter->LifeComponent->RetireForRespawn(RagdollLifetime);
				CouchCharacter = nullptr;
			}
		}
	}
}