// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/CharacterPlayer.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Weapon/WeaponBase.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"
#include "Weapon/Rifle.h"

ACharacterPlayer::ACharacterPlayer() : ACharacterBase()
{
	CharacterType = ECharacterType::Player;
	DefaultWeaponClass = ARifle::StaticClass();

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionFireRef(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Fire.IA_Fire'"));
	if (nullptr != InputActionFireRef.Object)
	{
		FireAction = InputActionFireRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionLookRef(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Look.IA_Look'"));
	if (nullptr != InputActionLookRef.Object)
	{
		LookAction = InputActionLookRef.Object;
	}

	// Pickup Action 로드
	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionPickupRef(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Pickup.IA_Pickup'"));
	if (nullptr != InputActionPickupRef.Object)
	{
		PickupAction = InputActionPickupRef.Object;
	}

	// Throw Action 로드
	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionThrowRef(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Throw.IA_Throw'"));
	if (nullptr != InputActionThrowRef.Object)
	{
		ThrowAction = InputActionThrowRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/Character/Ch36_nonPBR.Ch36_nonPBR'"));
	if (CharacterMeshRef.Object)
	{
		GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
	}

	// 언리얼은 왼손 좌표계
	// x축 앞쪽
	// y축 오른쪽 
	// z축 위쪽

	// 회전
	// pitch : y축
	// yaw : z축
	// roll : x축 
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetMesh(), TEXT("CameraSocket")); // 메쉬의 CameraSocket에 붙임
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->TargetArmLength = 0.f; // 1인칭이므로 0
	CameraBoom->bInheritPitch = true;
	CameraBoom->bInheritYaw = true;
	CameraBoom->bInheritRoll = false;
	CameraBoom->bDoCollisionTest = false;

	// 카메라를 SpringArm에 붙이기
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->FieldOfView = 90.f;

	// 캐릭터 회전 설정
	bUseControllerRotationPitch = true;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;
}

void ACharacterPlayer::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer()) // local player : 로컬 플레이어 (온라인 멀티플레이어에서 원격 플레이어와 구분)
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()) // 새로운 입력 시스템 가져오기
			{
				if (DefaultMappingContext)
				{
					Subsystem->AddMappingContext(DefaultMappingContext, 0); // mapping
				}
			}
		}
	}
}

void ACharacterPlayer::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &ACharacterPlayer::Fired);
	EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACharacterPlayer::Look);

	// Pickup Action 바인딩
	EnhancedInputComponent->BindAction(PickupAction, ETriggerEvent::Triggered, this, &ACharacterPlayer::PickupWeapon);

	// Throw Action 바인딩
	EnhancedInputComponent->BindAction(ThrowAction, ETriggerEvent::Triggered, this, &ACharacterPlayer::ThrowWeapon);
}

void ACharacterPlayer::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(-LookAxisVector.Y);
}

void ACharacterPlayer::PickupWeapon()
{
	AWeaponBase* WeaponToPickup = GetWeaponInSight();

	if (WeaponToPickup)
	{
		// 현재 무기가 있다면 드롭
		if (Weapon)
		{
			// 무기를 월드에 드롭
			Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

			// 무기를 플레이어 앞에 떨어뜨리기
			FVector DropLocation = GetActorLocation() + GetActorForwardVector() * 100.0f;
			Weapon->SetActorLocation(DropLocation);

			// 드롭 함수 호출 (물리 시뮬레이션 활성화 등)
			Weapon->DropWeapon();
		}

		WeaponToPickup->SetOwner(this);
		// 새 무기의 픽업 함수 호출 (물리 시뮬레이션 비활성화 등)
		WeaponToPickup->PickupWeapon();

		// 새 무기 장착
		EquipWeapon(WeaponToPickup);

		UE_LOG(LogTemp, Log, TEXT("Picked up weapon: %s"), *WeaponToPickup->GetClass()->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("No weapon found in pickup range"));
	}
}

void ACharacterPlayer::ThrowWeapon()
{
	if (!Weapon)
	{
		UE_LOG(LogTemp, Warning, TEXT("No weapon to throw!"));
		return;
	}

	if (!FollowCamera)
	{
		UE_LOG(LogTemp, Warning, TEXT("No camera component found!"));
		return;
	}

	// 카메라 컴포넌트에서 직접 위치와 방향 가져오기 (더 정확한 조준)
	FVector CameraLocation = FollowCamera->GetComponentLocation();
	FVector CameraForward = FollowCamera->GetForwardVector();

	// 무기를 카메라 앞쪽 중앙에서 시작 (화면 정중앙에서 던지기)
	FVector ThrowStartLocation = CameraLocation + (CameraForward * ThrowStartDistance); // 카메라에서 설정된 거리만큼 앞

	// 무기를 캐릭터에서 분리
	Weapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	// 무기를 던지기 시작 위치로 이동
	Weapon->SetActorLocation(ThrowStartLocation);

	// 무기의 회전도 카메라 방향으로 맞춤 (더 자연스러운 던지기)
	Weapon->SetActorRotation(FollowCamera->GetComponentRotation());

	// 던지기 함수 호출 전에 Instigator 설정 (데미지 추적용)
	Weapon->SetInstigator(this);

	// 무기 던지기 (카메라가 바라보는 정확한 방향으로)
	Weapon->ThrowWeapon(CameraForward, ThrowForce);

	UE_LOG(LogTemp, Log, TEXT("Weapon thrown from camera position: %s"), *Weapon->GetClass()->GetName());

	// 플레이어의 무기 참조 제거
	Weapon = nullptr;
}

AWeaponBase* ACharacterPlayer::GetWeaponInSight()
{
	if (!FollowCamera)
	{
		return nullptr;
	}

	// 카메라 위치와 방향 가져오기
	FVector CameraLocation = FollowCamera->GetComponentLocation();
	FVector CameraForward = FollowCamera->GetForwardVector();
	FVector TraceEnd = CameraLocation + (CameraForward * PickupRange);

	// 레이캐스트 설정
	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this); // 자기 자신은 무시

	// 레이캐스트 실행
	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		CameraLocation,
		TraceEnd,
		ECC_WorldStatic, // 또는 ECC_Pawn, 무기의 콜리전 채널에 따라
		QueryParams
	);

	// 디버그 라인 그리기 (개발 중에 시각적 확인용)
#if WITH_EDITOR
	DrawDebugLine(GetWorld(), CameraLocation, TraceEnd, bHit ? FColor::Green : FColor::Red, false, 1.0f);
#endif

	if (bHit)
	{
		// Hit된 액터가 무기인지 확인
		AWeaponBase* HitWeapon = Cast<AWeaponBase>(HitResult.GetActor());

		if (HitWeapon)
		{
			// 무기가 이미 다른 캐릭터가 소유하고 있는지 확인하고, 던져진 무기가 아닌지도 확인
			if (HitWeapon->GetOwner() == nullptr && !HitWeapon->IsThrown())
			{
				UE_LOG(LogTemp, Log, TEXT("Found weapon in sight: %s"), *HitWeapon->GetClass()->GetName());
				return HitWeapon;
			}
			else
			{
				UE_LOG(LogTemp, Log, TEXT("Weapon is already owned by another character or is thrown"));
			}
		}
	}

	return nullptr;
}
