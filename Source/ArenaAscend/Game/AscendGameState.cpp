#include "AscendGameState.h"

#include "Net/UnrealNetwork.h"

float AAscendGameState::GetPhaseRemainingSeconds() const
{
	return FMath::Max(0.0f, PhaseEndServerTime - GetServerWorldTimeSeconds());
}

void AAscendGameState::SetPhaseState(const int32 newPhase, const float newPhaseEndServerTime)
{
	check(HasAuthority());

	const int32 previousPhase = CurrentPhase;
	CurrentPhase = newPhase;
	PhaseEndServerTime = newPhaseEndServerTime;
	ForceNetUpdate();
	NotifyPhaseChanged(previousPhase);
}

void AAscendGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& outLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(outLifetimeProps);

	// DOREPLIFETIME requires a parameter named OutLifetimeProps.
	const auto registerPhaseProperty = [&outLifetimeProps](FName propertyName)
	{
		const FProperty* property = GetReplicatedProperty(StaticClass(), StaticClass(), propertyName);
		RegisterReplicatedLifetimeProperty(property, outLifetimeProps, FDoRepLifetimeParams{});
	};

	registerPhaseProperty(GET_MEMBER_NAME_CHECKED(ThisClass, CurrentPhase));
	registerPhaseProperty(GET_MEMBER_NAME_CHECKED(ThisClass, PhaseEndServerTime));
}

void AAscendGameState::OnRep_PhaseState()
{
	NotifyPhaseChanged(LastNotifiedPhase);
}

void AAscendGameState::NotifyPhaseChanged(const int32 previousPhase)
{
	if (previousPhase == CurrentPhase)
	{
		return;
	}

	LastNotifiedPhase = CurrentPhase;
	OnPhaseChanged.Broadcast(previousPhase, CurrentPhase);
}
