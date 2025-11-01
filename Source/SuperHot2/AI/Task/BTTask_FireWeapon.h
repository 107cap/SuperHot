#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FireWeapon.generated.h"

UCLASS()
class SUPERHOT2_API UBTTask_FireWeapon : public UBTTaskNode
{
    GENERATED_BODY()

    public:
    UBTTask_FireWeapon();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
    UPROPERTY(EditAnywhere, Category = "AI")
    FBlackboardKeySelector TargetActorKey;

    UPROPERTY(EditAnywhere, Category = "Combat")
    float FireDelay = 0.5f;
};
