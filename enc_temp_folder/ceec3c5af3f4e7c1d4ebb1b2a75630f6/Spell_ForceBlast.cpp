// Fill out your copyright notice in the Description page of Project Settings.


#include "Spell/Spell_ForceBlast.h"

#include "Components/PrimitiveComponent.h"


#include "Engine/OverlapResult.h"

void USpell_ForceBlast::Execute(AActor* Caster, const FSpellTargetData& TargetData)
{
	if (!Caster)
	{
		return;
	}

	UWorld* World = Caster->GetWorld();
	if (!World)
	{
		return;
	}

	const FVector BlastCenter = TargetData.bHasHit ? TargetData.HitResult.ImpactPoint : TargetData.EndLocation;

	TArray<FOverlapResult> OverlapResults;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(ForceBlastOverlap), false, Caster);

	FCollisionShape CollisionShape = FCollisionShape::MakeSphere(BlastRadius);

	const bool bHasOverlap = World->OverlapMultiByObjectType(OverlapResults, BlastCenter, FQuat::Identity, (FCollisionObjectQueryParams::AllDynamicObjects),CollisionShape,Params);

	if(bDrawDebug)
	{
		DrawDebugSphere(World, BlastCenter, BlastRadius, 32, FColor::Red, false, 2.0f);
	}

	if(!bHasOverlap)
	{
		return;
	}

	for(const FOverlapResult& Result : OverlapResults)
	{
		UPrimitiveComponent* PrimComp = Result.GetComponent();
		if(!PrimComp || !PrimComp->IsSimulatingPhysics())
		{
			continue;
		}

		PrimComp->AddRadialImpulse(BlastCenter, BlastRadius, ImpulseStrength, ERadialImpulseFalloff::RIF_Linear, bVelChange);

		if(ForceBlastEffectActorClass)
		{
			FVector EffectLocation = BlastCenter;
			FRotator EffectRotation = FRotator::ZeroRotator;
			World->SpawnActor<AActor>(ForceBlastEffectActorClass, EffectLocation, EffectRotation);
		}
	}
}