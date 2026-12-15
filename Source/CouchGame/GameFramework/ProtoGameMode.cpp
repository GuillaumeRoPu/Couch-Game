// Fill out your copyright notice in the Description page of Project Settings.


#include "ProtoGameMode.h"

#include "ProtoGameHUD.h"
#include "Backend/Subsystem/CouchLobbySubsystem.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"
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

void AProtoGameMode::FailedToRestartPlayer(AController* NewPlayer)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Player %d FAILED RESTART"), Cast<APlayerController>(NewPlayer)->GetLocalPlayer()->GetControllerId()));
	Super::FailedToRestartPlayer(NewPlayer);
}

void AProtoGameMode::HUDSpawned()
{
	bHUDAlreadySpawned = true;
}

bool AProtoGameMode::AskToRespawnPlayer(AGameModeBase* CurrentGameMode, APlayerController* PlayerController, int PlayerId)
{
	if (GameFlowSubsystem)
	{
		switch (GameFlowSubsystem->GetCurrentState())
		{
		case ECouchGameFlowState::Lobby:
			if (CheckpointManagerSubsystem->AskToRespawnPlayerLobby(CurrentGameMode, PlayerController, PlayerId))
			{
				return true;
			}
			break;
		default:
			if (CheckpointManagerSubsystem->AskToRespawnPlayer(CurrentGameMode, PlayerController, PlayerId))
			{
				return true;
			}
			break;
		}
	}
	
	if (PlayerController)
	{
		UGameplayStatics::GetGameMode(GetWorld())->RestartPlayer(PlayerController);
		return true;
	}
	
	return false;
}

void AProtoGameMode::StartedRespawn_Implementation()
{
	
}

void AProtoGameMode::IsRespawning_Implementation()
{
	
}

void AProtoGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	GameFlowSubsystem = GetGameInstance()->GetSubsystem<UCouchGameFlowSubsystem>();
	GameFlowSubsystem->OnGameModeBeginPlay(this);
	GameFlowSubsystem->OnGameFlowStateChanged.AddDynamic(this, &AProtoGameMode::OnGameFlowStateChanged);
	
	CheckpointManagerSubsystem = GetGameInstance()->GetSubsystem<UCheckpointManagerSubsystem>();
	LobbySubsystem = GetGameInstance()->GetSubsystem<UCouchLobbySubsystem>();
	
	CheckpointManagerSubsystem->OnGetPlayerStart.AddDynamic(this, &AProtoGameMode::OnGetPlayerStart);
	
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
	
	
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("FinishRestart"));
	if (APlayerController* PlayerController = Cast<APlayerController>(NewPlayer))
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("FoundPC"));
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
					if (TSubclassOf<UAnimInstance> ABP = Avatar->AnimationBlueprintLibrary)
					{
						GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Animation bp loaded"));
						Character->GetMesh()->SetAnimInstanceClass(ABP);
					}
					else
					{
						if (ABP)
						{
							GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Animation bp loaded"));
							Character->GetMesh()->SetAnimInstanceClass(ABP);
						}
						else
						{
							GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("I'm ABP and I didn't load bro"));
							//Character->GetMesh()->SetAnimInstanceClass(nullptr);
						}
					}
				}
				if (UMagnetComponent* MagnetComponent = Character->GetComponentByClass<UMagnetComponent>())
				{
					MagnetComponent->CollisionSettings = Avatar->CollisionSettings;
					MagnetComponent->PowerSettings = Avatar->PowerSettings;
					MagnetComponent->CollisionShape = Avatar->CollisionShape;
					MagnetComponent->ApplyCollisionSettings(Avatar->CollisionSettings);
					MagnetComponent->ApplyPowerSettings(Avatar->PowerSettings);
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

void AProtoGameMode::StartRespawnPlayers()
{
	if (!GetWorldTimerManager().TimerExists(RespawnTimerHandle))
	{
		FTimerDelegate RespawnDelegate;
		RespawnDelegate.BindUObject(this,&AProtoGameMode::RespawnPlayers);
		GetWorldTimerManager().SetTimer(RespawnTimerHandle, RespawnDelegate,RespawnTransitionStartTime,false);
		StartedRespawn();
	}
}

void AProtoGameMode::RespawnPlayers()
{
	GetWorldTimerManager().ClearTimer(RespawnTimerHandle);
	for (int i = 0; i < LobbySubsystem->GetJoinedPlayerCount(); i++)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Black, TEXT("-------------------------"));
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT("Started respawn for player %d"), i));
		APlayerController* PC = LobbySubsystem->GetPlayerControllerForPlayerIndex(i);
		if (PC)
		{
			if (APawn* DeadPawn = PC->GetPawn())
			{
				PC->UnPossess();
				DeadPawn->Destroy();
			}
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT("Starting restart with subsystem for player %d"), i));
			AskToRespawnPlayer(this, PC, i);

			if (PC)
			{
				if (APawn* DeadPawn = PC->GetPawn())
				{
					
				}
				else
				{
					GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Orange, FString::Printf(TEXT("Player doesn't have a Pawn for player %d"), i));
					if (GetDefaultPawnClassForController(PC) == nullptr)
					{
						GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Orange, FString::Printf(TEXT("Player %d doesn't have a base pawn 2nd Test"), i));
					}
					
				}
			}
			else
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT("Creating player because of no PC for player %d"), i));
			}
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
	IsRespawning();
}

void AProtoGameMode::OnGameFlowStateChanged(ECouchGameFlowState OldState, ECouchGameFlowState NewState)
{
	if (NewState == ECouchGameFlowState::Gameplay)
	{
		RespawnPlayers();
	}
	else if (NewState == ECouchGameFlowState::Lobby)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (APawn* DeadPawn = PC->GetPawn())
		{
			PC->UnPossess();
			DeadPawn->Destroy();
		}
		AskToRespawnPlayer(this, PC, 0);
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Silver, TEXT("Yes I went there"));
		PC = UGameplayStatics::GetPlayerController(GetWorld(), 1);
		if (PC)
		{
			if (APawn* DeadPawn = PC->GetPawn())
			{
				PC->UnPossess();
				DeadPawn->Destroy();
			}
			AskToRespawnPlayer(this, PC, 1);
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Silver, TEXT("Yes I went there"));
		}
	}
}

void AProtoGameMode::OnGetPlayerStart(APlayerStart* PlayerStart)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		if (APawn* Pawn = PC->GetPawn())
		{
			Pawn->SetActorLocation(PlayerStart->GetActorLocation());
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Silver, TEXT("Yes I went here"));
		}
	}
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
					StartRespawnPlayers();
				}
				else
				{
					FTimerHandle TempRespawnTimerHandle;
					FTimerDelegate RespawnDelegate;
					RespawnDelegate.BindUObject(this,&AProtoGameMode::StartRespawnPlayers);
					GetWorldTimerManager().SetTimer(TempRespawnTimerHandle, RespawnDelegate,RespawnDelay,false);
					DeathTimerHandles.Add(TempRespawnTimerHandle);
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
