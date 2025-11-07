// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"
#include "InputActionValue.h"
#include "CharacterPlayer.generated.h"

/**
 *
 */
UCLASS()
class SUPERHOT2_API ACharacterPlayer : public ACharacterBase
{
	GENERATED_BODY()

	public:
	ACharacterPlayer();
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

	// Camera Section
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class USpringArmComponent> CameraBoom; // 카메라와 플레이어 사이 팔? 역할

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UCameraComponent> FollowCamera;

	// Input Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> FireAction; // action

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> LookAction; // action

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> PickupAction; // pickup action 추가

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> ThrowAction; // throw action 추가

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Input)
	TObjectPtr<class UInputMappingContext> DefaultMappingContext; //imc, 블루프린트에서 미리 설정해둬야함, 또는 action처럼 코드로 처리 가능

	// Pickup Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float PickupRange = 300.0f; // 픽업 가능 거리

	// Throw Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Throw")
	float ThrowForce = 1500.0f; // 던지기 힘

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Throw")
	float ThrowStartDistance = 120.0f; // 카메라에서 던지기 시작점까지의 거리 (cm)

public:
	void Look(const FInputActionValue& Value);
	void PickupWeapon(); // 무기 줍기 함수
	void ThrowWeapon(); // 무기 던지기 함수

private:
	class AWeaponBase* GetWeaponInSight(); // 시야에 있는 무기 찾기
};
