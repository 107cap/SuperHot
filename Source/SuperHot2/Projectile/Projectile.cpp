// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile/Projectile.h"
#include "ProjectileData.h"

// Sets default values
AProjectile::AProjectile()
{
    if (!RootComponent)
    {
        RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("ProjectileSceneComponent")); // 인자는 내부 이름
    }

    if (!CollisionComponent)
    {
        // 스피어를 단순 콜리전 표현으로 사용합니다.
        CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
        // 스피어의 콜리전 반경을 설정합니다.
        CollisionComponent->InitSphereRadius(15.0f);
        // 루트 컴포넌트가 콜리전 컴포넌트가 되도록 설정합니다.
        RootComponent = CollisionComponent;
    }

    if (!ProjectileMovementComponent)
    {
        // 이 컴포넌트를 사용하여 이 발사체의 이동을 주도합니다.
        ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
        ProjectileMovementComponent->SetUpdatedComponent(CollisionComponent);
        ProjectileMovementComponent->InitialSpeed = 3000.0f;
        ProjectileMovementComponent->MaxSpeed = 3000.0f;
        ProjectileMovementComponent->bRotationFollowsVelocity = true; // 가속도 따라 회전
        ProjectileMovementComponent->bShouldBounce = false;
        ProjectileMovementComponent->Bounciness = 0.0f; 
        ProjectileMovementComponent->ProjectileGravityScale = 0.0f;

    }

    if (!ProjectileMeshComponent)
    {
        ProjectileMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMeshComponent"));
        static ConstructorHelpers::FObjectFinder<UStaticMesh>Mesh(TEXT("/Script/Engine.StaticMesh'/Game/MilitaryWeapDark/Weapons/GrenadeLauncherB_Ammo.GrenadeLauncherB_Ammo'"));
        if (Mesh.Succeeded())
        {
            ProjectileMeshComponent->SetStaticMesh(Mesh.Object);
            ProjectileMeshComponent->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
        }

        ProjectileMeshComponent->SetupAttachment(RootComponent);
    }
}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();
}

void AProjectile::SetProjectileStat(UProjectileData* Stat)
{
    ProjectileMovementComponent->InitialSpeed = Stat->InitialSpeed;
    ProjectileMovementComponent->MaxSpeed = Stat->MaxSpeed;
    // .GetSafeNormal() -> 이동 벡터 방향(normalize), 
    ProjectileMovementComponent->Velocity = ProjectileMovementComponent->Velocity.GetSafeNormal() * Stat->InitialSpeed; // 실제 이동속도 변경

    ProjectileMovementComponent->ProjectileGravityScale = Stat->GravityScale;
    ProjectileMovementComponent->Bounciness = Stat->Bounciness;
    Damage = Stat->Damage;
    LifeTime = Stat->LifeTime;
}


