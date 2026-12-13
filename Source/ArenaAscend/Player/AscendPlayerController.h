#pragma once

#include "CoreMinimal.h"
#include "Engine/NetSerialization.h"
#include "GameFramework/PlayerController.h"
#include "AscendPlayerController.generated.h"

UCLASS()
class ARENAASCEND_API AAscendPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void PlayerTick(float deltaTime) override;

private:
	void UpdateCursorAim(float deltaTime);

	UFUNCTION(Server, Reliable)
	void ServerFire(FVector_NetQuantizeNormal direction);

private:
	/** Smoothness of the character's horizontal rotation toward the mouse cursor. */
	UPROPERTY(EditDefaultsOnly, Category = "Aiming", meta = (ClampMin = "0.0"))
	float CursorRotationInterpSpeed = 15.0f;

	/** Collision channel used to find the world position beneath the mouse cursor. */
	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	TEnumAsByte<ECollisionChannel> CursorTraceChannel = ECC_Visibility;
};
