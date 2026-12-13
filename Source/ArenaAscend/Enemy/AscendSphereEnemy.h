#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AscendSphereEnemy.generated.h"

UCLASS()
class ARENAASCEND_API AAscendSphereEnemy : public AActor
{
	GENERATED_BODY()

public:
	AAscendSphereEnemy();
	virtual void Tick(float deltaTime) override;

	void Die(const APawn* killer);

public:
	static constexpr ECollisionChannel CollisionChannel = ECC_GameTraceChannel1;

private:
	UPROPERTY(EditAnywhere, Category = "Ascend|Enemy", meta = (ClampMin = "0.0", Units = "cm/s"))
	double MoveSpeed = 300.0;

	UPROPERTY(EditAnywhere, Category = "Ascend|Enemy", meta = (ClampMin = "0.0", Units = "cm"))
	double StopDistance = 110.0;

	static constexpr int32 ScorePerKill = 100;
};
