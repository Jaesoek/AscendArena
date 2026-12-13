#include "AscendPlayerController.h"

#include "ArenaAscend/Enemy/AscendSphereEnemy.h"
#include "ArenaAscend/Game/AscendGameState.h"
#include "ArenaAscend/Player/AscendProjectile.h"

#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "InputCoreTypes.h"

void AAscendPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		bShowMouseCursor = true;
	}
}

void AAscendPlayerController::PlayerTick(float deltaTime)
{
	Super::PlayerTick(deltaTime);

	if (IsLocalController())
	{
		UpdateCursorAim(deltaTime);
	}
}

void AAscendPlayerController::UpdateCursorAim(float deltaTime)
{
	APawn* controlledPawn = GetPawn();
	FVector rayOrigin;
	FVector rayDirection;
	if (!IsValid(controlledPawn) || !DeprojectMousePositionToWorld(rayOrigin, rayDirection))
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
	const FRotator smoothedRotation = FMath::RInterpTo(
		controlledPawn->GetActorRotation(),
		targetRotation,
		deltaTime,
		CursorRotationInterpSpeed);

	controlledPawn->SetActorRotation(smoothedRotation);

	if (WasInputKeyJustPressed(EKeys::LeftMouseButton))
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
