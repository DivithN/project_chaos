// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BaseCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

#include "Character/AttributeComponent.h"
#include "Spell/SpellComponent.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());

	SpringArm->TargetArmLength = 300.f;

	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->bUseControllerDesiredRotation = false;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	//attribute component
	AttributeComponent = CreateDefaultSubobject<UAttributeComponent>(TEXT("AttributeComponent"));

	//spell component
	SpellComponent = CreateDefaultSubobject<USpellComponent>(TEXT("SpellComponent"));

}

// Called when the game starts or when spawned
void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	//add mapping context
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
		if (Subsystem)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	if(SpellComponent)
	{
		MaxSpellIndex = SpellComponent->EquippedSpells.Num();
		UE_LOG(LogTemp, Warning, TEXT("Max Spell Index: %d"), MaxSpellIndex);
	}
	
}

// Called every frame
void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//movement
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABaseCharacter::OnMove);

		//look
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABaseCharacter::OnLook);

		//jump
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ABaseCharacter::OnJump);

		//combat mode
		EnhancedInputComponent->BindAction(EnterCombatModeAction, ETriggerEvent::Started, this, &ABaseCharacter::OnEnterCombatMode);
		EnhancedInputComponent->BindAction(EnterCombatModeAction, ETriggerEvent::Completed, this, &ABaseCharacter::OnExitCombatMode);

		//cast spell
		EnhancedInputComponent->BindAction(CastSpellAction, ETriggerEvent::Started, this, &ABaseCharacter::OnCastSpell);

		//switch spell
		EnhancedInputComponent->BindAction(SwitchSpellAction, ETriggerEvent::Started, this, &ABaseCharacter::OnSwitchSpell);

	}

}

void ABaseCharacter::OnMove(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{

		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);


		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);


		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}

}

void ABaseCharacter::OnLook(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ABaseCharacter::OnJump(const FInputActionValue& Value)
{
	Jump();
}

void ABaseCharacter::OnEnterCombatMode(const FInputActionValue& Value)
{
	CurrentPlayerMode = PlayerMode::Combat;
	OnPlayerModeChanged(CurrentPlayerMode);
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->bUseControllerDesiredRotation = true;
	GetCharacterMovement()->MaxWalkSpeed = combatMovementSpeed;
}

void ABaseCharacter::OnExitCombatMode(const FInputActionValue& Value)
{
	CurrentPlayerMode = PlayerMode::Exploration;
	OnPlayerModeChanged(CurrentPlayerMode);
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->bUseControllerDesiredRotation = false;
	GetCharacterMovement()->MaxWalkSpeed = explorationMovementSpeed;
}

void ABaseCharacter::OnCastSpell(const FInputActionValue& Value)
{
	if(CurrentPlayerMode != PlayerMode::Combat)
	{
		return;
	}

	CastCurrentSpell(0);
}

void ABaseCharacter::OnSwitchSpell(const FInputActionValue& Value)
{
	if(CurrentPlayerMode != PlayerMode::Combat)
	{
		return;
	}
	CurrentSpellIndex = (CurrentSpellIndex + 1) % MaxSpellIndex;
	UE_LOG(LogTemp, Warning, TEXT("Current Spell Index: %d"), CurrentSpellIndex);
	OnSpellChanged.Broadcast(CurrentSpellIndex, SpellComponent->GetEquippedSpell(CurrentSpellIndex));
}


