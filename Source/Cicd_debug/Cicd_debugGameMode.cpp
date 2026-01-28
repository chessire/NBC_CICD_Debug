// Copyright Epic Games, Inc. All Rights Reserved.

#include "Cicd_debugGameMode.h"
#include "Cicd_debugCharacter.h"
#include "UObject/ConstructorHelpers.h"

ACicd_debugGameMode::ACicd_debugGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

}
