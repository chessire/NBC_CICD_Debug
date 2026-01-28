// Copyright Epic Games, Inc. All Rights Reserved.

#include "Cicd_debugProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Cicd_debug.h"

LLM_DEFINE_TAG(Dummy);

DECLARE_CYCLE_STAT(TEXT("Hit Projectile"), STAT_HitProjectile, STATGROUP_CICD_DEBUG);

ACicd_debugProjectile::ACicd_debugProjectile() 
{
	// Use a sphere as a simple collision representation
	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionComp->InitSphereRadius(5.0f);
	CollisionComp->BodyInstance.SetCollisionProfileName("Projectile");
	CollisionComp->OnComponentHit.AddDynamic(this, &ACicd_debugProjectile::OnHit);		// set up a notification for when this component hits something blocking

	// Players can't walk on it
	CollisionComp->SetWalkableSlopeOverride(FWalkableSlopeOverride(WalkableSlope_Unwalkable, 0.f));
	CollisionComp->CanCharacterStepUpOn = ECB_No;

	// Set as root component
	RootComponent = CollisionComp;

	// Use a ProjectileMovementComponent to govern this projectile's movement
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->InitialSpeed = 3000.f;
	ProjectileMovement->MaxSpeed = 3000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = true;

	// Die after 3 seconds by default
	InitialLifeSpan = 3.0f;
}

void ACicd_debugProjectile::BeginPlay()
{
	Super::BeginPlay();
	//ensureMsgf(false, TEXT("Test ensureMsgf BeginPlay!!!!!!!!!!"));
	// checkf(false, TEXT("Test verifyf BeginPlay!!!!!!!!!!"));
	LLM_SCOPE_BYNAME(TEXT("Dummy"));
	//LLM_SCOPE_BYTAG(Dummy);
	for(int i = 0 ; i < 1000 ; ++i)
	{
		DummyData[i] = MakeShared<FDummyData>();
	}
}

void ACicd_debugProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	QUICK_SCOPE_CYCLE_COUNTER(STAT_QuickHitProjectile);
	SCOPE_CYCLE_COUNTER(STAT_HitProjectile);
	for (int i = 0; i < 100000; ++i)
	{
	}
	// Only add impulse and destroy projectile if we hit a physics
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherComp != nullptr) && OtherComp->IsSimulatingPhysics())
	{
		OtherComp->AddImpulseAtLocation(GetVelocity() * 100.0f, GetActorLocation());

		Destroy();
	}
}