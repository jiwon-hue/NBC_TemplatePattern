#include "Shotgun.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/ArrowComponent.h"
#include "Engine/World.h"


void AShotgun::Reload_Implementation()
{
	Super::Reload_Implementation();
}

void AShotgun::PlayEffects_Implementation()
{
	if (ShotgunSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ShotgunSound, GetActorLocation());
	}
}

void AShotgun::ProcessFiring_Implementation()
{
	if (!FirePoint) return;

	const FVector Start = FirePoint->GetComponentLocation();
	const FVector ForwardDir = FirePoint->GetForwardVector();

	FHitResult HitResult;
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);

	for (int32 i = 1; i <= NumberOfPellets; ++i)
	{
		FVector RandomDir = FMath::VRandCone(ForwardDir, FMath::DegreesToRadians(ConeHalfAngleDegrees));

		const FVector End = (RandomDir * Range) + Start;

		bool bHit = UKismetSystemLibrary::LineTraceSingle(
			this,
			Start,
			End,
			UEngineTypes::ConvertToTraceType(ECC_Visibility),
			false,
			ActorsToIgnore,
			EDrawDebugTrace::ForDuration,
			HitResult,
			true,
			FLinearColor::Red,
			FLinearColor::Green,
			5.0f
		);

		if (bHit)
		{
			AActor* HitActor = HitResult.GetActor();
			if (HitActor)
			{
				UGameplayStatics::ApplyDamage(
					HitActor,
					DamagePerHit,
					GetInstigatorController(),
					this,
					UDamageType::StaticClass()
				);
			}
		}
	}

	// ¹Ýµ¿
	if (AActor* MyOwner = GetOwner())
	{
		MyOwner->SetActorLocation(FMath::VInterpTo(
			MyOwner->GetActorLocation(),
			MyOwner->GetActorLocation() + (MyOwner->GetActorForwardVector() * -Rebound),
			GetWorld()->GetDeltaSeconds(),
			8.0f
		));
	}
}
