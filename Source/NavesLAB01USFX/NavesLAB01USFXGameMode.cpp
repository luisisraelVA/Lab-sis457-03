#include "NavesLAB01USFXGameMode.h"
#include "NavesLAB01USFXPawn.h"
#include "Enemigo.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ANavesLAB01USFXGameMode::ANavesLAB01USFXGameMode()
{
	DefaultPawnClass = ANavesLAB01USFXPawn::StaticClass();
	PrimaryActorTick.bCanEverTick = true;
}

void ANavesLAB01USFXGameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World) return;

	// Spawn 10 naves y agregar a array
	for (int32 i = 0; i < 10; i++)
	{
		FVector UbicacionSpawn(-600 + (i * 50), 150 + FMath::Sin(i) * 50, 150);
		AEnemigo* NuevaNave = World->SpawnActor<AEnemigo>(
			AEnemigo::StaticClass(),
			UbicacionSpawn,
			FRotator::ZeroRotator
			);

		if (NuevaNave)
		{
			NuevaNave->bMovimientoAutonomo = true;
			AEnemigos.Add(NuevaNave);
			UE_LOG(LogTemp, Warning, TEXT("Nave %d spawnada"), i);
		}
	}

	PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

	// Timer para formación
	GetWorldTimerManager().SetTimer(
		TimerFormacion,
		this,
		&ANavesLAB01USFXGameMode::FormarNavesFrentePawn,
		IntervaloFormacion,
		true
	);

	// Timer para kamikaze
	GetWorldTimerManager().SetTimer(
		TimerKamikaze,
		this,
		&ANavesLAB01USFXGameMode::LanzarAtaqueKamikaze,
		IntervaloKamikaze,
		true
	);
}

void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ANavesLAB01USFXGameMode::FormarNavesFrentePawn()
{
	if (!PlayerPawn || AEnemigos.Num() == 0)
		return;

	FVector UbicacionPawn = PlayerPawn->GetActorLocation();
	FRotator RotacionPawn = PlayerPawn->GetActorRotation();

	FVector DireccionFrente = RotacionPawn.Vector();
	FVector PosicionBase = UbicacionPawn + (DireccionFrente * -500);

	for (int32 i = 0; i < AEnemigos.Num(); i++)
	{
		if (AEnemigo* Nave = AEnemigos[i])
		{
			if (Nave->bKamikaze) continue; // no tocar al que ya esté en kamikaze

			FVector PosicionFormacion(
				PosicionBase.X,
				PosicionBase.Y + (i * EspaciadoVertical),
				PosicionBase.Z
			);

			Nave->PosicionDestinoGameMode = PosicionFormacion;
			Nave->SetActorRotation(FRotator(0, RotacionPawn.Yaw, 0));
			Nave->bMovimientoAutonomo = false;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("¡Naves formadas frente al jugador!"));
}

void ANavesLAB01USFXGameMode::LanzarAtaqueKamikaze()
{
	if (!PlayerPawn || AEnemigos.Num() == 0)
		return;

	TArray<AEnemigo*> EnemigosDisponibles;

	for (int32 i = 0; i < AEnemigos.Num(); i++)
	{
		if (IsValid(AEnemigos[i]) && !AEnemigos[i]->bKamikaze)
		{
			EnemigosDisponibles.Add(AEnemigos[i]);
		}
	}

	if (EnemigosDisponibles.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No hay enemigos disponibles para kamikaze"));
		return;
	}

	int32 IndiceAleatorio = FMath::RandRange(0, EnemigosDisponibles.Num() - 1);
	AEnemigo* EnemigoSeleccionado = EnemigosDisponibles[IndiceAleatorio];

	if (EnemigoSeleccionado)
	{
		EnemigoSeleccionado->bKamikaze = true;
		EnemigoSeleccionado->ObjetivoKamikaze = PlayerPawn;
		EnemigoSeleccionado->bMovimientoAutonomo = false;

		UE_LOG(LogTemp, Warning, TEXT("¡Ataque kamikaze activado!"));
	}
}