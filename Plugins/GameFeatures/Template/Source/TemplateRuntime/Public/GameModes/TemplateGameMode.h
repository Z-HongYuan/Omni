// Copyright © 2026 张鸿源. All Rights Reserved.

#pragma once

#include "GameModes/OmniGameMode.h"
#include "TemplateGameMode.generated.h"

#define UE_API TEMPLATERUNTIME_API

class UTemplatePlayerSpawningManagerComponent;

/** Template 的游戏模式，将引擎的出生与重生入口交给所装配的出生管理组件。 */
UCLASS(MinimalAPI, Blueprintable)
class ATemplateGameMode : public AOmniGameMode
{
	GENERATED_BODY()

public:
	/** 初始化 Template 的 Omni 游戏模式。 */
	UE_API ATemplateGameMode(const FObjectInitializer& ObjectInitializer);

	/** 体验就绪后使用当前可用出生点生成玩家。 */
	UE_API virtual void RestartPlayer(AController* NewPlayer) override;

	/** 玩家生成失败时按固定间隔重新选点。 */
	UE_API virtual void FailedToRestartPlayer(AController* NewPlayer) override;

	/** 玩家退出时清除待处理的出生或重生。 */
	UE_API virtual void Logout(AController* Exiting) override;

private:
	/** 查找当前模板体验注入 GameState 的服务器组件。 */
	UTemplatePlayerSpawningManagerComponent* GetSpawningManager() const;
};

#undef UE_API
