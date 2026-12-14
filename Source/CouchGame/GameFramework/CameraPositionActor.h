// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CameraPositionActor.generated.h"

UENUM(BlueprintType)
enum ECameraTransitionType : uint8
{
	Instantaneous,
	LinearInterpolation,
	CurveInterpolation,
};

USTRUCT(BlueprintType)
struct COUCHGAME_API FCameraPositionData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Config, Category = "Couch|Camera")
	FVector Location = FVector::ZeroVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Config, Category = "Couch|Camera")
	FRotator Rotation = FRotator::ZeroRotator;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Config, Category = "Couch|Camera")
	TEnumAsByte<ECameraTransitionType> TransitionType = Instantaneous;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Couch|Camera", meta = (ClampMin = 1.f, ClampMax = 180.f))
	float FOV;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Config, Category = "Couch|Camera",  meta = (EditConditionHides, EditCondition = "TransitionType == LinearInterpolation || TransitionType == CurveInterpolation"))
	float TransitionTime = 1.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Couch|Camera", meta = (EditConditionHides, EditCondition = "TransitionType == CurveInterpolation"))
	TObjectPtr<UCurveFloat> Curve;
};

UCLASS()
class COUCHGAME_API ACameraPositionActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACameraPositionActor();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Couch|Camera",meta = (ToolTip = "Data that the camera can use"))
	FCameraPositionData CameraPositionData;
	
	FCameraPositionData* GetCamData() { return &CameraPositionData; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
