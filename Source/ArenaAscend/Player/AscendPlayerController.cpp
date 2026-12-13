#include "AscendPlayerController.h"

#include "ArenaAscend/Enemy/AscendSphereEnemy.h"
#include "ArenaAscend/Game/AscendGameState.h"
#include "ArenaAscend/Player/AscendProjectile.h"
#include "ArenaAscend/UI/HUD/AscendHUDInGame.h"

#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/Pawn.h"
#include "InputCoreTypes.h"

void AAscendPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		SetShowMouseCursor(!UsesTouchControls());
	}
}

void AAscendPlayerController::PlayerTick(float deltaTime)
{
	Super::PlayerTick(deltaTime);

	FVector2D cursorPosition;
	if (IsLocalController() && !UsesTouchControls() && GetMousePosition(cursorPosition.X, cursorPosition.Y))
	{
		UpdateAim(cursorPosition, deltaTime, WasInputKeyJustPressed(EKeys::LeftMouseButton));
	}
}

bool AAscendPlayerController::InputTouch(FTouchId touchId, ETouchType::Type type, const FVector2D& touchLocation, float force, uint64 timestamp)
{
	const auto* hud = GetHUD<AAscendHUDInGame>();
	if (!UsesTouchControls() || !IsValid(hud))
	{
		return Super::InputTouch(touchId, type, touchLocation, force, timestamp);
	}

	// 이동 스틱은 Slate가 먼저 처리합니다. 남은 터치는 IMC_Default의 Touch1 점프로 전달하지 않습니다.
	if (type == ETouchType::Began)
	{
		if (hud->IsJumpButtonAt(touchLocation))
		{
			if (!JumpTouch.IsSet() && IsValid(GetCharacter()))
			{
				JumpTouch = touchId;
				GetCharacter()->Jump();
			}
		}
		else
		{
			UpdateAim(touchLocation, 0.0f, true);
		}
	}
	else if (type == ETouchType::Ended && JumpTouch.IsSet() && JumpTouch.GetValue() == touchId)
	{
		ReleaseTouchJump(false);
	}
	return true;
}

void AAscendPlayerController::FlushPressedKeys()
{
	ReleaseTouchJump(true);
	Super::FlushPressedKeys();
}

void AAscendPlayerController::ReleaseTouchJump(bool cancel)
{
	ACharacter* character = GetCharacter();
	// 기본 점프는 이동 업데이트가 입력을 소비합니다. 같은 프레임의 짧은 탭도 유지합니다.
	if (JumpTouch.IsSet() && IsValid(character) && (cancel || character->GetJumpMaxHoldTime() > 0.0f))
	{
		character->StopJumping();
	}
	JumpTouch.Reset();
}

void AAscendPlayerController::UpdateAim(const FVector2D& screenPosition, float deltaTime, bool fire)
{
	APawn* controlledPawn = GetPawn();
	FVector rayOrigin;
	FVector rayDirection;
	if (!IsValid(controlledPawn) || !DeprojectScreenPositionToWorld(screenPosition.X, screenPosition.Y, rayOrigin, rayDirection))
	{
		return;
	}

	const FVector pawnLocation = controlledPawn->GetActorLocation();
	const FVector rayEnd = rayOrigin + rayDirection * HitResultTraceDistance;
	FHitResult cursorHit;
	GetWorld()->LineTraceSingleByChannel(cursorHit, rayOrigin, rayEnd, CursorTraceChannel);

	FVector directionToCursor;
	if (const auto* enemy = Cast<AAscendSphereEnemy>(cursorHit.GetActor()))
	{
		directionToCursor = (enemy->GetActorLocation() - pawnLocation).GetSafeNormal();
	}
	else
	{
		// 빈 곳은 탄환 높이에 커서를 투영해 쿼터뷰에서도 탄도가 커서를 지나도록 합니다.
		const FVector aimPoint = rayDirection.Z < -UE_KINDA_SMALL_NUMBER && rayOrigin.Z > pawnLocation.Z
			? FMath::RayPlaneIntersection(rayOrigin, rayDirection, FPlane(pawnLocation, FVector::UpVector))
			: rayEnd;
		directionToCursor = (aimPoint - pawnLocation).GetSafeNormal2D();
	}

	if (directionToCursor.IsNearlyZero())
	{
		directionToCursor = controlledPawn->GetActorForwardVector();
	}

	const FRotator targetRotation(0.0f, directionToCursor.Rotation().Yaw, 0.0f);
	// 한 번의 탭만으로도 발사 방향까지 회전해야 합니다.
	controlledPawn->SetActorRotation(UsesTouchControls() ? targetRotation :
		FMath::RInterpTo(controlledPawn->GetActorRotation(), targetRotation, deltaTime, CursorRotationInterpSpeed));

	if (fire)
	{
		ServerFire(directionToCursor);
	}
}

void AAscendPlayerController::ServerFire_Implementation(FVector_NetQuantizeNormal direction)
{
	const auto* gameState = GetWorld()->GetGameState<AAscendGameState>();
	APawn* shooter = GetPawn();
	if (!gameState || gameState->CurrentPhase <= 0 || !IsValid(shooter)
		|| direction.ContainsNaN() || direction.IsNearlyZero())
	{
		return;
	}

	FActorSpawnParameters spawnParams;
	spawnParams.Owner = shooter;
	spawnParams.Instigator = shooter;
	GetWorld()->SpawnActor<AAscendProjectile>(shooter->GetActorLocation(), direction.Rotation(), spawnParams);
}
