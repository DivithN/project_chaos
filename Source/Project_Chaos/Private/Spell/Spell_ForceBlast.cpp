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

	if (ForceBlastEffectActorClass)
	{
		FVector EffectLocation = BlastCenter;
		FRotator EffectRotation = FRotator::ZeroRotator;
		World->SpawnActor<AActor>(ForceBlastEffectActorClass, EffectLocation, EffectRotation);
	}
}