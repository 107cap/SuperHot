// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/CharacterBase.h"
#include "Weapon/Rifle.h"

// Sets default values
ACharacterBase::ACharacterBase()
{
	DefaultWeaponClass = ARifle::StaticClass();
	// 이렇게 초기화하거나 블루프린트 경로로 _C 접미사를 붙여 경로로 가져올 수도 있음, ConstructorHelpers도 사용해서 초기화 가능
}

void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();

	// 기본 무기 생성 및 장착
	if (DefaultWeaponClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator(); // 원인 제공자를 설정 (주로 데미지나 이벤트 추적용)
		#pragma region exInstigator
				// 무기 시스템의 경우
				//FActorSpawnParameters SpawnParams;
		
				//SpawnParams.Owner = this;        // 무기의 소유자 (누가 가지고 있는가)
				//SpawnParams.Instigator = this;   // 무기를 만든 원인 제공자 (누가 만들었는가)

				//AWeapon* NewWeapon = GetWorld()->SpawnActor<AWeapon>(WeaponClass, SpawnParams);

				// 투사체의 경우
				//FActorSpawnParameters SpawnParams;
				//SpawnParams.Owner = MyWeapon;           // 총알을 소유한 무기
				//SpawnParams.Instigator = MyCharacter;   // 총알을 발사한 캐릭터

				//ABullet* Bullet = GetWorld()->SpawnActor<ABullet>(BulletClass, SpawnParams);
		#pragma endregion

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
				// SnapToTargetIncludingScale
				// 소켓 위치로 이동하고 회전, 스케일을 소켓에 맞춤
				WeaponSocketName);
		}
		else
		{
			// 소켓이 없으면 그냥 캐릭터에 부착
			NewWeapon->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
			// KeepWorldTransform
			// 현재 월드 위치/회전/스케일 유지
			// 부착되지만 위치는 변경되지 않음
			UE_LOG(LogTemp, Warning, TEXT("Weapon socket not found, attached to actor"));
		}
	}
}

void ACharacterBase::Fired()
{
	UE_LOG(LogTemp, Log, TEXT("Character Fire"));
	if (Weapon != nullptr)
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


