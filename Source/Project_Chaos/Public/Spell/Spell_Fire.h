// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Spell/SpellBase.h"
#include "Spell_Fire.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_CHAOS_API USpell_Fire : public USpellBase
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fire")
	float DirectDamage = 30.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fire")
	float BurnDuration = 5.0f;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fire")
	bool bRequireDirectHit = true;

protected:
	virtual void Execute(AActor* Caster, const FSpellTargetData& TargetData) override;
	
};
