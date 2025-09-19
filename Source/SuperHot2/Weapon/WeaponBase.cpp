// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WeaponBase.h"
#include "Character/CharacterBase.h"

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
    Damage = 0;
    FireRate = 300.0f;
    FireDelay = 60.0f / FireRate; // RPM을 초 단위로 변환
    bcanShooting = true; // 시작할 때는 발사 가능
}

void AWeaponBase::BeginPlay()
{
    Super::BeginPlay();

    if (DefaultWeaponMesh)
    {
        WeaponMesh->SetSkeletalMesh(DefaultWeaponMesh);
    }

    if (FireRate > 0.0f)
    {
        FireDelay = 60.0f / FireRate; // RPM을 초 단위 간격으로 변환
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

    ACharacterBase* CharacterBase = Cast<ACharacterBase>(GetOwner());
    if (CharacterBase->CharacterType == ECharacterType::Player)
    {
        FVector CameraLocation;
        FRotator CameraRotation;

        // 카메라 위치, 회전 가져오기
        CharacterBase->GetActorEyesViewPoint(CameraLocation, CameraRotation);
        // MuzzleOffset이 카메라 살짝 앞에서 발사체를 스폰하도록 설정합니다.
        MuzzleOffset.Set(100.0f, 0.0f, 0.0f);

        // MuzzleOffset을 카메라 스페이스에서 월드 스페이스로 변환합니다.
        FVector ForwardVector = CameraRotation.Vector();
        FVector MuzzleLocation = CameraLocation + (ForwardVector * 100.0f);

        // 조준이 살짝 위를 향하도록 왜곡합니다.
        FRotator MuzzleRotation = CameraRotation;

        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this; 
        SpawnParams.Instigator = GetOwner()->GetInstigator(); // GetOwner() = 캐릭터
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        // 발사체 스폰
        AProjectile* SpawnedProjectile = World->SpawnActor<AProjectile>(
            ProjectileClass,
            MuzzleLocation,
            MuzzleRotation,
            SpawnParams
        );

        return SpawnedProjectile;
    }

    else
    {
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
        SpawnParams.Instigator = GetOwner()->GetInstigator();
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        // 발사체 스폰
        AProjectile* SpawnedProjectile = World->SpawnActor<AProjectile>(
            ProjectileClass,
            SpawnLocation,
            SpawnRotation,
            SpawnParams
        );

        return SpawnedProjectile;
    }
}

void AWeaponBase::Fire()
{
    if (!bcanShooting || CurrentAmmo <= 0 || !ProjectileClass)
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
    
    bcanShooting = false;

    // FireDelay 시간 후에 OnFireCooldownComplete 함수 호출
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(
            FireCooldownTimerHandle,
            this,
            &AWeaponBase::OnFireCooldownComplete,
            FireDelay,
            false // 한 번만 실행
        );
    }


}

void AWeaponBase::OnFireCooldownComplete()
{
    bcanShooting = true;

    // 타이머 핸들 클리어 (선택사항)
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(FireCooldownTimerHandle);
    }
}

void AWeaponBase::DropWeapon()
{
    // 물리 시뮬레이션 활성화
    if (WeaponMesh)
    {
        WeaponMesh->SetSimulatePhysics(true);
        WeaponMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        WeaponMesh->SetCollisionObjectType(ECollisionChannel::ECC_WorldStatic);

        // 블루프린트의 기본 콜리전 설정을 유지하도록 수정
        // 모든 채널을 Block으로 설정하지 말고, 필요한 것만 설정
        WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldStatic, ECollisionResponse::ECR_Block);
        WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic, ECollisionResponse::ECR_Block);
        WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
        WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Block);
        WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_PhysicsBody, ECollisionResponse::ECR_Block);
        WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Vehicle, ECollisionResponse::ECR_Block);
        WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Destructible, ECollisionResponse::ECR_Block);

        // Pawn은 명시적으로 Ignore로 설정
        WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
    }

    // 소유권 해제
    SetOwner(nullptr);
}

void AWeaponBase::PickupWeapon()
{
    // 물리 시뮬레이션 비활성화
    if (WeaponMesh)
    {
        WeaponMesh->SetSimulatePhysics(false);
        WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}
