// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/WeaponOwner.h"
#include "CharacterBase.generated.h"

UENUM()
enum class ECharacterType : uint8
{
	Player,
	Enemy
};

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

public:
	// Default Weapon Class
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Weapon)
	TSubclassOf<class AWeaponBase> DefaultWeaponClass;

	// Weapon Management
	void EquipWeapon(class AWeaponBase* NewWeapon);

public:
	// Interface 구현
	virtual void Fired() override;
	virtual FVector GetFireDirection() override;
	virtual FVector GetFireStartLocation() override;	// Weapon

public:
	UPROPERTY(EditAnywhere, Category = CharacterType, Meta = (AllowPrivateAccess = "true"))
	ECharacterType CharacterType; // 플레이어인지 enemy인지
	
};
