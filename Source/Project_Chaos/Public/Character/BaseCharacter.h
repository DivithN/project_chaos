// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "InputActionValue.h"

#include "BaseCharacter.generated.h"



class UInputAction;
class UInputMappingContext;

class UAttributeComponent;

class USpellComponent;

UENUM(BlueprintType)
enum class PlayerMode : uint8
{
	Exploration,
	Combat
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSpellChanged, int, SpellIndex, USpellBase*, NewSpell);

UCLASS()
class PROJECT_CHAOS_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//Mapping Context
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	//Input Actions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction;

	//look action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LookAction;

	//jump action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* JumpAction;

	//combat mode enter action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* EnterCombatModeAction;

	//cast spell action
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* CastSpellAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* SwitchSpellAction;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnSpellChanged OnSpellChanged;

	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpringArm")
	float ExplorationSpringArmLength = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpringArm")
	float CombatSpringArmLength = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpringArm")
	float SpringArmTransitionSpeed = 5.0f;

	//not using yet
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpringArm")
	FVector ExplorationSpringArmSocketOffset = FVector(0.f, 50.f, 50.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpringArm")
	FVector CombatSpringArmSocketOffset = FVector(0.f, 30.f, 30.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	float explorationMovementSpeed = 600.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	float combatMovementSpeed = 300.0f;


	UFUNCTION(BlueprintImplementableEvent, Category = "Camera")
	void OnPlayerModeChanged(PlayerMode NewPlayerMode);

	UFUNCTION(BlueprintImplementableEvent, Category = "Player")
	void CastCurrentSpell(int SpellIndex);

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	UAttributeComponent* AttributeComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	USpellComponent* SpellComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player")
	PlayerMode CurrentPlayerMode = PlayerMode::Exploration;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player")
	int CurrentSpellIndex = 0;

	int MaxSpellIndex = 0;

public:
	
	//movement code
	void OnMove(const FInputActionValue& Value);
	void OnLook(const FInputActionValue& Value);
	void OnJump(const FInputActionValue& Value);

	void OnEnterCombatMode(const FInputActionValue& Value);
	void OnExitCombatMode(const FInputActionValue& Value);
	void OnCastSpell(const FInputActionValue& Value);

	void OnSwitchSpell(const FInputActionValue& Value);


};
