// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonGameInstance.h"
#include "SingleGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class VASTSEAWORKSHOP_API USingleGameInstance : public UCommonGameInstance
{
	GENERATED_BODY()
public:

	virtual void OnStart() override;

	virtual void Shutdown() override;

protected:
};
