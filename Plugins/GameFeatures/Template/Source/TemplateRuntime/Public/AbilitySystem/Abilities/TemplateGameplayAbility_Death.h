// Copyright © 2026 张鸿源. All Rights Reserved.

#pragma once

#include "Abilities/ExtGameplayAbility_Death.h"
#include "TemplateGameplayAbility_Death.generated.h"

#define UE_API TEMPLATERUNTIME_API

/** Template 的默认死亡能力，沿用框架的死亡开始和完成通知。 */
UCLASS(MinimalAPI)
class UTemplateGameplayAbility_Death : public UExtGameplayAbility_Death
{
	GENERATED_BODY()

public:
	/** 初始化框架死亡能力。 */
	UE_API UTemplateGameplayAbility_Death(const FObjectInitializer& ObjectInitializer);

protected:
	/** 服务器完成基础死亡流程，随后由 GameMode 处理重生等待。 */
	UE_API virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};

#undef UE_API
