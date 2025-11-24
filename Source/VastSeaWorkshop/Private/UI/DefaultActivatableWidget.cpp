// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/DefaultActivatableWidget.h"

UDefaultActivatableWidget::UDefaultActivatableWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

TOptional<FUIInputConfig> UDefaultActivatableWidget::GetDesiredInputConfig() const
{
	switch (InputConfig)
	{
	case EGlobalWidgetInputMode::GameAndMenu:
		return FUIInputConfig(ECommonInputMode::All, GameMouseCaptureMode);
	case EGlobalWidgetInputMode::Game:
		return FUIInputConfig(ECommonInputMode::Game, GameMouseCaptureMode);
	case EGlobalWidgetInputMode::Menu:
		return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
	case EGlobalWidgetInputMode::Default:
	default:
		return TOptional<FUIInputConfig>();
	}
}
