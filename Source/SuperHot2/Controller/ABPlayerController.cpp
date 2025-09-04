// Fill out your copyright notice in the Description page of Project Settings.

#include "Controller/ABPlayerController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

AABPlayerController::AABPlayerController()
{
	// 기본 생성자에서 입력 액션들을 로드합니다
	// 실제 프로젝트에서는 이 경로들을 프로젝트에 맞게 수정해야 합니다

	// 이동 액션 로드 (2D Vector - WASD 키 입력)
	static ConstructorHelpers::FObjectFinder<UInputAction> MoveActionRef(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Move.IA_Move'"));
	if (MoveActionRef.Succeeded())
	{
		MoveAction = MoveActionRef.Object;
	}

	// 시점 조작 액션 로드 (2D Vector - 마우스 움직임)
	static ConstructorHelpers::FObjectFinder<UInputAction> LookActionRef(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Look.IA_Look'"));
	if (LookActionRef.Succeeded())
	{
		LookAction = LookActionRef.Object;
	}

	// 점프 액션 로드 (Boolean - 스페이스 키)
	static ConstructorHelpers::FObjectFinder<UInputAction> JumpActionRef(TEXT("/Script/EnhancedInput.InputAction'/Game/Input/Actions/IA_Jump.IA_Jump'"));
	if (JumpActionRef.Succeeded())
	{
		JumpAction = JumpActionRef.Object;
	}
}

void AABPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// 맵핑 컨텍스트는 블루프린트나 CharacterPlayer에서 설정합니다
}

void AABPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Enhanced Input 컴포넌트로 캐스팅
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		// 이동 입력 바인딩 (WASD)
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AABPlayerController::Move);
		}

		// 시점 조작 입력 바인딩 (마우스)
		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AABPlayerController::Look);
		}

		// 점프 입력 바인딩 (스페이스)
		if (JumpAction)
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AABPlayerController::Jump);
		}
	}
}

void AABPlayerController::Move(const FInputActionValue& Value)
{
	// 입력값을 2D 벡터로 가져옵니다 (X = 좌우, Y = 앞뒤)
	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (APawn* ControlledPawn = GetPawn())
	{
		// 캐릭터의 현재 회전을 기준으로 이동 방향을 계산합니다
		const FRotator Rotation = GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0); // Yaw(좌우 회전)만 사용

		// 앞뒤 이동 방향 계산 (월드 기준 Forward 벡터)
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// 좌우 이동 방향 계산 (월드 기준 Right 벡터)
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// 캐릭터에게 이동 입력을 전달합니다
		ControlledPawn->AddMovementInput(ForwardDirection, MovementVector.Y); // W/S 키
		ControlledPawn->AddMovementInput(RightDirection, MovementVector.X);   // A/D 키
	}
}

void AABPlayerController::Look(const FInputActionValue& Value)
{
	// 마우스 이동 값을 2D 벡터로 가져옵니다
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (APawn* ControlledPawn = GetPawn())
	{
		// 마우스 감도를 적용하여 시점을 회전시킵니다
		ControlledPawn->AddControllerYawInput(LookAxisVector.X * MouseSensitivity);   // 좌우 회전 (마우스 X축)
		ControlledPawn->AddControllerPitchInput(LookAxisVector.Y * MouseSensitivity * -1); // 상하 회전 (마우스 Y축)
	}
}

void AABPlayerController::Jump()
{
	// 컨트롤하고 있는 캐릭터가 점프할 수 있는지 확인하고 점프를 실행합니다
	if (ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn()))
	{
		PlayerCharacter->Jump();
	}
}
