// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon/WeaponBase.h"
#include "Character/CharacterBase.h"
#include "Engine/Engine.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/Character.h"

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
    bIsThrown = false; // 던져지지 않은 상태로 시작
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

    // 던져진 상태 해제
    bIsThrown = false;

    // 던지기 타이머가 있다면 클리어
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ThrowLifetimeTimer);
    }
}

void AWeaponBase::ThrowWeapon(const FVector& ThrowDirection, float ThrowForce)
{
    UE_LOG(LogTemp, Warning, TEXT("=== THROW WEAPON DEBUG ==="));
    UE_LOG(LogTemp, Warning, TEXT("WeaponMesh exists: %s"), WeaponMesh ? TEXT("YES") : TEXT("NO"));

    if (!WeaponMesh)
    {
        UE_LOG(LogTemp, Error, TEXT("WeaponMesh is NULL - cannot throw weapon!"));
        return;
    }

    // 소유권 해제
    SetOwner(nullptr);

    // 던져진 상태로 설정
    bIsThrown = true;
    UE_LOG(LogTemp, Warning, TEXT("bIsThrown set to: %s"), bIsThrown ? TEXT("TRUE") : TEXT("FALSE"));

    // 물리 시뮬레이션 활성화
    WeaponMesh->SetSimulatePhysics(true);
    WeaponMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    WeaponMesh->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);

    // 강력한 충돌 설정 - 확실한 충돌을 위해
    WeaponMesh->SetCollisionProfileName(TEXT("BlockAll"));
    WeaponMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);

    // 특정 채널만 Ignore
    WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
    WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Ignore);

    // Hit 이벤트 확실히 발생하도록 설정
    WeaponMesh->SetNotifyRigidBodyCollision(true);
    WeaponMesh->SetGenerateOverlapEvents(true);
    WeaponMesh->BodyInstance.bNotifyRigidBodyCollision = true;
    WeaponMesh->BodyInstance.SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

    // 충돌 이벤트 바인딩 전에 기존 바인딩 해제 (중복 방지)
    WeaponMesh->OnComponentHit.RemoveAll(this);
    WeaponMesh->OnComponentHit.AddDynamic(this, &AWeaponBase::OnThrowHit);

    // 백업으로 Overlap 이벤트도 바인딩 (Hit 이벤트가 실패할 경우)
    WeaponMesh->OnComponentBeginOverlap.RemoveAll(this);
    WeaponMesh->OnComponentBeginOverlap.AddDynamic(this, &AWeaponBase::OnThrowOverlap);

    // 디버깅 로그
    UE_LOG(LogTemp, Warning, TEXT("Physics enabled: %s"), WeaponMesh->IsSimulatingPhysics() ? TEXT("YES") : TEXT("NO"));
    UE_LOG(LogTemp, Warning, TEXT("Collision enabled: %s"), WeaponMesh->GetCollisionEnabled() == ECollisionEnabled::QueryAndPhysics ? TEXT("YES") : TEXT("NO"));
    UE_LOG(LogTemp, Warning, TEXT("Hit events bound: %s"), WeaponMesh->OnComponentHit.IsBound() ? TEXT("YES") : TEXT("NO"));
    UE_LOG(LogTemp, Warning, TEXT("Overlap events bound: %s"), WeaponMesh->OnComponentBeginOverlap.IsBound() ? TEXT("YES") : TEXT("NO"));
    UE_LOG(LogTemp, Warning, TEXT("Notify rigid body collision: %s"), WeaponMesh->BodyInstance.bNotifyRigidBodyCollision ? TEXT("YES") : TEXT("NO"));

    // 던지기 힘 적용
    FVector NormalizedDirection = ThrowDirection.GetSafeNormal();
    WeaponMesh->AddImpulse(NormalizedDirection * ThrowForce, NAME_None, true);

    // 회전도 추가 (더 사실적인 던지기)
    FVector AngularVelocity = FVector(
        FMath::RandRange(-10.0f, 10.0f),
        FMath::RandRange(-10.0f, 10.0f),
        FMath::RandRange(-10.0f, 10.0f)
    );
    WeaponMesh->AddAngularImpulseInRadians(AngularVelocity, NAME_None, true);

    UE_LOG(LogTemp, Warning, TEXT("Weapon thrown: %s with force: %f"), *GetName(), ThrowForce);
}

void AWeaponBase::OnThrowHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    UE_LOG(LogTemp, Warning, TEXT("=== COLLISION DETECTED (HIT) ==="));
    UE_LOG(LogTemp, Warning, TEXT("Hit Actor: %s"), OtherActor ? *OtherActor->GetName() : TEXT("NULL"));
    UE_LOG(LogTemp, Warning, TEXT("Instigator: %s"), GetInstigator() ? *GetInstigator()->GetName() : TEXT("NULL"));
    UE_LOG(LogTemp, Warning, TEXT("Is Thrown: %s"), bIsThrown ? TEXT("YES") : TEXT("NO"));
    UE_LOG(LogTemp, Warning, TEXT("Hit Component: %s"), OtherComp ? *OtherComp->GetName() : TEXT("NULL"));
    UE_LOG(LogTemp, Warning, TEXT("Hit Location: %s"), *Hit.Location.ToString());

    if (!bIsThrown || !OtherActor)
    {
        UE_LOG(LogTemp, Error, TEXT("Early return - bIsThrown: %s, OtherActor: %s"),
            bIsThrown ? TEXT("TRUE") : TEXT("FALSE"),
            OtherActor ? TEXT("EXISTS") : TEXT("NULL"));
        return;
    }

    // 던진 사람에게는 데미지를 주지 않음 (GetInstigator()는 던진 사람)
    if (OtherActor == GetInstigator())
    {
        UE_LOG(LogTemp, Warning, TEXT("Hit instigator - ignoring collision"));
        return;
    }

    // 기존 타이머가 있다면 클리어
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(ThrowLifetimeTimer);
        UE_LOG(LogTemp, Warning, TEXT("Cleared existing timer"));
    }

    // 캐릭터에게 맞았다면 데미지 적용
    if (ACharacterBase* HitCharacter = Cast<ACharacterBase>(OtherActor))
    {
        UE_LOG(LogTemp, Warning, TEXT("Hit character: %s, applying damage: %f"), *HitCharacter->GetName(), ThrowDamage);
        // 여기에 데미지 시스템이 있다면 적용
        // HitCharacter->TakeDamage(ThrowDamage, ...);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Hit non-character object: %s"), *OtherActor->GetName());
    }

    UE_LOG(LogTemp, Warning, TEXT("=== DESTROYING WEAPON NOW ==="));
    DestroyThrownWeapon();
}

void AWeaponBase::OnThrowOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!bIsThrown || !OtherActor || OtherActor == GetInstigator())
    {
        return;
    }

    UE_LOG(LogTemp, Error, TEXT("=== COLLISION DETECTED (OVERLAP) ==="));
    UE_LOG(LogTemp, Error, TEXT("Overlap Actor: %s"), *OtherActor->GetName());
    UE_LOG(LogTemp, Error, TEXT("Hit events failed, using overlap as backup!"));

    // 캐릭터에게 맞았다면 데미지 적용
    if (ACharacterBase* HitCharacter = Cast<ACharacterBase>(OtherActor))
    {
        UE_LOG(LogTemp, Warning, TEXT("Overlap hit character: %s, applying damage: %f"), *HitCharacter->GetName(), ThrowDamage);
        // 여기에 데미지 시스템이 있다면 적용
        // HitCharacter->TakeDamage(ThrowDamage, ...);
    }

    // Overlap으로라도 충돌 처리
    UE_LOG(LogTemp, Warning, TEXT("=== DESTROYING WEAPON VIA OVERLAP ==="));
    DestroyThrownWeapon();
}

void AWeaponBase::DestroyThrownWeapon()
{
    if (bIsThrown)
    {
        UE_LOG(LogTemp, Warning, TEXT("Destroying thrown weapon: %s"), *GetName());
        Destroy();
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("DestroyThrownWeapon called but weapon is not thrown!"));
    }
}
