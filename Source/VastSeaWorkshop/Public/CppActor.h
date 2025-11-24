// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h" // 必须包含组件的头文件
#include "CppActor.generated.h"

UCLASS()
class VASTSEAWORKSHOP_API ACppActor : public AActor
{
	GENERATED_BODY()

public:
	ACppActor();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// (A) 这就是C++版本的“@$property”！
	// UPROPERTY 宏将这个C++变量暴露给UE编辑器和蓝图。
	// - VisibleAnywhere: 在Details面板中随处可见。
	// - BlueprintReadWrite: 允许蓝图读取和写入这个变量。
	// - Category: 在Details面板中为这个属性指定一个分组，便于查找。
	UPROPERTY(EditAnywhere, Instanced, Category = "cpp")
	UStaticMeshComponent* CubeMesh; // C++版本的“插槽”

	// (B) 暴露旋转速度变量
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	FRotator RotationSpeed;

};
