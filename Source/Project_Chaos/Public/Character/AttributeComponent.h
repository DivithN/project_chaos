// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, NewHealth, float, Delta);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnManaChanged, float, NewMana, float, Delta);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECT_CHAOS_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAttributeComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxMana = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float ManaRegenRate = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float currentHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes") 
	float currentMana = 100.f;

public:

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnManaChanged OnManaChanged;
	
	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void applyDamage(float damageAmount);

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void heal(float healAmount);

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	bool consumeMana(float manaAmount);

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void addMana(float manaAmount);

	float getCurrentHealth() const { return currentHealth; }
	float getCurrentMana() const { return currentMana; }
	float getMaxHealth() const { return MaxHealth; }
	float getMaxMana() const { return MaxMana; }

	bool isAlive() const { return currentHealth > 0.f; }
};
