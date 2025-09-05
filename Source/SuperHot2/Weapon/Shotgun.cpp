// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Shotgun.h"

AShotgun::AShotgun() : AWeaponBase()
{
    WeaponType = EWeaponType::ShotGun;
    MaxAmmo = 6;
    NumofShot = 12;
    CurrentAmmo = MaxAmmo;
    ProjectileClass = AProjectile::StaticClass();

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> ShotgunMesh(
        TEXT("/Script/Engine.SkeletalMesh'/Game/MilitaryWeapDark/Weapons/Shotgun_B.Shotgun_B'")
    );
    if (ShotgunMesh.Succeeded())
    {
        DefaultWeaponMesh = ShotgunMesh.Object;
    }

    static ConstructorHelpers::FObjectFinder<UProjectileData> ProjectileDataAsset(TEXT("/Script/SuperHot2.ProjectileData'/Game/Projectile/ShotgunProjectileData.ShotgunProjectileData'"));
    if (ProjectileDataAsset.Object)
    {
        ProjectileData = ProjectileDataAsset.Object;
    }

    Damage = ProjectileData->Damage;
    FireRate = ProjectileData->FireRate;
    FireDelay = 60.0f / FireRate;
}

void AShotgun::Fire()
{
    if (!bcanShooting || CurrentAmmo <= 0 || !ProjectileClass)
    {
        return;
    }

    for (uint8 i = 0; i < NumofShot; i++)
    {
        AProjectile* SpawnedProjectile = SpawnProjectile();
        FRotator CurrentRotation = SpawnedProjectile->GetActorRotation();
        float randomPitch = FMath::FRandRange(-5, 5);
        float randomYaw = FMath::FRandRange(-5, 5);
        FRotator newRotation = CurrentRotation + FRotator(randomPitch, randomYaw, 0);
        if (SpawnedProjectile && ProjectileData)
        {
            // 발사체에 데이터 설정
            SpawnedProjectile->SetProjectileStat(ProjectileData);
        }

        if (UProjectileMovementComponent* ProjectileMovement = SpawnedProjectile->GetProjectileMovementComponent())
        {
            // 새로운 방향 벡터 계산
            FVector NewDirection = newRotation.Vector();
            float CurrentSpeed = ProjectileMovement->InitialSpeed;

            // 새로운 속도 벡터 설정
            ProjectileMovement->Velocity = NewDirection * CurrentSpeed;
        }
    }
    

    // 탄약 소모
    CurrentAmmo--;

    bcanShooting = false;

    // FireDelay 시간 후에 OnFireCooldownComplete 함수 호출
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(
            FireCooldownTimerHandle,
            this,
            &AShotgun::OnFireCooldownComplete,
            FireDelay,
            false // 한 번만 실행
        );
    }
}

void AShotgun::OnFireCooldownComplete()
{
    Super::OnFireCooldownComplete();
}

