// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DefaultActivatableWidget.h"
#include "DefaultHUDLayout.generated.h"

/**
 * 
 */
UCLASS(Abstract, BlueprintType, Blueprintable, Meta = (DisplayName = "Default HUD Layout", Category = "VSW|HUD"))
class VASTSEAWORKSHOP_API UDefaultHUDLayout : public UDefaultActivatableWidget
{
	GENERATED_BODY()
public:
	
	UDefaultHUDLayout(const FObjectInitializer& ObjectInitializer);

	virtual void NativeOnInitialized() override;

protected:
	void HandleEscapeAction();

	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UCommonActivatableWidget> EscapeMenuClass;
};
