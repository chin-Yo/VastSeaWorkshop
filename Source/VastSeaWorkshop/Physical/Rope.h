// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Rope.generated.h"

UENUM()
enum ERopePointTag
{
	First,
	Default,
	Final
};



struct PointPhyData
{
	FVector Position;
	FVector PreviousPosition;
	//FVector Velocity;
	FVector Acceleration;

	bool bIsFixed = false;
	ERopePointTag Tag = ERopePointTag::Default;
	FVector FixedPosition;
};

struct Constraint
{
	int ParticleIndexA;     // 第一个粒子的索引
	int ParticleIndexB;     // 第二个粒子的索引
	float DesiredDistance;  // 期望距离（比如绳子每节长度）
};

UCLASS()
class VASTSEAWORKSHOP_API ARope : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARope();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rope | Init")
	float Spacing = 50.0f; // 每个粒子间距 50 cm

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rope | Init")
	int NumParticles = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rope")
	FVector Gravity{0.0f, 0.0f, -9.8f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Rope")
	float Damp = 0.98f;
protected:
	TArray<PointPhyData> Points;
	TArray<Constraint> Constraints;
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void SimulateVerlet(float DeltaTime, TArray<PointPhyData>& Points);
	void ApplyConstraints(TArray<PointPhyData>& Points, const TArray<Constraint>& Constraints, int NumIterations = 5);
	void RelaxConstraint(PointPhyData& p1, PointPhyData& p2, float DesiredDistance);

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	/** The component (like a static mesh) that the end of the rope will attach to. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rope Attachment")
	TObjectPtr<UPrimitiveComponent> AttachedComponent;

	/** The name of the socket on the AttachedComponent to attach to. If NAME_None, will use component's origin. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rope Attachment")
	FName AttachmentSocketName;

	/** How strongly the rope pulls the attached object. A higher value makes the connection stiffer. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rope Attachment", meta = (ClampMin = "0.0"))
	float AttachmentStiffness = 5000.0f;

	/** How much the connection resists oscillation. Helps stabilize the connection. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Rope Attachment", meta = (ClampMin = "0.0"))
	float AttachmentDamping = 100.0f;

private:
	// Helper function for the new logic
	void ApplyAttachment(float DeltaTime);
};
