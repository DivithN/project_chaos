// Fill out your copyright notice in the Description page of Project Settings.


#include "Spell/SpellBase.h"

#include "Engine/World.h"
#include "Character/BaseCharacter.h"
#include "Camera/CameraComponent.h"

void USpellBase::CastSpell(AActor* Caster)
{
	if(!Caster)
	{
		return;
	}
	const FSpellTargetData TargetData = MakeTargetData(Caster);

	Execute(Caster, TargetData);
}

void USpellBase::Execute(AActor* Caster, const FSpellTargetData& TargetData)
{
	//base no implementation.
}

FSpellTargetData USpellBase::MakeTargetData(AActor* Caster) const
{
	FSpellTargetData TargetData;
	TargetData.bHasHit = false;

	if(!Caster)
	{
		return TargetData;
	}

	UWorld* World = Caster->GetWorld();
	if(!World)
	{
		return TargetData;
	}

	FVector StartLocation = Caster->GetActorLocation();
	FVector EndLocation = StartLocation + Caster->GetActorForwardVector() * CastDistance;

	if (ABaseCharacter* PawnCaster = Cast<ABaseCharacter>(Caster))
	{
		if (PawnCaster->Camera)
		{
			StartLocation = PawnCaster->Camera->GetComponentLocation();
			EndLocation = StartLocation + PawnCaster->Camera->GetForwardVector() * CastDistance;
		}
	}



	TargetData.StartLocation = StartLocation;
	TargetData.EndLocation = EndLocation;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(SpellTrace), false, Caster);
	Params.AddIgnoredActor(Caster);

	FHitResult HitResult;

	if (TargetingMode == ESpellTargetingMode::Self)
	{
		TargetData.bHasHit = true;
		TargetData.HitResult = FHitResult(Caster, nullptr, Caster->GetActorLocation(), Caster->GetActorUpVector());
		return TargetData;
	}

	if(TargetingMode == ESpellTargetingMode::LineTrace)
	{
		TargetData.bHasHit = World->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, Params);
	}
	else if(TargetingMode == ESpellTargetingMode::SphereTrace)
	{
		TargetData.bHasHit = World->SweepSingleByChannel(HitResult, StartLocation, EndLocation, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(SphereRadius), Params);
	}

	if(TargetData.bHasHit)
	{
		TargetData.HitResult = HitResult;
	}

	if(bDrawDebug)
	{
		DrawDebugLine(World, StartLocation, EndLocation, TargetData.bHasHit ? FColor::Red : FColor::Green, false, 2.0f, 0, 2.0f);

		if(TargetingMode == ESpellTargetingMode::SphereTrace)
		{
			DrawDebugSphere(World, StartLocation, SphereRadius, 16, FColor::Cyan, false, 1.5f);
			DrawDebugSphere(World, EndLocation, SphereRadius, 16, FColor::Cyan, false, 1.5f);
		}
		if(TargetData.bHasHit)
		{
			DrawDebugPoint(World, HitResult.ImpactPoint, 10.0f, FColor::Yellow, false, 2.0f);
		}
	}

	return TargetData;

}
