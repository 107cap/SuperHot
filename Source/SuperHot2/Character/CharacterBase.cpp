// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/CharacterBase.h"
#include "Weapon/Pistol.h"

// Sets default values
ACharacterBase::ACharacterBase()
{
	DefaultWeaponClass = APistol::StaticClass();
}

void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();

	// 기본 무기 생성 및 장착
	if (DefaultWeaponClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();

		AWeaponBase* NewWeapon = GetWorld()->SpawnActor<AWeaponBase>(DefaultWeaponClass, SpawnParams);
		if (NewWeapon)
		{
			EquipWeapon(NewWeapon);
		}
	}
}
void ACharacterBase::EquipWeapon(AWeaponBase* NewWeapon)
{
	if (NewWeapon)
	{
		Weapon = NewWeapon;

		// 무기를 캐릭터의 손에 부착
		FName WeaponSocketName = TEXT("RightHandGunSocket");
		if (GetMesh()->DoesSocketExist(WeaponSocketName))
		{
			NewWeapon->AttachToComponent(GetMesh(),
				FAttachmentTransformRules::SnapToTargetIncludingScale,
				WeaponSocketName);
		}
		else
		{
			// 소켓이 없으면 그냥 캐릭터에 부착
			NewWeapon->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
			UE_LOG(LogTemp, Warning, TEXT("Weapon socket not found, attached to actor"));
		}
	}
}

void ACharacterBase::Fired()
{
	UE_LOG(LogTemp, Log, TEXT("Character Fire"));
	Weapon->Fire();
}

FVector ACharacterBase::GetFireDirection()
{
	return FVector();
}

FVector ACharacterBase::GetFireStartLocation()
{
	return FVector();
}


