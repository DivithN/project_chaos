// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpellComponent.generated.h"

class UAttributeComponent;
class USpellBase;






UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECT_CHAOS_API USpellComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USpellComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY()
	TObjectPtr<AActor> OwnerActor = nullptr;

	UPROPERTY()
	TObjectPtr<UAttributeComponent> AttributeComponent = nullptr;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Spell")
	int NumberOfSpells = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Spell")
	TArray<TObjectPtr<USpellBase>> KnownSpells;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Spell")
	TArray<TObjectPtr<USpellBase>> EquippedSpells;


	UFUNCTION(BlueprintCallable, Category = "Spell")
	bool LearnSpell(USpellBase* Spell);

	UFUNCTION(BlueprintCallable, Category = "Spell")
	bool EquipSpell(int SpellIndex, USpellBase* Spell);

	UFUNCTION(BlueprintCallable, Category = "Spell")
	bool CastSpell(int SpellIndex);

	UFUNCTION(BlueprintCallable, Category = "Spell")
	USpellBase* GetEquippedSpell(int SpellIndex) const;

	UFUNCTION(BlueprintCallable, Category = "Spell")
	bool HasSpell(USpellBase* Spell) const;


		
};
