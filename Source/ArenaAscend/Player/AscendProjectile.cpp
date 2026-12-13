#include "AscendProjectile.h"

#include "ArenaAscend/Enemy/AscendSphereEnemy.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AAscendProjectile::AAscendProjectile()
{
	bReplicates = true;
	SetReplicateMovement(true);
	InitialLifeSpan = 3.0f;

	constexpr float radius = 12.0f;
	auto* collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	SetRootComponent(collision);
	collision->InitSphereRadius(radius);
	collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	collision->SetCollisionObjectType(ECC_WorldDynamic);
	collision->SetCollisionResponseToAllChannels(ECR_Ignore);
	collision->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	collision->SetCollisionResponseToChannel(AAscendSphereEnemy::CollisionChannel, ECR_Block);

	auto* mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	mesh->SetupAttachment(collision);
	mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	mesh->SetRelativeScale3D(FVector(radius / 50.0f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> sphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (sphereAsset.Succeeded())
	{
		mesh->SetStaticMesh(sphereAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> blueMaterial(TEXT("/Game/LevelPrototyping/Materials/MI_Solid_Blue.MI_Solid_Blue"));
	if (blueMaterial.Succeeded())
	{
		mesh->SetMaterial(0, blueMaterial.Object);
	}

	auto* movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	movement->InitialSpeed = 1800.0f;
	movement->ProjectileGravityScale = 0.0f;
	movement->OnProjectileStop.AddDynamic(this, &ThisClass::HandleProjectileStop);
}

void AAscendProjectile::HandleProjectileStop(const FHitResult& hit)
{
	if (!HasAuthority())
	{
		return;
	}

	if (auto* enemy = Cast<AAscendSphereEnemy>(hit.GetActor()))
	{
		enemy->Die(GetInstigator());
	}
	Destroy();
}
