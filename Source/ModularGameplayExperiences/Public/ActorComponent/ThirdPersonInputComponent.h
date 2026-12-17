// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ModularInputComponent.h"
#include "ThirdPersonInputComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MODULARGAMEPLAYEXPERIENCES_API UThirdPersonInputComponent : public UModularInputComponent
{
	GENERATED_BODY()

public:
	UThirdPersonInputComponent(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void BindNativeInput(UEnhancedInputLocalPlayerSubsystem* InputLocalPlayerSubsystem,
		UModularInputConfigComponent* InputConfigComponent, const UModularInputConfig* InputConfig) override;
private:
	
	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_LookMouse(const FInputActionValue& InputActionValue);
	void Input_LookStick(const FInputActionValue& InputActionValue);
	void Input_Crouch(const FInputActionValue& InputActionValue);
};
