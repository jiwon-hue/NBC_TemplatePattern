#include "Pistol.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/ArrowComponent.h"
#include "Engine/World.h"

void APistol::Reload_Implementation()
{
	Super::Reload_Implementation();
}

void APistol::PlayEffects_Implementation()
{
	if (PistolSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PistolSound, GetActorLocation());
	}
}

void APistol::ProcessFiring_Implementation()
{
	if (!FirePoint) return;

	const FVector Start = FirePoint->GetComponentLocation();
	const FVector End = Start + (FirePoint->GetForwardVector() * Range);

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);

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