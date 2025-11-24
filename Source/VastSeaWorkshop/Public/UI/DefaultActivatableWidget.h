// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "DefaultActivatableWidget.generated.h"

struct FUIInputConfig;

UENUM(BlueprintType)
enum class EGlobalWidgetInputMode : uint8
{
	Default,
	GameAndMenu,
	Game,
	Menu
};
/**
 * 
 */
UCLASS(Abstract, Blueprintable)
class VASTSEAWORKSHOP_API UDefaultActivatableWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UDefaultActivatableWidget(const FObjectInitializer& ObjectInitializer);
	
	//~UCommonActivatableWidget interface
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
	//~End of UCommonActivatableWidget interface
protected:
	UPROPERTY(EditDefaultsOnly, Category = Input)
	EGlobalWidgetInputMode InputConfig = EGlobalWidgetInputMode::Default;
	/** The desired mouse behavior when the game gets input. */
	UPROPERTY(EditDefaultsOnly, Category = Input)
	EMouseCaptureMode GameMouseCaptureMode = EMouseCaptureMode::CapturePermanently;
};
