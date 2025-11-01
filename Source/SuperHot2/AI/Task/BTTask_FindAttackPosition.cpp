#include "AI/Task/BTTask_FindAttackPosition.h"
#include "AIController.h"
#include "Character/CharacterNPC.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"
#include "DrawDebugHelpers.h"

UBTTask_FindAttackPosition::UBTTask_FindAttackPosition()
{
    NodeName = "Find Attack Position";
}

EBTNodeResult::Type UBTTask_FindAttackPosition::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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


    // 방법 1: 현재 위치가 공격 가능한지 먼저 체크
    if (IsValidAttackPosition(Enemy, TargetActor, Enemy->GetActorLocation()))
    {
        // 현재 위치가 이미 공격 가능하면 그대로 사용
        OwnerComp.GetBlackboardComponent()->SetValueAsVector(AttackPositionKey.SelectedKeyName, Enemy->GetActorLocation());
        OwnerComp.GetBlackboardComponent()->SetValueAsBool(TEXT("IsInAttackRange"), true);
        return EBTNodeResult::Succeeded;
    }

    // 방법 2: 타겟 주변에서 공격 가능한 위치 찾기
    FVector BestPosition;
    if (FindBestAttackPosition(Enemy, TargetActor, BestPosition))
    {
        OwnerComp.GetBlackboardComponent()->SetValueAsVector(AttackPositionKey.SelectedKeyName, BestPosition);
        OwnerComp.GetBlackboardComponent()->SetValueAsBool(TEXT("IsInAttackRange"), false);
        return EBTNodeResult::Succeeded;
    }

    return EBTNodeResult::Failed;
}

bool UBTTask_FindAttackPosition::IsValidAttackPosition(ACharacterNPC* Enemy, AActor* Target, const FVector& Position)
{
    if (!Enemy || !Target)
    {
        return false;
    }

    FVector EnemyLocation = Position;
    FVector TargetLocation = Target->GetActorLocation();
    float Distance = FVector::Dist(EnemyLocation, TargetLocation);

    // 1. 거리 체크: 공격 범위 내인가?
    if (Distance > AttackRange)
    {
        return false;
    }

    // 2. 시야 체크 (Line of Sight): 타겟이 보이는가?
    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(Enemy);
    QueryParams.AddIgnoredActor(Target);

    // 눈높이에서 라인 트레이스
    FVector StartLocation = EnemyLocation + FVector(0, 0, 80.0f); // 캐릭터 눈 높이
    FVector EndLocation = TargetLocation + FVector(0, 0, 80.0f);

    bool bHit = Enemy->GetWorld()->LineTraceSingleByChannel(
        HitResult,
        StartLocation,
        EndLocation,
        ECC_Visibility,
        QueryParams
    );

    // 디버그 라인 (개발 중에만)
#if WITH_EDITOR
    DrawDebugLine(
        Enemy->GetWorld(),
        StartLocation,
        EndLocation,
        bHit ? FColor::Red : FColor::Green,
        false,
        2.0f,
        0,
        2.0f
    );
#endif

    // 아무것도 맞지 않았거나, 타겟을 맞췄다면 시야 확보
    return !bHit || HitResult.GetActor() == Target;
}

bool UBTTask_FindAttackPosition::FindBestAttackPosition(ACharacterNPC* Enemy, AActor* Target, FVector& OutPosition)
{
    if (!Enemy || !Target)
    {
        return false;
    }

    UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(Enemy->GetWorld());
    if (!NavSys)
    {
        return false;
    }

    FVector TargetLocation = Target->GetActorLocation();
    FVector EnemyLocation = Enemy->GetActorLocation();

    // 타겟 방향으로 접근하면서 공격 가능한 위치 찾기
    FVector DirectionToTarget = (TargetLocation - EnemyLocation).GetSafeNormal();

    // 여러 거리에서 테스트 (AttackRange의 70%~90% 범위)
    TArray<float> TestDistances = { AttackRange * 0.7f, AttackRange * 0.8f, AttackRange * 0.9f };

    for (float TestDistance : TestDistances)
    {
        // 타겟으로부터 TestDistance 떨어진 위치를 여러 각도로 테스트
        for (int32 Angle = 0; Angle < 360; Angle += 45)
        {
            FRotator Rotation(0, Angle, 0);
            FVector Offset = Rotation.RotateVector(FVector::ForwardVector) * TestDistance;
            FVector TestPosition = TargetLocation + Offset;

            // 네비게이션 메시 위의 유효한 위치로 조정
            FNavLocation NavLocation;
            if (NavSys->ProjectPointToNavigation(TestPosition, NavLocation, FVector(500, 500, 500)))
            {
                // 해당 위치가 공격 가능한지 체크
                if (IsValidAttackPosition(Enemy, Target, NavLocation.Location))
                {
                    OutPosition = NavLocation.Location;

                    // 디버그 스피어 (개발 중에만)
#if WITH_EDITOR
                    DrawDebugSphere(
                        Enemy->GetWorld(),
                        OutPosition,
                        50.0f,
                        12,
                        FColor::Blue,
                        false,
                        3.0f
                    );
#endif

                    return true;
                }
            }
        }
    }

    // 최악의 경우: 타겟 방향으로 단순히 AttackRange만큼 떨어진 위치
    FVector FallbackPosition = TargetLocation - (DirectionToTarget * AttackRange * 0.8f);
    FNavLocation NavLocation;
    if (NavSys->ProjectPointToNavigation(FallbackPosition, NavLocation, FVector(500, 500, 500)))
    {
        OutPosition = NavLocation.Location;
        return true;
    }

    return false;
}
