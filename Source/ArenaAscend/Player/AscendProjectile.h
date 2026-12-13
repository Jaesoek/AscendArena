#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AscendProjectile.generated.h"

UCLASS()
class ARENAASCEND_API AAscendProjectile : public AActor
{
	GENERATED_BODY()

public:
	AAscendProjectile();

private:
	UFUNCTION()
	void HandleProjectileStop(const FHitResult& hit);
};
