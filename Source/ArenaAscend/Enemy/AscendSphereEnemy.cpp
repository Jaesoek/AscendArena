#include "AscendSphereEnemy.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AAscendSphereEnemy::AAscendSphereEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicateMovement(true);

	auto* sphereMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SphereMesh"));
	SetRootComponent(sphereMesh);
	sphereMesh->SetMobility(EComponentMobility::Movable);
	sphereMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	sphereMesh->SetCollisionObjectType(CollisionChannel);
	sphereMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	sphereMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	sphereMesh->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> sphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (sphereAsset.Succeeded())
	{
		sphereMesh->SetStaticMesh(sphereAsset.Object);
	}
}

void AAscendSphereEnemy::Tick(float deltaTime)
{
	Super::Tick(deltaTime);

	if (!HasAuthority())
	{
		return;
	}

	const ACharacter* character = UGameplayStatics::GetPlayerCharacter(this, 0);
	if (!IsValid(character))
	{
		return;
	}

	const FVector toCharacter = character->GetActorLocation() - GetActorLocation();
	const double distance = toCharacter.Size();
	if (distance > StopDistance)
	{
		const double step = FMath::Min(MoveSpeed * deltaTime, distance - StopDistance);
		AddActorWorldOffset(toCharacter * (step / distance));
	}
}

void AAscendSphereEnemy::Die(const APawn* killer)
{
	// Destroy()는 이미 제거 중인 액터에도 true를 반환하므로 중복 처치를 먼저 걸러냅니다.
	if (!HasAuthority() || IsPendingKillPending())
	{
		return;
	}

	APlayerState* playerState = IsValid(killer) ? killer->GetPlayerState() : nullptr;
	if (Destroy() && IsValid(playerState))
	{
		playerState->SetScore(playerState->GetScore() + ScorePerKill);
		playerState->ForceNetUpdate();
	}
}
