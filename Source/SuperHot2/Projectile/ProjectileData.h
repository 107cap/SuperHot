// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ProjectileData.generated.h"

/**
 * 
 */
UCLASS()
class UProjectileData : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float MaxSpeed = 1000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float Damage = 50.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float LifeTime = 5.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float InitialSpeed = 5.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float GravityScale;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float Bounciness;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float FireRate;
};
