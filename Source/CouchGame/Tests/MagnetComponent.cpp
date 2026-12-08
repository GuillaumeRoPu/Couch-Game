// Fill out your copyright notice in the Description page of Project Settings.


#include "Tests/MagnetComponent.h"

#include "TrapezoidBoxComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/GameEngine.h"

// Sets default values for this component's properties
UMagnetComponent::UMagnetComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	// ...
}


// Called when the game starts
void UMagnetComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

FVector UMagnetComponent::SetForceDirection(FVector MovingObjLoc, FTransform center, float force)
{
	FVector forceDir = (MovingObjLoc - center.GetLocation()).GetSafeNormal();
	
	FVector centerUp = center.GetRotation().GetUpVector().GetSafeNormal();
	FVector centerRight = center.GetRotation().GetRightVector().GetSafeNormal();
	FVector centerForward = center.GetRotation().GetForwardVector().GetSafeNormal();
	
	double angleHigh = 0.0f;
	double angleRight = 0.0f;
	double angleForward = 0.0f;

	
	switch (PowerSettings.ForceDirection)
	{
		case E_ForceDirection::DEFAULT_CONTROLLED:
			angleHigh = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(centerUp, forceDir)));
			angleRight = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(centerRight, forceDir)));
			angleForward = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(centerForward, forceDir)));
			
			

			//If object goes upward
			if (angleHigh <= 22.5)
			{
				forceDir = centerUp;
			}
			
			//If object goes diagonally upward
			else if (angleHigh <= 67.5)
			{
				//Force up forward
				if (angleForward <= 22.5)
				{
					forceDir = centerUp + centerForward;
				}
				//Force up backward
				else if (157.5 < angleForward)
				{
					forceDir = centerUp - centerForward;
				}
				//If object to the right
				else if (angleRight < 90)
				{
					//Force up right forward
					if (angleForward <= 67.5)
					{
						forceDir = centerUp + centerRight + centerForward;
					}
					//Force up right
					else if (angleForward <= 112.5)
					{
						forceDir = centerUp + centerRight;
					}
					//Force up right backward
					else if (angleForward < 157.5)
					{
						forceDir = centerUp + centerRight - centerForward;
					}
				}
				//If object to the left
				else if (angleRight > 90)
				{
					//Force up left forward
					if (angleForward <= 67.5)
					{
						forceDir = centerUp - centerRight + centerForward;
					}
					//Force up left
					else if (angleForward <= 112.5)
					{
						forceDir = centerUp - centerRight;
					}
					//Force up left backward
					else if (angleForward < 157.5)
					{
						forceDir = centerUp - centerRight - centerForward;
					}
				}
			}
		
			//If object goes straight
			else if (angleHigh <= 112.5)
			{
				//Force forward
				if (angleForward <= 22.5)
				{
					forceDir = centerForward;
				}
				//Force backward
				else if (157.5 < angleForward)
				{
					forceDir = -centerForward;
				}
				//If object to the right
				else if (angleRight < 90)
				{
					//Force right forward
					if (angleForward <= 67.5)
					{
						forceDir = centerForward + centerRight;
					}
					//Force right
					else if (angleForward <= 112.5)
					{
						forceDir = centerRight;
					}
					//Force right backward
					else if (angleForward < 157.5)
					{
						forceDir = -centerForward + centerRight;
					}
				}
				//If object to the left
				else if (angleRight > 90)
				{
					//Force left forward
					if (angleForward <= 67.5)
					{
						forceDir = centerForward - centerRight;
					}
					//Force left
					else if (angleForward <= 112.5)
					{
						forceDir = -centerRight;
					}
					//Force left backward
					else if (angleForward < 157.5)
					{
						forceDir = -centerForward - centerRight;
					}
				}
			}
			
		
			break;
			
		case E_ForceDirection::DEFAULT_UNCONTROLLED:
			break;
			
		case E_ForceDirection::FRONTWARD:
			forceDir = centerForward;
			break;

			
		case E_ForceDirection::RIGHTWARD:
			forceDir = centerRight;
			break;
			
			
		case E_ForceDirection::UPWARD:
			forceDir = centerUp;
			break;
	}
	switch (PowerSettings.PowerType)
	{
		case E_MagnetPowerType::ATTRACT:
			forceDir = -(force * forceDir);
			break;
		case E_MagnetPowerType::REPULSE:
			forceDir = force * forceDir;
			break;
	}
	
	
	return forceDir;
}


// Called every frame
void UMagnetComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

UClass* UMagnetComponent::GetWantedShapeClass() const
{
    switch (CollisionSettings.CollisionType)
    {
    case E_MagnetCollisionType::BOX_COLLISION:
    	return UBoxComponent::StaticClass();
    	
    case E_MagnetCollisionType::TRAPEZOID_COLLISION:
    	return UTrapezoidBoxComponent::StaticClass();
    	
    case E_MagnetCollisionType::SPHERE_COLLISION:
    	return USphereComponent::StaticClass();
    }
    return nullptr;
}

void UMagnetComponent::DestroyShape()
{
    if (CollisionShape)
    {
        if (AActor* Owner = GetOwner())
        {
            Owner->RemoveInstanceComponent(CollisionShape);
        }
        CollisionShape->DestroyComponent();
        CollisionShape = nullptr;
    }
}

void UMagnetComponent::RebuildCollisionShape()
{
    AActor* Owner = GetOwner();
    UClass* Wanted = GetWantedShapeClass();
    if (!Owner || !Wanted) return;

    // Le type a changé : on supprime l'ancienne shape
    if (CollisionShape && CollisionShape->GetClass() != Wanted)
    {
        DestroyShape();
    }

    // Création seulement si elle n'existe pas déjà
    if (!CollisionShape)
    {
        const FName Name = MakeUniqueObjectName(Owner, Wanted, TEXT("MagnetShape"));
        UShapeComponent* NewShape = NewObject<UShapeComponent>(Owner, Wanted, Name, RF_Transactional);
        NewShape->CreationMethod = EComponentCreationMethod::Instance;
        Owner->AddInstanceComponent(NewShape);   // visible dans la hiérarchie
        NewShape->SetupAttachment(this);         // ou Owner->GetRootComponent()
        NewShape->RegisterComponent();
    	NewShape->IgnoreActorWhenMoving(Owner, true);
        NewShape->SetHiddenInGame(CollisionSettings.isHiddenInGame);
        NewShape->SetGenerateOverlapEvents(true);
        NewShape->SetCollisionResponseToChannels(CollisionSettings.CollisionResponses);
        NewShape->SetCollisionObjectType(CollisionSettings.ObjectType);
    	
        CollisionShape = NewShape;
    }

    // AddUnique : les delegates dynamiques sont sérialisés, on évite les doublons
    CollisionShape->OnComponentBeginOverlap.AddUniqueDynamic(this, &UMagnetComponent::OnShapeBeginOverlap);
    CollisionShape->OnComponentEndOverlap.AddUniqueDynamic(this, &UMagnetComponent::OnShapeEndOverlap);

    ApplyShapeParameters();
}

void UMagnetComponent::ApplyShapeParameters()
{
    const FMagnetShapeSettings& ShapeSettings = CollisionSettings;


    if (USphereComponent* Sphere = Cast<USphereComponent>(CollisionShape))
    {
        Sphere->SetWorldLocation(this->GetComponentLocation());
        Sphere->SetSphereRadius(ShapeSettings.Radius);
    }
    else if (UBoxComponent* Box = Cast<UBoxComponent>(CollisionShape))
    {
        Box->SetWorldLocation((this->GetForwardVector() * ShapeSettings.DistanceFront) + (this->GetUpVector() * ShapeSettings.Height) + this->GetComponentLocation());
        // Extent = (X avant, Y côtés, Z hauteur)
        Box->SetBoxExtent(FVector(ShapeSettings.DistanceFront, ShapeSettings.DistanceSides, ShapeSettings.Height));
    }
    else if (UTrapezoidBoxComponent* Trap = Cast<UTrapezoidBoxComponent>(CollisionShape))
    {
        Trap->SetWorldLocation((this->GetForwardVector() * ShapeSettings.DistanceFront) + (this->GetUpVector() * ShapeSettings.Height) + this->GetComponentLocation());
        Trap->SetShapeSize(ShapeSettings.DistanceFront, ShapeSettings.Height,
                           ShapeSettings.DistanceFrontSides, ShapeSettings.DistanceBackSides);
    }
}

void UMagnetComponent::OnComponentDestroyed(bool bDestroyingHierarchy)
{
    DestroyShape();
    Super::OnComponentDestroyed(bDestroyingHierarchy);
}

void UMagnetComponent::ApplyCollisionSettings(const FMagnetShapeSettings& NewCollisionSettings)
{
	CollisionSettings = NewCollisionSettings;
	RebuildCollisionShape();
}

void UMagnetComponent::ApplyPowerSettings(const FMagnetPowerSettings& NewPowerSettings)
{
	PowerSettings = NewPowerSettings;
}

void UMagnetComponent::OnShapeBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("Hello!"));
	BeginOverlap.Broadcast(OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
}

void UMagnetComponent::OnShapeEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	UE_LOG(LogTemp, Warning, TEXT("Goodbye!"));
	EndOverlap.Broadcast(OverlappedComp, OtherActor, OtherComp, OtherBodyIndex);
}

#if WITH_EDITOR
void UMagnetComponent::PostEditChangeProperty(FPropertyChangedEvent& E)
{
    Super::PostEditChangeProperty(E);
    RebuildCollisionShape();   // l'enum ou une dimension a changé
}
#endif