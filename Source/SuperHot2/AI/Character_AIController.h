// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Character_AIController.generated.h"

/**
 * 
 */
UCLASS()
class SUPERHOT2_API ACharacter_AIController : public AAIController
{
	GENERATED_BODY()
public:
	ACharacter_AIController();


protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

public:
	// Blackboard Keys
	static const FName TargetActorKey;
	static const FName IsInAttackRangeKey;
	static const FName LastKnownLocationKey; 

	// Behavior Tree
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AI")
	UBehaviorTree* BehaviorTree;

	// AI Perception
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UAIPerceptionComponent* AIPerception; // 주변 환경 감지 컴포넌트

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	UAISenseConfig_Sight* SightConfig; // AI의 눈

	UPROPERTY()
	UBlackboardComponent* BlackboardComp;

private:
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
};
