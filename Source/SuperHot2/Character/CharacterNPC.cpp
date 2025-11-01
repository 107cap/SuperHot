// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/CharacterNPC.h"
#include "AI/Character_AIController.h"
#include "Weapon/Pistol.h"

ACharacterNPC::ACharacterNPC() : ACharacterBase()
{
	AIControllerClass = ACharacter_AIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	DefaultWeaponClass = APistol::StaticClass();

	// AI는 카메라 기반이 아닌 액터 방향 기반으로 발사
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
}

void ACharacterNPC::BeginPlay()
{
	Super::BeginPlay();
}
