// Fill out your copyright notice in the Description page of Project Settings.


#include "Tower.h"
#include "Tank.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Called when the game starts or when spawned
void ATower::BeginPlay()
{
	Super::BeginPlay();

	// Get the player tank reference to interact with it
	// This is done using the UGameplayStatics class to find the player pawn in the game
	Tank = Cast<ATank>(UGameplayStatics::GetPlayerPawn(this, 0));

	// Set a timer to check the fire condition at every FireRate seconds
	GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &ATower::CheckFireCondition, FireRate, true);
}

bool ATower::InFireRange() {
	if (Tank){
		// Calculate the distance between the tower and the tank
		// This is done using the FVector::Dist function, which computes the distance between two points
		float Distance = FVector::Dist(GetActorLocation(), Tank->GetActorLocation());
		// If the distance is less than or equal to the fire range, return true
		if (Distance <= FireRange) {
			return true;
		}
	}
	return false;
}

// Called every frame
void ATower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// If the distance is less than or equal to the fire range, rotate the turret to face the tank
	// This allows the tower to track the tank and potentially fire at it
	// The turret rotation is handled by the RotateTurret function, which is defined in the base pawn class
	if (InFireRange()) {
		RotateTurret(Tank->GetActorLocation());
	}
	
}

void ATower::HandleDestruction() {
	Super::HandleDestruction();
	Destroy();
}

void ATower::CheckFireCondition() {
	// UE tells you to use {} in each loop, even if it is a single line for future updates
	if (Tank == nullptr) return;
	if (InFireRange() && Tank->bAlive) {
		// If the tank is within fire range and alive, call the Fire function to initiate firing
		// This will trigger the tower to fire at the tank
		Fire();
	}
}