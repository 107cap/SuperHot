// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Weapon/WeaponBase.h"
#include "Shotgun.generated.h"

/**
 * 
 */
UCLASS()
class SUPERHOT2_API AShotgun : public AWeaponBase
{
	GENERATED_BODY()
	
public:
	AShotgun();

	virtual void Fire() override;

	virtual void OnFireCooldownComplete() override;
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float NumofShot;
};
