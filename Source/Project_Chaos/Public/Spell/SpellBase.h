// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SpellBase.generated.h"


UENUM()
enum class ESpellTargetingMode : uint8
{
	Self UMETA(DisplayName = "Self"),
	SphereTrace UMETA(DisplayName = "Sphere Trace"),
	LineTrace UMETA(DisplayName = "Line Trace")
};

USTRUCT(BlueprintType)
struct FSpellTargetData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	bool bHasHit = false;

	UPROPERTY(BlueprintReadOnly)
	FHitResult HitResult;

	UPROPERTY(BlueprintReadOnly)
	FVector StartLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly)
	FVector EndLocation = FVector::ZeroVector;
};

/**
 * 
 */
UCLASS()
class PROJECT_CHAOS_API USpellBase : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	FName SpellName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	float CooldownTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	float ManaCost = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Targeting")
	ESpellTargetingMode TargetingMode = ESpellTargetingMode::SphereTrace;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Targeting")
	float CastDistance = 1500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Targeting")
	float SphereRadius = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Targeting")
	bool bDrawDebug = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trace")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

public:
		
	UFUNCTION(BlueprintCallable, Category = "Spell")
	void CastSpell(AActor* Caster);

protected:

	virtual void Execute(AActor* Caster, const FSpellTargetData& TargetData);

	virtual FSpellTargetData MakeTargetData(AActor* Caster) const;
	
};
