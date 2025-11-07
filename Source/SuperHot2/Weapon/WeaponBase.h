// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile/ProjectileData.h"
#include "Projectile/Projectile.h"
#include "Components/PrimitiveComponent.h"
#include "WeaponBase.generated.h"

UENUM()
enum class EWeaponType : uint8
{
	None,
	Pistol,
	ShotGun,
	Rifle,
};

UCLASS()
class SUPERHOT2_API AWeaponBase : public AActor
{
	GENERATED_BODY()

	public:
	AWeaponBase();

	virtual void Fire();

protected:
	virtual void BeginPlay() override;

	// Stat
	UPROPERTY(Transient, VisibleInstanceOnly, Category = Stat)
	int32 CurrentAmmo;

	UPROPERTY(Transient, VisibleInstanceOnly, Category = Stat)
	int32 MaxAmmo;

	UPROPERTY(VisibleAnywhere, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	float Damage;

	// Fire Rate 관련
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Info", Meta = (AllowPrivateAccess = "true"))
	float FireRate; // 분당 발사 횟수 (RPM)

	// 발사 딜레이
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Info", Meta = (AllowPrivateAccess = "true"))
	float FireDelay; // 발사 간격 (초 단위)

protected:

	// 루트 컴포넌트 (다른 컴포넌트들의 부모)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootSceneComponent;

	//SkeletalMesh
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", Meta = (AllowPrivateAccess = "true")) // meta = private여도 에디터, 블루프린트에서 접근o(리플렉션)
	USkeletalMeshComponent* WeaponMesh; // 컴포넌트

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Info")
	USkeletalMesh* DefaultWeaponMesh; // 실제 쓰는 sm

	// Weapon
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Info")
	EWeaponType WeaponType;

	// Projectile
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Info", Meta = (AllowPrivateAccess = "true"))
	UProjectileData* ProjectileData;

	// Projectile Class - 스폰할 발사체 클래스
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Info", Meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AProjectile> ProjectileClass; // 사용할 projectile

	// 발사 관련
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	uint8 bcanShooting : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Gameplay)
	FVector MuzzleOffset;

	virtual AProjectile* SpawnProjectile();

	FTimerHandle FireCooldownTimerHandle;

	UFUNCTION()
	virtual void OnFireCooldownComplete();

public:
	// getter 함수들
	FORCEINLINE EWeaponType GetWeaponType() const { return WeaponType; }
	FORCEINLINE int32 GetCurrentAmmo() const { return CurrentAmmo; }
	FORCEINLINE int32 GetMaxAmmo() const { return MaxAmmo; }
	FORCEINLINE float GetDamage() const { return Damage; }
	FORCEINLINE USkeletalMeshComponent* GetWeaponMesh() const { return WeaponMesh; }
	FORCEINLINE UProjectileData* GetProjectileData() const { return ProjectileData; }

	//무기 줍기
public:
	// 무기를 드롭할 때 호출
	UFUNCTION(BlueprintCallable)
	void DropWeapon();

	// 무기를 픽업할 때 호출
	UFUNCTION(BlueprintCallable)
	void PickupWeapon();

	// 무기 던지기 관련
	UFUNCTION(BlueprintCallable)
	void ThrowWeapon(const FVector& ThrowDirection, float ThrowForce = 1000.0f);

protected:
	// 던져진 무기 상태
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	uint8 bIsThrown : 1;

	// 던진 무기 데미지
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Throw")
	float ThrowDamage = 100.0f;

	// 던진 무기 충돌 처리
	UFUNCTION()
	void OnThrowHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	// 던진 무기 오버랩 처리 (Hit 이벤트 백업)
	UFUNCTION()
	void OnThrowOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	// 던진 무기 타이머 (일정 시간 후 사라짐)
	FTimerHandle ThrowLifetimeTimer;

	// 던진 무기 수명 (초)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Throw")
	float ThrowLifetime = 10.0f;

	// 던진 무기 제거
	UFUNCTION()
	void DestroyThrownWeapon();

public:
	// 던진 무기인지 확인
	FORCEINLINE bool IsThrown() const { return bIsThrown; }
};
