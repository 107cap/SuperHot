// BTTask_FireWeapon.cpp
#include "AI/Task/BTTask_FireWeapon.h"
#include "AIController.h"
#include "Character/CharacterNPC.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_FireWeapon::UBTTask_FireWeapon()
{
    NodeName = "Fire Weapon";
}

EBTNodeResult::Type UBTTask_FireWeapon::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AIController = OwnerComp.GetAIOwner();
    if (!AIController)
    {
        return EBTNodeResult::Failed;
    }

    ACharacterNPC* Enemy = Cast<ACharacterNPC>(AIController->GetPawn());
    if (!Enemy)
    {
        return EBTNodeResult::Failed;
    }

    AActor* TargetActor = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(TargetActorKey.SelectedKeyName));
    if (!TargetActor)
    {
        return EBTNodeResult::Failed;
    }

    // 타겟 방향으로 회전
    FVector Direction = TargetActor->GetActorLocation() - Enemy->GetActorLocation();
    Direction.Z = 0; // 수평 회전만
    FRotator TargetRotation = Direction.Rotation();
    AIController->SetControlRotation(TargetRotation);

    // 발사
    Enemy->Fired();

    return EBTNodeResult::Succeeded;
}
