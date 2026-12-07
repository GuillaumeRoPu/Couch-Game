#include "TrapezoidBoxComponent.h"
#include "PhysicsEngine/BodySetup.h"
#include "PhysicsEngine/ConvexElem.h"
#include "PrimitiveSceneProxy.h"
#include "PrimitiveViewRelevance.h"
#include "SceneManagement.h"
#include "SceneView.h"

UTrapezoidBoxComponent::UTrapezoidBoxComponent(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    ShapeColor = FColor(255, 0, 0, 255);
    bUseEditorCompositing = true;
    // UShapeComponent met bHiddenInGame = true : passe-le à false pour voir la forme en jeu.
}

void UTrapezoidBoxComponent::BuildVertices(TArray<FVector>& V) const
{
    const float D = HalfDepth, H = HalfHeight;
    const float FW = FrontHalfWidth, BW = BackHalfWidth;

    V.Reset();
    // Face arrière (X = -D)
    V.Add(FVector(-D, -BW, -H)); // 0
    V.Add(FVector(-D,  BW, -H)); // 1
    V.Add(FVector(-D,  BW,  H)); // 2
    V.Add(FVector(-D, -BW,  H)); // 3
    // Face avant (X = +D)
    V.Add(FVector( D, -FW, -H)); // 4
    V.Add(FVector( D,  FW, -H)); // 5
    V.Add(FVector( D,  FW,  H)); // 6
    V.Add(FVector( D, -FW,  H)); // 7
}

FBoxSphereBounds UTrapezoidBoxComponent::CalcBounds(const FTransform& LocalToWorld) const
{
    const float W = FMath::Max(FrontHalfWidth, BackHalfWidth);
    const FBox Box(FVector(-HalfDepth, -W, -HalfHeight), FVector(HalfDepth, W, HalfHeight));
    return FBoxSphereBounds(Box).TransformBy(LocalToWorld);
}

bool UTrapezoidBoxComponent::IsLocationInShape(const FVector& WorldLocation) const
{
    // Test en espace local : gère position, rotation et échelle
    const FVector L = GetComponentTransform().InverseTransformPosition(WorldLocation);

    if (FMath::Abs(L.X) > HalfDepth || FMath::Abs(L.Z) > HalfHeight) return false;

    const float T = HalfDepth > 0.f ? (L.X + HalfDepth) / (2.f * HalfDepth) : 0.f; // 0 = arrière, 1 = avant
    const float MaxY = FMath::Lerp(BackHalfWidth, FrontHalfWidth, T);
    return FMath::Abs(L.Y) <= MaxY;
}

void UTrapezoidBoxComponent::UpdateBodySetup()
{
    if (!IsValid(ShapeBodySetup))
    {
        ShapeBodySetup = NewObject<UBodySetup>(this, NAME_None, RF_Transient);
        ShapeBodySetup->CollisionTraceFlag = CTF_UseSimpleAsComplex;
        ShapeBodySetup->AggGeom.ConvexElems.Add(FKConvexElem());

        bUseArchetypeBodySetup = false;
        BodyInstance.BodySetup = ShapeBodySetup;
        bBodySetupDirty = true;
    }

    if (bBodySetupDirty)
    {
        FKConvexElem& Convex = ShapeBodySetup->AggGeom.ConvexElems[0];
        BuildVertices(Convex.VertexData);
        Convex.UpdateElemBox();

        ShapeBodySetup->InvalidatePhysicsData();
        ShapeBodySetup->CreatePhysicsMeshes();

        bBodySetupDirty = false;
    }
}

void UTrapezoidBoxComponent::SetShapeSize(float InHalfDepth, float InHalfHeight,
                                          float InFrontHalfWidth, float InBackHalfWidth)
{
    HalfDepth = InHalfDepth;
    HalfHeight = InHalfHeight;
    FrontHalfWidth = InFrontHalfWidth;
    BackHalfWidth = InBackHalfWidth;
    bBodySetupDirty = true;

    UpdateBounds();
    UpdateBodySetup();
    MarkRenderStateDirty();

    if (bPhysicsStateCreated)
    {
        RecreatePhysicsState();
    }
}

#if WITH_EDITOR
void UTrapezoidBoxComponent::PostEditChangeProperty(FPropertyChangedEvent& E)
{
    bBodySetupDirty = true;
    Super::PostEditChangeProperty(E); // appelle UpdateBodySetup() avant le re-register
}
#endif

// ----------------------- Scene proxy -----------------------

FPrimitiveSceneProxy* UTrapezoidBoxComponent::CreateSceneProxy()
{
    class FTrapezoidSceneProxy final : public FPrimitiveSceneProxy
    {
    public:
        SIZE_T GetTypeHash() const override
        {
            static size_t UniquePointer;
            return reinterpret_cast<size_t>(&UniquePointer);
        }

        FTrapezoidSceneProxy(const UTrapezoidBoxComponent* C)
            : FPrimitiveSceneProxy(C)
            , bDrawOnlyIfSelected(C->bDrawOnlyIfSelected)
            , Color(C->ShapeColor)
            , Thickness(C->LineThickness)
        {
            C->BuildVertices(Verts);
            bWillEverBeLit = false;
        }

        virtual void GetDynamicMeshElements(const TArray<const FSceneView*>& Views,
            const FSceneViewFamily& ViewFamily, uint32 VisibilityMap,
            FMeshElementCollector& Collector) const override
        {
            static const int32 Edges[12][2] = {
                {0,1},{1,2},{2,3},{3,0},   // face arrière
                {4,5},{5,6},{6,7},{7,4},   // face avant
                {0,4},{1,5},{2,6},{3,7}    // liaisons
            };

            const FMatrix& L2W = GetLocalToWorld();

            for (int32 ViewIndex = 0; ViewIndex < Views.Num(); ++ViewIndex)
            {
                if (!(VisibilityMap & (1 << ViewIndex))) continue;

                const FSceneView* View = Views[ViewIndex];
                FPrimitiveDrawInterface* PDI = Collector.GetPDI(ViewIndex);
                const FLinearColor DrawColor =
                    GetViewSelectionColor(Color, *View, IsSelected(), IsHovered(), false, IsIndividuallySelected());

                for (const auto& E : Edges)
                {
                    PDI->DrawLine(L2W.TransformPosition(Verts[E[0]]),
                                  L2W.TransformPosition(Verts[E[1]]),
                                  DrawColor, SDPG_World, Thickness);
                }
            }
        }

        virtual FPrimitiveViewRelevance GetViewRelevance(const FSceneView* View) const override
        {
            const bool bVisibleForSelection = !bDrawOnlyIfSelected || IsSelected();
            const bool bShowForCollision = View->Family->EngineShowFlags.Collision && IsCollisionEnabled();

            FPrimitiveViewRelevance R;
            R.bDrawRelevance = (IsShown(View) && bVisibleForSelection) || bShowForCollision;
            R.bDynamicRelevance = true;
            R.bShadowRelevance = IsShadowCast(View);
            R.bEditorPrimitiveRelevance = UseEditorCompositing(View);
            return R;
        }

        virtual uint32 GetMemoryFootprint() const override { return sizeof(*this) + GetAllocatedSize(); }
        uint32 GetAllocatedSize() const { return FPrimitiveSceneProxy::GetAllocatedSize() + Verts.GetAllocatedSize(); }

    private:
        const uint32 bDrawOnlyIfSelected : 1;
        const FColor Color;
        const float Thickness;
        TArray<FVector> Verts;
    };

    return new FTrapezoidSceneProxy(this);
}