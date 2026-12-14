// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseCheckpoint.h"

#include "CheckpointManagerSubsystem.h"
#include "Components/BoxComponent.h"

// Sets default values
ABaseCheckpoint::ABaseCheckpoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	BaseComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root"));
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Component"));
	SetRootComponent(BaseComponent);
	BoxComponent->SetupAttachment(BaseComponent);
}

FTransform ABaseCheckpoint::GetRespawnTransform(int Id)
{
	Id = FMath::Clamp(Id, 0, RespawnPoints.Num() - 1);
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Orange, FString::Printf(TEXT("CHECK ID : %d"), Id));
	ARespawnPoint* ResPoint = nullptr;
	switch (CurrentCheckpointType)
	{
	case ECheckpointType::Single:
		ResPoint = RespawnPoints[0];
		if (ResPoint)
		{
			return ResPoint->GetActorTransform();
		}
		break;
	case ECheckpointType::Multiple:
		ResPoint = RespawnPoints[Id];
		if (ResPoint)
		{
			return ResPoint->GetActorTransform();
		}
		ResPoint = RespawnPoints[0];
		if (ResPoint)
		{
			return ResPoint->GetActorTransform();
		}
		break;
	case ECheckpointType::Random:
		ResPoint = RespawnPoints[FMath::RandRange(0, RespawnPoints.Num() - 1)];
		if (ResPoint)
		{
			return ResPoint->GetActorTransform();
		}
		break;
	}
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Blue, TEXT("Didn't put any RespawnPoints inside the Checkpoint"));
	return(GetActorTransform());
}

void ABaseCheckpoint::ReloadActors()
{
	for (AReloadableActors* Actor : ReloadableActors)
	{
		if (Actor)
		{
			Actor->OnReloadActor();
		}
	}
}

// Called when the game starts or when spawned
void ABaseCheckpoint::BeginPlay()
{
	Super::BeginPlay();
	IsRegistered = false;
	CurrentCheckpointType = ChosenCheckpointType;
	CheckpointSubsystem = GetGameInstance()->GetSubsystem<UCheckpointManagerSubsystem>();
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ABaseCheckpoint::OnCheckpointOverlap);
	CheckpointSubsystem->OnRegisterCheckpoint.AddDynamic(this, &ABaseCheckpoint::Registered);
	CheckpointSubsystem->OnLevelReload.AddDynamic(this, &ABaseCheckpoint::ReloadActors);
	if (BaseCheckpoint)
	{
		CheckpointSubsystem->RegisterCheckpointAsBase(this);
	}
	if (LobbyCheckpoint)
	{
		CheckpointSubsystem->RegisterLobbyCheckpoint(this);
	}
}

void ABaseCheckpoint::Registered(ABaseCheckpoint* Checkpoint)
{
	if (this == Checkpoint)
	{
		IsRegistered = true;
	}
	else
	{
		IsRegistered = false;
	}
}

void ABaseCheckpoint::OnCheckpointOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!IsRegistered)
	{
		if (OtherActor->GetClass()->IsChildOf(ActorOverlap))
		{
			CheckpointSubsystem->RegisterCheckpoint(this);
		}
	}
}

