// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/WeaponOwner.h"
#include "CharacterBase.generated.h"

UCLASS()
class SUPERHOT2_API ACharacterBase : public ACharacter, public IWeaponOwner
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterBase();

protected:
	virtual void BeginPlay() override;

public:
	// Weapon
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class AWeaponBase> Weapon;

	// Default Weapon Class
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Weapon)
	TSubclassOf<class AWeaponBase> DefaultWeaponClass;

	// Interface 구현
	virtual void Fired() override;
	virtual FVector GetFireDirection() override;
	virtual FVector GetFireStartLocation() override;	// Weapon

	// Weapon Management
	void EquipWeapon(class AWeaponBase* NewWeapon);
};
