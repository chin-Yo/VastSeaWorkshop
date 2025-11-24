// Fill out your copyright notice in the Description page of Project Settings.


#include "Rope.h"

#include "Kismet/KismetSystemLibrary.h"


// Sets default values
ARope::ARope()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ARope::BeginPlay()
{
	Super::BeginPlay();

	// 清理旧数据，以防万一
	Points.Empty();
	Constraints.Empty();
	
	for (int i = 0; i < NumParticles; ++i)
	{
		PointPhyData p;
		p.Position = FVector(i * Spacing, 0.0f, 0.0f) + GetActorLocation();
		p.PreviousPosition = p.Position;
		p.Acceleration = FVector::ZeroVector;
		if (i == 0)
		{
			p.bIsFixed = true;
			p.Tag = ERopePointTag::First;
		}
		Points.Add(p);
	}
	
	// 注意：这里不再标记最后一个点为 Final
	// Points[Points.Num() - 1].Tag = ERopePointTag::Final;

	for (int i = 0; i < Points.Num() - 1; ++i)
	{
		Constraint C;
		C.ParticleIndexA = i;
		C.ParticleIndexB = i + 1;
		C.DesiredDistance = Spacing; // 使用你在属性中定义的Spacing变量
		Constraints.Add(C);
	}

	// 确保AttachedComponent的物理模拟是开启的
	if (AttachedComponent)
	{
		AttachedComponent->SetSimulatePhysics(true);
	}
}

void ARope::SimulateVerlet(float DeltaTime, TArray<PointPhyData>& InPoints)
{
	// 为每个点应用Verlet积分
	for (PointPhyData& p : InPoints)
	{
		// 保存当前位置，作为下一帧的"上一帧位置"
		FVector PositionCopy = p.Position;

		// Verlet 积分公式:
		// p.position = 2 * p.position - p.previousPosition + (DeltaTime^2) * p.getAcceleration()
		// 注意: 这里假设 p.Acceleration 已经在本帧开始时被正确计算好了。
		p.Position = 2.0f * p.Position - p.PreviousPosition + (DeltaTime * DeltaTime) * p.Acceleration;

		// 更新"上一帧位置"为刚刚保存的旧位置
		p.PreviousPosition = PositionCopy;
	}
}

void ARope::ApplyConstraints(TArray<PointPhyData>& InPoints, const TArray<Constraint>& InConstraints, int NumIterations)
{
	for (int Iteration = 0; Iteration < NumIterations; ++Iteration)
	{
		for (const Constraint& C : InConstraints)
		{
			// 获取两个粒子的引用
			PointPhyData& p1 = InPoints[C.ParticleIndexA];
			PointPhyData& p2 = InPoints[C.ParticleIndexB];

			// 应用约束
			RelaxConstraint(p1, p2, C.DesiredDistance);
		}
	}
}

void ARope::RelaxConstraint(PointPhyData& p1, PointPhyData& p2, float DesiredDistance)
{
	// 计算当前距离向量
	FVector Delta = p2.Position - p1.Position;
	float CurrentDistance = Delta.Size();

	// 如果距离已经是期望值或非常接近，跳过
	if (CurrentDistance < KINDA_SMALL_NUMBER) return;

	// 计算单位方向向量（从 p1 指向 p2）
	FVector Direction = Delta.GetSafeNormal(); // GetSafeNormal 防止除零

	// 计算距离差值
	float DeltaD = CurrentDistance - DesiredDistance;

	// 如果两个都固定，啥也不做
	if (p1.bIsFixed && p2.bIsFixed) return;

	if (p1.bIsFixed)
	{
		// 只移动 p2
		p2.Position -= Direction * DeltaD;
	}
	else if (p2.bIsFixed)
	{
		// 只移动 p1
		p1.Position += Direction * DeltaD;
	}
	else
	{
		// 两个都移动
		p1.Position += Direction * (DeltaD * 0.5f);
		p2.Position -= Direction * (DeltaD * 0.5f);
	}
}

// Called every frame
void ARope::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	for (auto& p : Points)
	{
		p.Acceleration = FVector::ZeroVector;
	}
	
	for (auto& p : Points)
	{
		p.Acceleration += Gravity;
	}
	SimulateVerlet(DeltaTime, Points);
	// 4. 应用约束（Jakobsen 方法）
	ApplyConstraints(Points, Constraints, 5); // 5 次迭代通常足够

	ApplyAttachment(DeltaTime);
	for (PointPhyData& p : Points)
	{
		// 不要对固定点或被附加的点施加阻尼，它们的位置由其他逻辑决定
		if (p.bIsFixed) continue; 
        
		// 如果有附件，最后一个点由刚体驱动，我们不应该在这里对其施加阻尼
		if (AttachedComponent && &p == &Points.Last()) continue;

		p.PreviousPosition = FMath::Lerp(p.PreviousPosition, p.Position, Damp);
	}
	
	// 6. 锁定固定点的位置 (这一步非常重要，确保绳索起点固定)
	PointPhyData& FirstPoint = Points[0];
	if (FirstPoint.bIsFixed)
	{
		FirstPoint.Position = GetActorLocation();
		FirstPoint.PreviousPosition = FirstPoint.Position;
	}
	
	for (int i = 0; i < Points.Num(); ++i)
	{
		UKismetSystemLibrary::DrawDebugSphere(GetWorld(), Points[i].Position, 10.0f, 8, FColor::Red, 0.0f, 1.0f);
	}
	
}

void ARope::ApplyAttachment(float DeltaTime)
{
	if (!AttachedComponent || !AttachedComponent->IsSimulatingPhysics())
	{
		return;
	}

	// === 第1部分：刚体 -> 绳索 ===
	// 获取刚体上附件点的当前世界位置和速度

	FVector AttachmentLocation = AttachedComponent->GetSocketLocation(AttachmentSocketName);
	FVector AttachmentVelocity = AttachedComponent->GetPhysicsLinearVelocityAtPoint(AttachmentLocation);

	// === 第2部分：绳索 -> 刚体 (计算并施加力) ===
	// 最后一个绳索粒子
	PointPhyData& LastPoint = Points.Last();
	// 倒数第二个绳索粒子
	const PointPhyData& SecondToLastPoint = Points[Points.Num() - 2];
	
	// 使用弹簧-阻尼模型（Spring-Damper）来计算拉力，这是最稳定和常用的方法
	// 1. 弹簧力 (Hooke's Law): F = k * x
	// 这里的 "x" 是倒数第二个点和刚体附件点之间的距离与绳索期望长度之差
	const FVector SpringDirection = AttachmentLocation - SecondToLastPoint.Position;
	const float CurrentDistance = SpringDirection.Size();
	const float RestDistance = Constraints.Last().DesiredDistance; // 最后一节绳索的长度
	
	const FVector ForceDirection = SpringDirection.GetSafeNormal();
	const FVector SpringForce = ForceDirection * (CurrentDistance - RestDistance) * AttachmentStiffness;

	// 2. 阻尼力: F = c * v
	// "v" 是刚体附件点和绳索末端（由倒数第二个点推断）的相对速度
	const FVector RopeEndVelocity = (LastPoint.Position - LastPoint.PreviousPosition) / DeltaTime;
	const FVector RelativeVelocity = AttachmentVelocity - RopeEndVelocity;
	const FVector DampingForce = RelativeVelocity * AttachmentDamping;

	// 3. 计算总力并施加到刚体上
	// 我们只在绳子被拉伸时施加力（弹簧力方向和从绳子到物体的方向相反）
	if (CurrentDistance > RestDistance)
	{
		const FVector TotalForce = -(SpringForce + DampingForce);
		AttachedComponent->AddForceAtLocation(TotalForce, AttachmentLocation);
	}

	// === 第3部分：同步绳索末端的位置 ===
	// 在施加力之后，将绳索的最后一个点强制移动到刚体的附件点上
	// 这是为了确保绳索“粘”在物体上
	LastPoint.Position = AttachmentLocation;
	LastPoint.PreviousPosition = AttachmentLocation - (AttachmentVelocity * DeltaTime);
}

