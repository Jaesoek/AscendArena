#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AscendGameMode.generated.h"

UCLASS()
class ARENAASCEND_API AAscendGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAscendGameMode();
	virtual void StartPlay() override;

	void StartArena();

protected:
	virtual void InitializeHUDForPlayer_Implementation(APlayerController* newPlayer) override;

	/** 페이즈 시작 시 서버에서 호출됩니다. 기본 구현은 페이즈가 바뀌어도 같은 생성 주기를 유지합니다. */
	UFUNCTION(BlueprintNativeEvent, Category = "Ascend|Phase")
	void SpawnMonstersForPhase(int32 phaseNumber);
	virtual void SpawnMonstersForPhase_Implementation(int32 phaseNumber);

	/** 설정된 마지막 페이즈가 끝난 뒤 서버에서 호출됩니다. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Ascend|Phase")
	void OnAllPhasesCompleted();

private:
	void StartPhase(int32 phaseIndex);
	void AdvancePhase();
	void SpawnMonster();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Ascend|UI")
	FName DefaultHUDId = TEXT("HUD.InGame");

	/** 각 페이즈의 지속 시간(초)입니다. 배열 순서가 페이즈 순서입니다. */
	UPROPERTY(EditDefaultsOnly, Category = "Ascend|Phase", meta = (ClampMin = "0.01"))
	TArray<float> PhaseDurations = { 60.0f, 60.0f, 60.0f };

	UPROPERTY(EditDefaultsOnly, Category = "Ascend|Enemy", meta = (ClampMin = "0.1", Units = "s"))
	float MonsterSpawnInterval = 2.0f;

private:
	FTimerHandle PhaseTimerHandle;
	FTimerHandle MonsterSpawnTimerHandle;
	int32 ActivePhaseIndex = INDEX_NONE;
};
