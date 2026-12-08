// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "MagnetComponent.generated.h"

UENUM(BlueprintType)
enum class E_MagnetPowerType : uint8 {
     ATTRACT = 0 UMETA(DisplayName = "ATTRACT"),
     REPULSE = 1  UMETA(DisplayName = "REPULSE"),
     IS_ATTRACTED = 2 UMETA(DisplayName = "IS_ATTRACTED"),
};

UENUM(BlueprintType)
enum class E_MagnetCollisionType : uint8 {
	BOX_COLLISION = 0 UMETA(DisplayName = "BOX_COLLISION"),
	TRAPEZOID_COLLISION = 1 UMETA(DisplayName = "TRAPEZOID_COLLISION"),
	SPHERE_COLLISION = 2  UMETA(DisplayName = "SPHERE_COLLISION"),
};

UENUM(BlueprintType)
enum class E_ForceDirection : uint8 {
	DEFAULT_CONTROLLED = 0 UMETA(DisplayName = "DEFAULT_CONTROLLED"),
	DEFAULT_UNCONTROLLED = 1 UMETA(DisplayName = "DEFAULT_UNCONTROLLED"),
	FRONTWARD = 2  UMETA(DisplayName = "FRONTWARD"),
	RIGHTWARD = 3 UMETA(DisplayName = "RIGHTWARD"),
	UPWARD = 4 UMETA(DisplayName = "UPWARD"),
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable )
class COUCHGAME_API UMagnetComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMagnetComponent();
	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Collision")
	E_MagnetCollisionType CollisionType = E_MagnetCollisionType::BOX_COLLISION;
	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Collision", meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::TRAPEZOID_COLLISION"))
	float Height = 100.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Collision", meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::TRAPEZOID_COLLISION"))
	float DistanceFront = 100.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Collision", meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::TRAPEZOID_COLLISION"))
	float DistanceFrontSides = 100.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Collision", meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::TRAPEZOID_COLLISION"))
	float DistanceBackSides = 100.0f;
	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Collision", meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::SPHERE_COLLISION"))
	float Radius = 100.0f;
	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power")
	E_MagnetPowerType PowerType = E_MagnetPowerType::REPULSE;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power")
	E_ForceDirection ForceDirection = E_ForceDirection::DEFAULT_UNCONTROLLED;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power", meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::BOX_COLLISION"))
	TArray<TSubclassOf<AActor>> TargetClasses;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power", meta=(ClampMin = 0))
	float PowerOnChara = 20.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power", meta=(ClampMin = 0))
    float PowerOnObj = 20.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power")
	bool isForceConstOnObj = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power")
	bool isForceConstOnChara = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power")
	bool Burst = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power", meta=(ClampMin = 0, EditConditionHides, EditCondition="Burst == true"))
	float Timer = 0.0f;

	
	UFUNCTION(BlueprintCallable, Category="Power")
	FVector SetForceDirection(FVector MovingObjLoc, FTransform center, float force);
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	bool HasObject = false;
	TArray<AActor*> Objects;
	AActor* OtherActor = nullptr;
	
};
