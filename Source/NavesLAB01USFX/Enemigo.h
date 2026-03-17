#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

class UStaticMeshComponent;
class APawn;

UCLASS()
class NAVESLAB01USFX_API AEnemigo : public AActor
{
	GENERATED_BODY()

public:
	AEnemigo();

	UPROPERTY(VisibleAnywhere)
		UStaticMeshComponent* MallaEnemigo;

	float VelocidadMovimiento = 100.0f;
	float VelocidadKamikaze = 250.0f;

	FVector WorldLimitesMin = FVector(-1000, -1000, 0);
	FVector WorldLimitesMax = FVector(1000, 1000, 0);

private:
	TArray<FVector> PuntosRuta;
	int32 IndicePuntoRutaActual = 0;
	FVector PosicionInicial;
	float Tolerancia = 50.0f;

public:
	bool bMovimientoAutonomo = false;

	FVector PosicionDestinoGameMode;

	// NUEVO: variables para kamikaze
	bool bKamikaze = false;
	APawn* ObjetivoKamikaze = nullptr;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
};