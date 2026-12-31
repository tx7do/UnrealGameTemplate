// Copyright UnrealGameTemplate. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GTPlayerController.generated.h"

UCLASS()
class UNREALGAMETEMPLATE_API AGTPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AGTPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	void OnToggleMenuPressed();
	void OnToggleDebugHudPressed();
};
