// Fill out your copyright notice in the Description page of Project Settings.


#include "Spell/SpellComponent.h"
#include "Spell/SpellBase.h"
#include "Character/AttributeComponent.h"

// Sets default values for this component's properties
USpellComponent::USpellComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void USpellComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...

	OwnerActor = GetOwner();
	if(OwnerActor)
	{
		AttributeComponent = OwnerActor->FindComponentByClass<UAttributeComponent>();
	}
	
	if(EquippedSpells.Num() != NumberOfSpells)
	{
		EquippedSpells.SetNum(NumberOfSpells);
	}
	
}


// Called every frame
void USpellComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool USpellComponent::LearnSpell(USpellBase* Spell)
{
	if (Spell == nullptr) return false;
	if(KnownSpells.Contains(Spell))
	{
		return false;
	}
	KnownSpells.Add(Spell);
	return true;
}

bool USpellComponent::EquipSpell(int SpellIndex, USpellBase* Spell)
{
	if (Spell == nullptr) return false;
	if(SpellIndex < 0 || SpellIndex >= EquippedSpells.Num())
	{
		return false;
	}
	if(!KnownSpells.Contains(Spell))
	{
		return false;
	}
	EquippedSpells[SpellIndex] = Spell;
	return true;
}

bool USpellComponent::CastSpell(int SpellIndex)
{
	if(!OwnerActor || !AttributeComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpellComponent has no valid owner or attribute component"));
		return false;
	}
	USpellBase* SpellToCast = GetEquippedSpell(SpellIndex);
	if(!SpellToCast)
	{
		UE_LOG(LogTemp, Warning, TEXT("No spell equipped in slot %d"), SpellIndex);
		return false;
	}
	if (!AttributeComponent->consumeMana(SpellToCast->ManaCost))
	{
		UE_LOG(LogTemp, Warning, TEXT("Not enough mana to cast %s"), *SpellToCast->GetName());
		return false;
	}
	SpellToCast->CastSpell(OwnerActor);
	return true;

}

USpellBase* USpellComponent::GetEquippedSpell(int SpellIndex) const
{
	if(SpellIndex < 0 || SpellIndex >= EquippedSpells.Num())
	{
		return nullptr;
	}
	return EquippedSpells[SpellIndex];
}

bool USpellComponent::HasSpell(USpellBase* Spell) const
{
	if (Spell == nullptr) return false;
	if(KnownSpells.Contains(Spell))
	{
		return true;
	}
	return false;
}



