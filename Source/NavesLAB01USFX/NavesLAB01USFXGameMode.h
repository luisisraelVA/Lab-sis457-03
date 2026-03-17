#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavesLAB01USFXGameMode.generated.h"

class AEnemigo;
class APawn;

UCLASS(MinimalAPI)
class ANavesLAB01USFXGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavesLAB01USFXGameMode();

public:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	TArray<AEnemigo*> AEnemigos;

	FTimerHandle TimerFormacion;
	FTimerHandle TimerKamikaze;

	void FormarNavesFrentePawn();
	void LanzarAtaqueKamikaze();   // NUEVO

	APawn* PlayerPawn;

	float IntervaloFormacion = 5.0f;
	float IntervaloKamikaze = 7.0f; // NUEVO

	float EspaciadoVertical = 100.0f;
};