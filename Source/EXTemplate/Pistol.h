// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponTemplateBase.h"
#include "Pistol.generated.h"

UCLASS()
class EXTEMPLATE_API APistol : public AWeaponTemplateBase
{
	GENERATED_BODY()
	
public:
	virtual void Reload_Implementation() override;
	virtual void PlayEffects_Implementation() override;
	virtual void ProcessFiring_Implementation() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sound")
	USoundBase* PistolSound;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Rebound = 15.0f;
};
