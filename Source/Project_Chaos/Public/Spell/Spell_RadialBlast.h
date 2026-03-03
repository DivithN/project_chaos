// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Spell/SpellBase.h"
#include "Spell_RadialBlast.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_CHAOS_API USpell_RadialBlast : public USpellBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ForceBlast")
	float BlastRadius = 500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ForceBlast")
	float ImpulseStrength = 2000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ForceBlast")
	bool bVelChange = true;

protected:

	virtual void Execute(AActor* Caster, const FSpellTargetData& TargetData) override;
	
};
