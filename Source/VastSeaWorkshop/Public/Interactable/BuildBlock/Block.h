// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Block.generated.h"

class ABlock;

USTRUCT(BlueprintType)
struct FBlockResource : public FTableRowBase
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Block Resource")
	FText Title;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Block Resource")
	TSubclassOf<ABlock> TargetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Block Resource")
	UTexture2D *UIIcon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Block Resource")
	int32 Cost;
};

UCLASS()
class VASTSEAWORKSHOP_API ABlock : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABlock();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
