// Fill out your copyright notice in the Description page of Project Settings.


#include "CppActor.h"

// Sets default values
ACppActor::ACppActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// (C) 在C++中，我们通常会在这里创建一个默认的组件。
	// 这一步是C++与Puerts的一个小区别，但我们稍后会解释为什么这不影响最终结果。
	//CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DefaultMeshComponent"));
	//RootComponent = CubeMesh;

	RotationSpeed = FRotator(0.f, 90.f, 0.f);
}

// Called when the game starts or when spawned
void ACppActor::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void ACppActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// (D) 逻辑和TS版本完全一样
	if (CubeMesh) // 安全检查
	{
		FRotator CurrentRotation = CubeMesh->GetRelativeRotation();
		FRotator NewRotation = CurrentRotation + (RotationSpeed * DeltaTime);
		CubeMesh->SetRelativeRotation(NewRotation);
	}

}

