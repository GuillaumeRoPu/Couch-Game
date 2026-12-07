#pragma once

#include "CoreMinimal.h"
#include "Components/ShapeComponent.h"
#include "TrapezoidBoxComponent.generated.h"

UCLASS(ClassGroup="Collision", editinlinenew,
       hidecategories=(Object,LOD,Lighting,TextureStreaming),
       meta=(DisplayName="Trapezoid Box Collision", BlueprintSpawnableComponent))
class COUCHGAME_API UTrapezoidBoxComponent : public UShapeComponent
{
    GENERATED_BODY()

public:
    UTrapezoidBoxComponent(const FObjectInitializer& ObjectInitializer);

    /** Demi-profondeur (axe X local) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Shape, meta=(ClampMin=0))
    float HalfDepth = 100.f;

    /** Demi-hauteur (axe Z local) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Shape, meta=(ClampMin=0))
    float HalfHeight = 50.f;

    /** Demi-largeur (axe Y local) de la face AVANT (+X) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Shape, meta=(ClampMin=0))
    float FrontHalfWidth = 100.f;

    /** Demi-largeur (axe Y local) de la face ARRIÈRE (-X) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Shape, meta=(ClampMin=0))
    float BackHalfWidth = 30.f;

    UFUNCTION(BlueprintCallable, Category="Components|TrapezoidBox")
    void SetShapeSize(float InHalfDepth, float InHalfHeight, float InFrontHalfWidth, float InBackHalfWidth);

    /** Test d'un point monde (utile pour le suivi Enter/Exit manuel) */
    UFUNCTION(BlueprintCallable, Category="Components|TrapezoidBox")
    bool IsLocationInShape(const FVector& WorldLocation) const;

    /** 8 sommets locaux : 0-3 face arrière, 4-7 face avant */
    void BuildVertices(TArray<FVector>& OutVerts) const;

    // UPrimitiveComponent
    virtual FPrimitiveSceneProxy* CreateSceneProxy() override;
    virtual bool IsZeroExtent() const override { return HalfDepth <= 0.f || HalfHeight <= 0.f; }

    // USceneComponent
    virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;

    // UShapeComponent
    virtual void UpdateBodySetup() override;

#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
    bool bBodySetupDirty = true;
};