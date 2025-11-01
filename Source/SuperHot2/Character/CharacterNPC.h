// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"
#include "CharacterNPC.generated.h"

/**
 * 
 */
UCLASS()
class SUPERHOT2_API ACharacterNPC : public ACharacterBase
{
	GENERATED_BODY()
	
public:
	ACharacterNPC();
protected:
	virtual void BeginPlay() override;

public:
    // AI가 타겟으로 삼을 플레이어
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
    AActor* TargetActor;

    // 사격 가능 거리
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
    float AttackRange = 1500.0f;

    // 감지 거리
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
    float DetectionRange = 3000.0f;
};
