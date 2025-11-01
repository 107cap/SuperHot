#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Character/CharacterNPC.h"
#include "BTTask_FindAttackPosition.generated.h"

UCLASS()
class SUPERHOT2_API UBTTask_FindAttackPosition : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_FindAttackPosition();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

    bool IsValidAttackPosition(ACharacterNPC* Enemy, AActor* Target, const FVector& Position);

    bool FindBestAttackPosition(ACharacterNPC* Enemy, AActor* Target, FVector& OutPosition);

private:
    UPROPERTY(EditAnywhere, Category = "AI")
    float AttackRange = 1000.0f;

    UPROPERTY(EditAnywhere, Category = "AI")
    FBlackboardKeySelector TargetActorKey;

    UPROPERTY(EditAnywhere, Category = "AI")
    FBlackboardKeySelector AttackPositionKey;
};
