// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorComponent/ThirdPersonInputComponent.h"

#include "ModularGameplayTags.h"
#include "GameFramework/Character.h"
#include "ActorComponent/ModularInputConfigComponent.h"

namespace ThirdPersonInputComponent
{
	static constexpr float LookYawRate = 300.0f;
	static constexpr float LookPitchRate = 165.0f;
};


UThirdPersonInputComponent::UThirdPersonInputComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UThirdPersonInputComponent::BindNativeInput(UEnhancedInputLocalPlayerSubsystem* InputLocalPlayerSubsystem, UModularInputConfigComponent* InputConfigComponent,
                                                 const UModularInputConfig* InputConfig)
{
	// Add the key mappings that may have been set by the player
	InputConfigComponent->AddInputMappings(InputConfig, InputLocalPlayerSubsystem);

	InputConfigComponent->BindNativeAction(InputConfig, ModularGameplayTags::InputTag_Move, ETriggerEvent::Triggered,
	                                       this, &ThisClass::Input_Move, /*bLogIfNotFound=*/ false);
	InputConfigComponent->BindNativeAction(InputConfig, ModularGameplayTags::InputTag_Look_Mouse,
	                                       ETriggerEvent::Triggered, this, &ThisClass::Input_LookMouse,
	                                       /*bLogIfNotFound=*/ false);
	InputConfigComponent->BindNativeAction(InputConfig, ModularGameplayTags::InputTag_Look_Stick,
	                                       ETriggerEvent::Triggered, this, &ThisClass::Input_LookStick,
	                                       /*bLogIfNotFound=*/ false);
	InputConfigComponent->BindNativeAction(InputConfig, ModularGameplayTags::InputTag_Crouch, ETriggerEvent::Triggered,
	                                       this, &ThisClass::Input_Crouch, /*bLogIfNotFound=*/ false);
}

void UThirdPersonInputComponent::Input_Move(const FInputActionValue& InputActionValue)
{
	APawn* Pawn = GetPawn<APawn>();

	if (const AController* Controller = Pawn ? Pawn->GetController() : nullptr)
	{
		const FVector2D Value = InputActionValue.Get<FVector2D>();
		const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

		if (Value.X != 0.0f)
		{
			const FVector MovementDirection = MovementRotation.RotateVector(FVector::RightVector);
			Pawn->AddMovementInput(MovementDirection, Value.X);
		}

		if (Value.Y != 0.0f)
		{
			const FVector MovementDirection = MovementRotation.RotateVector(FVector::ForwardVector);
			Pawn->AddMovementInput(MovementDirection, Value.Y);
		}
	}
}

void UThirdPersonInputComponent::Input_LookMouse(const FInputActionValue& InputActionValue)
{
	APawn* Pawn = GetPawn<APawn>();

	if (!Pawn)
	{
		return;
	}
	
	const FVector2D Value = InputActionValue.Get<FVector2D>();

	if (Value.X != 0.0f)
	{
		Pawn->AddControllerYawInput(Value.X);
	}

	if (Value.Y != 0.0f)
	{
		Pawn->AddControllerPitchInput(Value.Y);
	}
}

void UThirdPersonInputComponent::Input_LookStick(const FInputActionValue& InputActionValue)
{
	APawn* Pawn = GetPawn<APawn>();

	if (!Pawn)
	{
		return;
	}
	
	const FVector2D Value = InputActionValue.Get<FVector2D>();

	const UWorld* World = GetWorld();
	check(World);

	if (Value.X != 0.0f)
	{
		Pawn->AddControllerYawInput(Value.X * ThirdPersonInputComponent::LookYawRate * World->GetDeltaSeconds());
	}

	if (Value.Y != 0.0f)
	{
		Pawn->AddControllerPitchInput(Value.Y * ThirdPersonInputComponent::LookPitchRate * World->GetDeltaSeconds());
	}
}

void UThirdPersonInputComponent::Input_Crouch(const FInputActionValue& InputActionValue)
{
	if (ACharacter* Character = GetPawn<ACharacter>())
	{
		if (Character->bIsCrouched)
		{
			Character->Crouch();
		}
		else
		{
			Character->UnCrouch();
		}
	}
}

