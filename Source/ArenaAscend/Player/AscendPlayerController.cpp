#include "AscendPlayerController.h"

#include "Engine/EngineTypes.h"
#include "GameFramework/Pawn.h"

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
		UpdateCursorFacing(deltaTime);
	}
}

void AAscendPlayerController::UpdateCursorFacing(float deltaTime)
{
	FHitResult cursorHit;
	const ETraceTypeQuery traceType = UEngineTypes::ConvertToTraceType(CursorTraceChannel);
	if (!GetHitResultUnderCursorByChannel(traceType, false, cursorHit))
	{
		return;
	}

	APawn* controlledPawn = GetPawn();
	if (!IsValid(controlledPawn))
	{
		return;
	}

	FVector directionToCursor = cursorHit.ImpactPoint - controlledPawn->GetActorLocation();
	directionToCursor.Z = 0.0f;
	if (directionToCursor.IsNearlyZero())
	{
		return;
	}

	const FRotator targetRotation(0.0f, directionToCursor.Rotation().Yaw, 0.0f);
	const FRotator smoothedRotation = FMath::RInterpTo(
		controlledPawn->GetActorRotation(),
		targetRotation,
		deltaTime,
		CursorRotationInterpSpeed);

	controlledPawn->SetActorRotation(smoothedRotation);
}
