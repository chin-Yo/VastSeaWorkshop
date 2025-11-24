// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Buoyancy/PontoonBuoyancyComponent.h"

// Sets default values for this component's properties
UPontoonBuoyancyComponent::UPontoonBuoyancyComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPontoonBuoyancyComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UPontoonBuoyancyComponent::ComputeBuoyancy(FSpherePontoon& Pontoon, float ForwardSpeedKmh)
{
	AActor* Owner = GetOwner();
	check(Owner);

	auto ComputeBuoyantForce = [&](FVector CenterLocation, float Radius, float InBuoyancyCoefficient, float CurrentWaterLevel) -> float
	{
		const float Bottom = CenterLocation.Z - Radius;
		const float SubDiff = FMath::Clamp(CurrentWaterLevel - Bottom, 0.f, 2.f * Radius);

		// The following was obtained by integrating the volume of a sphere
		// over a linear section of SubmersionDiff length.
		/* 球体浸没体积公式（通过积分推导）：
		* V = (π/3) * h² * (3R - h)
		* 其中 h = 浸没深度(SubDiff), R = 球体半径
		* 推导参考：https://mathworld.wolfram.com/SphericalCap.html
		*/
		static const float Pi = (float)PI;
		const float SubDiffSq = SubDiff * SubDiff;
		const float SubVolume = (Pi / 3.f) * SubDiffSq * ((3.f * Radius) - SubDiff);

#if ENABLE_DRAW_DEBUG

#endif

		check(SimulatingComponent && SimulatingComponent->GetBodyInstance());
		const float VelocityZ = SimulatingComponent->GetBodyInstance()->GetUnrealWorldVelocity().Z;
		/* 阻尼力计算（两种类型叠加）：
		* 1. 一阶阻尼（线性阻尼）：模拟流体粘滞阻力 F = -k₁·v
		*    - 低速时主导作用
		* 2. 二阶阻尼（二次阻尼）：模拟湍流压差阻力 F = -k₂·v²·sign(v)
		*    - 高速时主导作用
		* 参考：https://www.grc.nasa.gov/www/k-12/airplane/drageq.html
		*/
		const float FirstOrderDrag = BuoyancySetting.BuoyancyDamp * VelocityZ;
		const float SecondOrderDrag = FMath::Sign(VelocityZ) * BuoyancySetting.BuoyancyDamp2 * VelocityZ * VelocityZ;
		const float DampingFactor = -FMath::Max(FirstOrderDrag + SecondOrderDrag, 0.f);
		// The buoyant force scales with submersed volume
		return SubVolume * (InBuoyancyCoefficient) + DampingFactor;
	};
	const float MinVelocity = BuoyancySetting.BuoyancyRampMinVelocity;
	const float MaxVelocity = BuoyancySetting.BuoyancyRampMaxVelocity;
	const float RampFactor = FMath::Clamp((ForwardSpeedKmh - MinVelocity) / (MaxVelocity - MinVelocity), 0.f, 1.f);
	const float BuoyancyRamp = RampFactor * (BuoyancySetting.BuoyancyRampMax - 1);
	float BuoyancyCoefficientWithRamp = BuoyancySetting.BuoyancyCoefficient * (1 + BuoyancyRamp);

	const float BuoyantForce = FMath::Clamp(ComputeBuoyantForce(Pontoon.CenterLocation, Pontoon.Radius, BuoyancyCoefficientWithRamp, Pontoon.WaterHeight), 0.f, BuoyancySetting.MaxBuoyantForce);
	Pontoon.LocalForce = FVector::UpVector * BuoyantForce * Pontoon.PontoonCoefficient;
	
}


// Called every frame
void UPontoonBuoyancyComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

