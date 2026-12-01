// Copyright © 2026 张鸿源. All Rights Reserved.

#include "GameModes/TemplateGameMode.h"

#include "Components/ExpManagerComponent.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerController.h"
#include "GameModes/TemplatePlayerSpawningManagerComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(TemplateGameMode)

ATemplateGameMode::ATemplateGameMode(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ATemplateGameMode::RestartPlayer(AController* NewPlayer)
{
	APlayerController* Player = Cast<APlayerController>(NewPlayer);
	if (!Player)
	{
		Super::RestartPlayer(NewPlayer);
		return;
	}

	const UExpManagerComponent* Experience = GameState ? GameState->FindComponentByClass<UExpManagerComponent>() : nullptr;
	if (!Experience || !Experience->IsExperienceLoaded() || !PlayerCanRestart(Player))
	{
		return;
	}

	UTemplatePlayerSpawningManagerComponent* SpawningManager = GetSpawningManager();
	if (!SpawningManager)
	{
		Super::RestartPlayer(NewPlayer);
		return;
	}

	if (Player->GetPawn() || SpawningManager->IsRestartPending(Player))
	{
		return;
	}

	// 直接使用 Experience 的选点结果，避免没有候选点时回退到世界原点或旧出生点。
	if (AActor* Start = ChoosePlayerStart(Player))
	{
		RestartPlayerAtPlayerStart(Player, Start);
	}
	else
	{
		SpawningManager->QueueSpawnRetry(Player);
	}
}

void ATemplateGameMode::FailedToRestartPlayer(AController* NewPlayer)
{
	APlayerController* Player = Cast<APlayerController>(NewPlayer);
	UTemplatePlayerSpawningManagerComponent* SpawningManager = GetSpawningManager();
	if (Player && SpawningManager)
	{
		AGameModeBase::FailedToRestartPlayer(Player);
		if (PlayerCanRestart(Player) && GetDefaultPawnClassForController(Player))
		{
			SpawningManager->QueueSpawnRetry(Player);
		}
		return;
	}

	Super::FailedToRestartPlayer(NewPlayer);
}

void ATemplateGameMode::Logout(AController* Exiting)
{
	if (UTemplatePlayerSpawningManagerComponent* SpawningManager = GetSpawningManager())
	{
		SpawningManager->CancelRestart(Cast<APlayerController>(Exiting));
	}

	Super::Logout(Exiting);
}

UTemplatePlayerSpawningManagerComponent* ATemplateGameMode::GetSpawningManager() const
{
	return GameState ? GameState->FindComponentByClass<UTemplatePlayerSpawningManagerComponent>() : nullptr;
}
