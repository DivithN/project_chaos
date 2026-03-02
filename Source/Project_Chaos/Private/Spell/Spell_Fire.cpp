// Fill out your copyright notice in the Description page of Project Settings.


#include "Spell/Spell_Fire.h"

#include "GameFramework/Actor.h"
#include "Character/AttributeComponent.h"
#include "interface/IFlammableInterface.h"

void USpell_Fire::Execute(AActor* Caster, const FSpellTargetData& TargetData)
{

	if(!Caster)
	{
		return;
	}

	AActor* TargetActor = TargetData.bHasHit ? TargetData.HitResult.GetActor() : nullptr;

	UE_LOG(LogTemp, Log, TEXT("Spell_Fire executed by %s on target %s"), *Caster->GetName(), TargetActor ? *TargetActor->GetName() : TEXT("None"));

	if(bRequireDirectHit && !TargetActor)
	{
		return;
	}

	if(TargetActor)
	{
		if(UAttributeComponent* AttributeComp = TargetActor->FindComponentByClass<UAttributeComponent>())
		{
			AttributeComp->applyDamage(DirectDamage);
		}
	}

	if (TargetActor && TargetActor->GetClass()->ImplementsInterface(UIFlammableInterface::StaticClass()))
	{
		IIFlammableInterface::Execute_Ignite(TargetActor, Caster, BurnDuration);
	}
}
