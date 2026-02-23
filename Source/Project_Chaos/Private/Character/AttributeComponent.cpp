// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AttributeComponent.h"

// Sets default values for this component's properties
UAttributeComponent::UAttributeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAttributeComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...

	currentHealth = MaxHealth;
	currentMana = MaxMana;
	
}


// Called every frame
void UAttributeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAttributeComponent::applyDamage(float damageAmount)
{
	if (damageAmount <= 0.f || currentHealth <= 0.f)
	{
		return;
	}
	float oldHealth = currentHealth;
	currentHealth = FMath::Clamp(currentHealth - damageAmount, 0.f, MaxHealth);
	float delta = currentHealth - oldHealth;
	OnHealthChanged.Broadcast(currentHealth, delta);
}

void UAttributeComponent::heal(float healAmount)
{
	if (healAmount <= 0.f)
	{
		return;
	}
	float oldHealth = currentHealth;
	currentHealth = FMath::Clamp(currentHealth + healAmount, 0.f, MaxHealth);
	float delta = currentHealth - oldHealth;
	OnHealthChanged.Broadcast(currentHealth, delta);
}

bool UAttributeComponent::consumeMana(float manaAmount)
{
	if (manaAmount <= 0.f || currentMana < manaAmount)
	{
		return false;
	}
	float oldMana = currentMana;
	currentMana = FMath::Clamp(currentMana - manaAmount, 0.f, MaxMana);
	float delta = currentMana - oldMana;
	OnManaChanged.Broadcast(currentMana, delta);
	return true;
}

void UAttributeComponent::addMana(float manaAmount)
{
	if( manaAmount <= 0.f)
	{
		return;
	}
	float oldMana = currentMana;
	currentMana = FMath::Clamp(currentMana + manaAmount, 0.f, MaxMana);
	float delta = currentMana - oldMana;
	OnManaChanged.Broadcast(currentMana, delta);
}

