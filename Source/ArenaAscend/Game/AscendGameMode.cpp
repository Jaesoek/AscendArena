#include "AscendGameMode.h"

#include "ArenaAscend/Game/AscendGameState.h"
#include "ArenaAscend/Player/AscendPlayerController.h"
#include "ArenaAscend/UI/AscendUISettings.h"
#include "ArenaAscend/UI/HUD/AscendHUDInGame.h"
#include "ArenaAscend/UI/HUD/AscendHUDLobby.h"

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
	// Intentionally empty. Phase-specific monster spawning will be added here later.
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
	OnAllPhasesCompleted();
}
