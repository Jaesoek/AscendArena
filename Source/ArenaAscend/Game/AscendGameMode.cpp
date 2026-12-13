#include "AscendGameMode.h"

#include "ArenaAscend/Enemy/AscendSphereEnemy.h"
#include "ArenaAscend/Game/AscendGameState.h"
#include "ArenaAscend/Player/AscendPlayerController.h"
#include "ArenaAscend/UI/AscendUISettings.h"
#include "ArenaAscend/UI/HUD/AscendHUDInGame.h"
#include "ArenaAscend/UI/HUD/AscendHUDLobby.h"

#include "CollisionShape.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AAscendGameMode::AAscendGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> playerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (playerPawnBPClass.Class != nullptr)
	{
		DefaultPawnClass = playerPawnBPClass.Class;
	}

	PlayerControllerClass = AAscendPlayerController::StaticClass();

	if (const UAscendUISettings* uiSettings = UAscendUISettings::Get())
	{
		HUDClass = uiSettings->GetHUDClass(DefaultHUDId);
	}

	if (HUDClass == nullptr)
	{
		HUDClass = AAscendHUDInGame::StaticClass();
	}

	GameStateClass = AAscendGameState::StaticClass();
}

void AAscendGameMode::InitializeHUDForPlayer_Implementation(APlayerController* newPlayer)
{
	// Network matches keep their server-driven start and gameplay HUD.
	if (GetNetMode() == NM_Standalone && newPlayer->IsPrimaryPlayer() && !HasActorBegunPlay())
	{
		if (const auto lobbyClass = UAscendUISettings::Get()->GetHUDClass(TEXT("HUD.Lobby")))
		{
			newPlayer->ClientSetHUD(lobbyClass);
			return;
		}
	}

	Super::InitializeHUDForPlayer_Implementation(newPlayer);
}

void AAscendGameMode::StartPlay()
{
	Super::StartPlay();

	// Wait only if the lobby was actually created during BeginPlay.
	const APlayerController* player = GetWorld()->GetFirstPlayerController();
	const auto* lobby = player ? player->GetHUD<AAscendHUDLobby>() : nullptr;
	if (!lobby || !lobby->GetCurrentScene())
	{
		StartArena();
	}
}

void AAscendGameMode::StartArena()
{
	if (ActivePhaseIndex != INDEX_NONE)
	{
		return;
	}

	APlayerController* player = GetWorld()->GetFirstPlayerController();
	if (player && player->GetHUD<AAscendHUDLobby>())
	{
		player->ClientSetHUD(HUDClass);
	}

	if (PhaseDurations.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("No phase durations were configured. Phase progression will not start."));
		return;
	}

	StartPhase(0);
}

void AAscendGameMode::SpawnMonstersForPhase_Implementation(const int32 phaseNumber)
{
	if (GetWorldTimerManager().TimerExists(MonsterSpawnTimerHandle))
	{
		return;
	}

	FTimerManagerTimerParameters timerParams;
	timerParams.bLoop = true;
	timerParams.bMaxOncePerFrame = true;
	GetWorldTimerManager().SetTimer(MonsterSpawnTimerHandle, this, &ThisClass::SpawnMonster,
		FMath::Max(0.1f, MonsterSpawnInterval), timerParams);
	SpawnMonster();
}

void AAscendGameMode::SpawnMonster()
{
	const ACharacter* character = UGameplayStatics::GetPlayerCharacter(this, 0);
	if (!IsValid(character))
	{
		return;
	}

	const FVector origin = character->GetActorLocation();
	constexpr float enemyRadius = 50.0f;
	constexpr int32 directionCount = 8;
	const double startAngle = FMath::FRandRange(0.0, 360.0);
	const FCollisionShape sphere = FCollisionShape::MakeSphere(enemyRadius);
	const FCollisionObjectQueryParams obstacles(ECC_WorldStatic);

	// 벽 너머에 생성되지 않도록 무작위 방향부터 45도씩 돌며 빈 경로를 찾습니다.
	for (int32 index = 0; index < directionCount; ++index)
	{
		const double angle = startAngle + index * (360.0 / directionCount);
		const FVector direction = FRotator(0.0, angle, 0.0).Vector();
		const FVector start = origin + direction * enemyRadius;
		const FVector spawnLocation = origin + direction * 500.0;
		if (!GetWorld()->SweepTestByObjectType(start, spawnLocation, FQuat::Identity, obstacles, sphere))
		{
			GetWorld()->SpawnActor<AAscendSphereEnemy>(spawnLocation, FRotator::ZeroRotator);
			return;
		}
	}
}

void AAscendGameMode::StartPhase(const int32 phaseIndex)
{
	check(HasAuthority());
	check(PhaseDurations.IsValidIndex(phaseIndex));

	ActivePhaseIndex = phaseIndex;
	const float phaseDuration = FMath::Max(0.01f, PhaseDurations[ActivePhaseIndex]);
	const float phaseEndTime = GetWorld()->GetTimeSeconds() + phaseDuration;

	if (AAscendGameState* ascendGameState = GetGameState<AAscendGameState>())
	{
		ascendGameState->SetPhaseState(ActivePhaseIndex + 1, phaseEndTime);
	}

	SpawnMonstersForPhase(ActivePhaseIndex + 1);
	GetWorldTimerManager().SetTimer(PhaseTimerHandle, this, &ThisClass::AdvancePhase, phaseDuration, false);
}

void AAscendGameMode::AdvancePhase()
{
	const int32 nextPhaseIndex = ActivePhaseIndex + 1;
	if (PhaseDurations.IsValidIndex(nextPhaseIndex))
	{
		StartPhase(nextPhaseIndex);
		return;
	}

	GetWorldTimerManager().ClearTimer(PhaseTimerHandle);
	GetWorldTimerManager().ClearTimer(MonsterSpawnTimerHandle);
	OnAllPhasesCompleted();
}
