// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Spell/SpellBase.h"

#include "Spell_ForceBlast.generated.h"


/**
 * 
 */
UCLASS(BlueprintType)
class PROJECT_CHAOS_API USpell_ForceBlast : public USpellBase
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ForceBlast")
	float BlastRadius = 500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ForceBlast")
	float ImpulseStrength = 2000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ForceBlast")
	bool bVelChange = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ForceBlast")
	TSubclassOf<AActor> ForceBlastEffectActorClass;

protected:

	virtual void Execute(AActor* Caster, const FSpellTargetData& TargetData) override;
};
