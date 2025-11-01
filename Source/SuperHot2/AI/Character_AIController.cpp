// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Character_AIController.h"
#include "Character/CharacterNPC.h"
#include "Kismet/GameplayStatics.h"

const FName ACharacter_AIController::TargetActorKey(TEXT("TargetActor"));
const FName ACharacter_AIController::IsInAttackRangeKey(TEXT("IsInAttackRange"));
const FName ACharacter_AIController::LastKnownLocationKey(TEXT("LastKnownLocation"));

ACharacter_AIController::ACharacter_AIController()
{
    // AI Perception 컴포넌트 생성
    AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));

    // Sight Config 설정
    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
    SightConfig->SightRadius = 3000.0f;
    SightConfig->LoseSightRadius = 3500.0f;
    SightConfig->PeripheralVisionAngleDegrees = 90.0f;
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

    AIPerception->ConfigureSense(*SightConfig);
    AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());

    static ConstructorHelpers::FObjectFinder<UBehaviorTree> BTAssetRef(TEXT("/Script/AIModule.BehaviorTree'/Game/AI/BT_CharacterEnemy.BT_CharacterEnemy'"));
    if (nullptr != BTAssetRef.Object)
    {
        BehaviorTree = BTAssetRef.Object;
    }
    // ✅ Blackboard Component 초기화
    BlackboardComp = nullptr;
}

void ACharacter_AIController::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Warning, TEXT("=== AI Controller BeginPlay ==="));

    if (AIPerception)
    {
        UE_LOG(LogTemp, Warning, TEXT("✅ AIPerception exists!"));
        // 이벤트 바인딩 - 뭔가 감지되면 자동으로 호출됨!
        AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &ACharacter_AIController::OnTargetPerceptionUpdated);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("❌ AIPerception is NULL!"));
    }
}

void ACharacter_AIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    UE_LOG(LogTemp, Warning, TEXT("=== AIController OnPossess Called ==="));

    if (BehaviorTree)
    {
        // ✅ Blackboard 먼저 초기화
        if (BehaviorTree->BlackboardAsset)
        {
            bool bBlackboardSuccess = UseBlackboard(BehaviorTree->BlackboardAsset, BlackboardComp);

            if (bBlackboardSuccess && BlackboardComp)
            {
                UE_LOG(LogTemp, Warning, TEXT("✅ Blackboard initialized successfully!"));
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("❌ Blackboard initialization FAILED!"));
                return;
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("❌ BehaviorTree has no Blackboard Asset!"));
            return;
        }

        // ✅ Behavior Tree 실행
        bool bSuccess = RunBehaviorTree(BehaviorTree);
        UE_LOG(LogTemp, Warning, TEXT("Behavior Tree Run: %s"), bSuccess ? TEXT("SUCCESS") : TEXT("FAILED"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("❌ Behavior Tree is NULL!"));
    }
}

void ACharacter_AIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    UE_LOG(LogTemp, Warning, TEXT("=== OnTargetPerceptionUpdated Called ==="));
    UE_LOG(LogTemp, Warning, TEXT("Actor: %s"), Actor ? *Actor->GetName() : TEXT("NULL"));
    UE_LOG(LogTemp, Warning, TEXT("Was Sensed: %s"), Stimulus.WasSuccessfullySensed() ? TEXT("YES") : TEXT("NO"));

    // ✅✅✅ 가장 중요! Blackboard NULL 체크!
    if (!BlackboardComp)
    {
        UE_LOG(LogTemp, Error, TEXT("❌ Blackboard Component is NULL! Cannot update target."));
        return;
    }

    if (Stimulus.WasSuccessfullySensed())
    {
        // 타겟 감지
        UE_LOG(LogTemp, Warning, TEXT("✅ Target Detected: %s"), *Actor->GetName());
        BlackboardComp->SetValueAsObject(TargetActorKey, Actor);
        BlackboardComp->SetValueAsVector(LastKnownLocationKey, Actor->GetActorLocation());
    }
    else
    {
        // 타겟을 잃음
        UE_LOG(LogTemp, Warning, TEXT("❌ Target Lost: %s"), *Actor->GetName());
        BlackboardComp->ClearValue(TargetActorKey);
    }
}
