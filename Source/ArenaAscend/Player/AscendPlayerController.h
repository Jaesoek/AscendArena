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
	virtual bool InputTouch(FTouchId touchId, ETouchType::Type type, const FVector2D& touchLocation, float force, uint64 timestamp) override;
	virtual void FlushPressedKeys() override;

	bool UsesTouchControls() const { return VirtualJoystick.IsValid(); }
	bool IsTouchJumpPressed() const { return JumpTouch.IsSet(); }

private:
	void UpdateAim(const FVector2D& screenPosition, float deltaTime, bool fire);
	void ReleaseTouchJump(bool cancel);

	UFUNCTION(Server, Reliable)
	void ServerFire(FVector_NetQuantizeNormal direction);

private:
	/** Smoothness of the character's horizontal rotation toward the mouse cursor. */
	UPROPERTY(EditDefaultsOnly, Category = "Aiming", meta = (ClampMin = "0.0"))
	float CursorRotationInterpSpeed = 15.0f;

	/** Collision channel used for both cursor and touch aiming. */
	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	TEnumAsByte<ECollisionChannel> CursorTraceChannel = ECC_Visibility;

	TOptional<FTouchId> JumpTouch;
};
