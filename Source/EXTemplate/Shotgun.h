// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponTemplateBase.h"
#include "Shotgun.generated.h"

UCLASS()
class EXTEMPLATE_API AShotgun : public AWeaponTemplateBase
{
	GENERATED_BODY()
	
public:
	virtual void Reload_Implementation() override;
	virtual void PlayEffects_Implementation() override;
	virtual void ProcessFiring_Implementation() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sound")
	USoundBase* ShotgunSound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 NumberOfPellets = 8;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ConeHalfAngleDegrees = 5.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Rebound = 50.0f;
};
