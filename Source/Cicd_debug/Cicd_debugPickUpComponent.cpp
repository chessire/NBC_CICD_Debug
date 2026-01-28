// Copyright Epic Games, Inc. All Rights Reserved.

#include "Cicd_debugPickUpComponent.h"

UCicd_debugPickUpComponent::UCicd_debugPickUpComponent()
{
	// Setup the Sphere Collision
	SphereRadius = 32.f;
}

void UCicd_debugPickUpComponent::BeginPlay()
{
	Super::BeginPlay();

	// Register our Overlap Event
	OnComponentBeginOverlap.AddDynamic(this, &UCicd_debugPickUpComponent::OnSphereBeginOverlap);
}

void UCicd_debugPickUpComponent::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Checking if it is a First Person Character overlapping
	ACicd_debugCharacter* Character = Cast<ACicd_debugCharacter>(OtherActor);
	if(Character != nullptr)
	{
		// Notify that the actor is being picked up
		OnPickUp.Broadcast(Character);

		// Unregister from the Overlap Event so it is no longer triggered
		OnComponentBeginOverlap.RemoveAll(this);
	}
}
