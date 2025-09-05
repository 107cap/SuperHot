// Fill out your copyright notice in the Description page of Project Settings.


#include "Pistol.h"

APistol::APistol() : AWeaponBase()
{
    WeaponType = EWeaponType::Pistol;
	MaxAmmo = 8;
	CurrentAmmo = MaxAmmo;
    ProjectileClass = AProjectile::StaticClass();

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> PistolMesh(
        TEXT("/Script/Engine.SkeletalMesh'/Game/MilitaryWeapDark/Weapons/Pistols_B.Pistols_B'")
    );
    if (PistolMesh.Succeeded())
    {
        DefaultWeaponMesh = PistolMesh.Object;
    }

    static ConstructorHelpers::FObjectFinder<UProjectileData> ProjectileDataAsset(TEXT("/Script/SuperHot2.ProjectileData'/Game/Projectile/PistolProjectileData.PistolProjectileData'"));
    if (ProjectileDataAsset.Object)
    {
        ProjectileData = ProjectileDataAsset.Object;
    }

    Damage = ProjectileData->Damage;
    FireRate = ProjectileData->FireRate;
    FireDelay = 60.0f / FireRate;
}
