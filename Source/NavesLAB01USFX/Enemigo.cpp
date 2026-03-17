#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Pawn.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
		TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'")
	);

	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

	PosicionInicial = GetActorLocation();
	PuntosRuta.Empty();

	PuntosRuta.Add(PosicionInicial);

	for (int32 i = 0; i < 10; i++)
	{
		float X = FMath::RandRange(WorldLimitesMin.X, WorldLimitesMax.X);
		float Y = FMath::RandRange(WorldLimitesMin.Y, WorldLimitesMax.Y);
		FVector NuevoPuntoRuta(X, Y, PosicionInicial.Z);
		PuntosRuta.Add(NuevoPuntoRuta);
	}

	IndicePuntoRutaActual = 1;
}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// MODO KAMIKAZE
	if (bKamikaze && ObjetivoKamikaze)
	{
		FVector PosicionActual = GetActorLocation();
		FVector PosicionObjetivo = ObjetivoKamikaze->GetActorLocation();

		float Distancia = FVector::Dist(PosicionActual, PosicionObjetivo);

		// Si llega cerca del jugador, se destruye
		if (Distancia <= Tolerancia)
		{
			UE_LOG(LogTemp, Warning, TEXT("Enemigo kamikaze impacto al jugador"));
			Destroy();
			return;
		}

		FVector Direccion = (PosicionObjetivo - PosicionActual).GetSafeNormal();
		FVector NuevaUbicacion = PosicionActual + (Direccion * VelocidadKamikaze * DeltaTime);

		SetActorLocation(NuevaUbicacion);
		SetActorRotation(Direccion.Rotation());

		return;
	}

	// MODO FORMACION
	if (!bMovimientoAutonomo)
	{
		FVector PosicionActual = GetActorLocation();
		float Distancia = FVector::Dist(PosicionActual, PosicionDestinoGameMode);

		if (Distancia <= Tolerancia)
		{
			return;
		}
		else
		{
			FVector Direccion = (PosicionDestinoGameMode - PosicionActual).GetSafeNormal();
			FVector NuevaUbicacion = PosicionActual + (Direccion * VelocidadMovimiento * DeltaTime);
			SetActorLocation(NuevaUbicacion);
		}
	}
	// MODO AUTONOMO
	else if (PuntosRuta.Num() > 1)
	{
		FVector UbicacionActual = GetActorLocation();
		FVector UbicacionDestino = PuntosRuta[IndicePuntoRutaActual];

		float Distancia = FVector::Dist(UbicacionActual, UbicacionDestino);

		if (Distancia <= Tolerancia)
		{
			IndicePuntoRutaActual++;
			if (IndicePuntoRutaActual >= PuntosRuta.Num())
			{
				IndicePuntoRutaActual = 0;
			}
		}
		else
		{
			FVector Direccion = (UbicacionDestino - UbicacionActual).GetSafeNormal();
			FVector NuevaUbicacion = UbicacionActual + (Direccion * VelocidadMovimiento * DeltaTime);
			SetActorLocation(NuevaUbicacion);
		}
	}
}