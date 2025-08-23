// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WeaponBase.h"
#include "Projectile/Projectile.h"

// Sets default values
AWeaponBase::AWeaponBase()
{
    WeaponType = EWeaponType::None; // 부모에서 설정

    RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
    RootComponent = RootSceneComponent;

    WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
    WeaponMesh->SetupAttachment(RootComponent);

    CurrentAmmo = 0;
    MaxAmmo = 0;
    Damage = 50.0f;
}

void AWeaponBase::BeginPlay()
{
    Super::BeginPlay();

    if (DefaultWeaponMesh)
    {
        WeaponMesh->SetSkeletalMesh(DefaultWeaponMesh);
    }
}

AProjectile* AWeaponBase::SpawnProjectile()
{
    if (!ProjectileClass || !WeaponMesh)
    {
        return nullptr;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        return nullptr;
    }

    // MuzzleFlash 소켓/본 위치 가져오기
    FVector SpawnLocation;
    FRotator SpawnRotation;

    // 먼저 소켓이 있는지 확인
    if (WeaponMesh->DoesSocketExist(TEXT("MuzzleFlash")))
    {
        SpawnLocation = WeaponMesh->GetSocketLocation(TEXT("MuzzleFlash"));
        SpawnRotation = WeaponMesh->GetSocketRotation(TEXT("MuzzleFlash"));
    }
    // 소켓이 없으면 본을 찾아보기
    else
    {
        int32 BoneIndex = WeaponMesh->GetBoneIndex(TEXT("MuzzleFlash"));
        if (BoneIndex != INDEX_NONE)
        {
            FTransform BoneTransform = WeaponMesh->GetBoneTransform(BoneIndex);
            SpawnLocation = BoneTransform.GetLocation();
            SpawnRotation = BoneTransform.GetRotation().Rotator();
        }
        else
        {
            // MuzzleFlash 소켓/본이 없다면 메시의 앞쪽 사용
            UE_LOG(LogTemp, Warning, TEXT("MuzzleFlash socket/bone not found on %s. Using mesh forward location."), *GetName());
            SpawnLocation = WeaponMesh->GetComponentLocation() + WeaponMesh->GetForwardVector() * 50.0f;
            SpawnRotation = WeaponMesh->GetComponentRotation();
        }
    }

    // 스폰 파라미터 설정
    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;
    SpawnParams.Instigator = GetInstigator();
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;

    // 발사체 스폰
    AProjectile* SpawnedProjectile = World->SpawnActor<AProjectile>(
        ProjectileClass,
        SpawnLocation,
        SpawnRotation,
        SpawnParams
    );

    return SpawnedProjectile;
}

void AWeaponBase::Fire()
{
    if (!canShooting || CurrentAmmo <= 0 || !ProjectileClass)
    {
        return;
    }

    // 발사체 스폰
    AProjectile* SpawnedProjectile = SpawnProjectile();

    if (SpawnedProjectile && ProjectileData)
    {
        // 발사체에 데이터 설정
        SpawnedProjectile->SetProjectileStat(ProjectileData);
    }

    // 탄약 소모
    CurrentAmmo--;
    

}




