// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/Rifle.h"

ARifle::ARifle() : AWeaponBase()
{
    WeaponType = EWeaponType::Rifle;
    MaxAmmo = 30;
    CurrentAmmo = MaxAmmo;
    ProjectileClass = AProjectile::StaticClass();

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> RifleMesh(
        TEXT("/Script/Engine.SkeletalMesh'/Game/MilitaryWeapDark/Weapons/Assault_Rifle_B.Assault_Rifle_B'")
    );
    if (RifleMesh.Succeeded())
    {
        DefaultWeaponMesh = RifleMesh.Object;
    }

    static ConstructorHelpers::FObjectFinder<UProjectileData> ProjectileDataAsset(TEXT("/Script/SuperHot2.ProjectileData'/Game/Projectile/RifleProjectileData.RifleProjectileData'"));
    if (ProjectileDataAsset.Object)
    {
        ProjectileData = ProjectileDataAsset.Object;
    }

    Damage = ProjectileData->Damage;
    FireRate = ProjectileData->FireRate;
    FireDelay = 60.0f / FireRate;
}
