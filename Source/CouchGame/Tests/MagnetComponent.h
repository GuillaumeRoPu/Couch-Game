// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "MagnetComponent.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;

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

USTRUCT(BlueprintType)
struct FParticleFX
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	FTransform FX_Transform;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> ParticleSystem;

	UPROPERTY(EditAnywhere)
	bool AutoActivate = false;
	
	UPROPERTY(EditAnywhere)
	float LifeTime = 1;
	
	UPROPERTY(EditAnywhere)
	float SpawnRate = 5;
	
	UPROPERTY(EditAnywhere)
	float Velocity = 500;
	
	UPROPERTY(EditAnywhere)
	float Radius = 500;
	
	UPROPERTY(EditAnywhere)
	bool modifyFXMaterial = false;
	
	UPROPERTY(EditAnywhere, meta=(EditConditionHides, EditCondition="modifyFXMaterial"))
	TObjectPtr<UMaterial> FX_MaterialUsed;
	
	UPROPERTY(EditAnywhere, meta=(EditConditionHides, EditCondition="modifyFXMaterial"))
	FLinearColor FX_MaterialColor = FLinearColor::White;
	
	UPROPERTY(EditAnywhere, meta=(EditConditionHides, EditCondition="modifyFXMaterial"))
	bool canChangeState = false;
	
	UPROPERTY(EditAnywhere, meta=(EditConditionHides, EditCondition="canChangeState && modifyFXMaterial"))
	FLinearColor FX_ColorChanged = FLinearColor::White;
};

USTRUCT(BlueprintType)
struct FMagnetShapeSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	E_MagnetCollisionType CollisionType = E_MagnetCollisionType::BOX_COLLISION;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TEnumAsByte<ECollisionChannel> ObjectType = ECC_WorldDynamic;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FCollisionResponseContainer CollisionResponses;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool isHiddenInGame = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditConditionHides, EditCondition="CollisionType != E_MagnetCollisionType::SPHERE_COLLISION"))
	float Height = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditConditionHides, EditCondition="CollisionType != E_MagnetCollisionType::SPHERE_COLLISION"))
	float DistanceFront = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::TRAPEZOID_COLLISION"))
	float DistanceFrontSides = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::TRAPEZOID_COLLISION"))
	float DistanceBackSides = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::BOX_COLLISION"))
	float DistanceSides = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditConditionHides, EditCondition="CollisionType == E_MagnetCollisionType::SPHERE_COLLISION"))
	float Radius = 100.f;
};

USTRUCT(BlueprintType)
struct FMagnetPowerSettings
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	E_MagnetPowerType PowerType = E_MagnetPowerType::REPULSE;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	E_ForceDirection ForceDirection = E_ForceDirection::DEFAULT_UNCONTROLLED;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<TSubclassOf<AActor>> TargetClasses;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(ClampMin = 0))
	float PowerOnChara = 20.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(ClampMin = 0))
	float PowerOnObj = 20.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool isForceConstOnObj = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool isForceConstOnChara = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool Burst = false;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(ClampMin = 0, EditConditionHides, EditCondition="Burst == true"))
	float BurstTimer = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(ClampMin = 0, EditConditionHides, EditCondition="Burst == true"))
    float AnimationTimer = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta=(ClampMin = 0, EditConditionHides, EditCondition="Burst == true"))
	float CooldownTimer = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FParticleFX> FX_List;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_SixParams(FOnBeginOverlap, UPrimitiveComponent*, OverlappedComp, AActor*, OtherActor,
	UPrimitiveComponent*, OtherComp, int32, OtherBodyIndex, bool, bFromSweep, const FHitResult&, SweepResult);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnEndOverlap, UPrimitiveComponent*, OverlappedComp, AActor*, OtherActor,
	UPrimitiveComponent*, OtherComp, int32, OtherBodyIndex);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable )
class COUCHGAME_API UMagnetComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMagnetComponent();
	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(BlueprintReadOnly, Category="Collision")
	TObjectPtr<UShapeComponent> CollisionShape;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Collision")
	FMagnetShapeSettings CollisionSettings;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Power")
	FMagnetPowerSettings PowerSettings;
	
	
	
	
	UFUNCTION(BlueprintCallable)
	void ApplyCollisionSettings(const FMagnetShapeSettings& NewCollisionSettings);
	
	UFUNCTION(BlueprintCallable)
	void ApplyPowerSettings(const FMagnetPowerSettings& NewPowerSettings);
	
	
	UFUNCTION(BlueprintCallable)
	void RebuildCollisionShape();
	
	UPROPERTY(BlueprintAssignable)
	FOnBeginOverlap BeginOverlap;
	
	UPROPERTY(BlueprintAssignable)
	FOnEndOverlap EndOverlap;
	
	
	
	UPROPERTY(BlueprintReadOnly, Category="Power")
	TArray<TObjectPtr<UNiagaraComponent>> FXComponents;

	UFUNCTION(BlueprintCallable, Category="Power")
	void RebuildFX();
	
	UFUNCTION(BlueprintCallable, Category="Power")
	void ActivateAllFX();
	
	UFUNCTION(BlueprintCallable, Category="Power")
	void DeactivateAllFX();
	
	UFUNCTION(BlueprintCallable, Category="Power")
	FVector SetForceDirection(FVector MovingObjLoc, FTransform center, float force);
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
    
	UFUNCTION()
	void OnShapeBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
							 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
							 bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnShapeEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& E) override;
#endif
	
	
private:
	UClass* GetWantedShapeClass() const;
	void ApplyShapeParameters();
	void DestroyShape();
	void DestroyAllFX();
};
