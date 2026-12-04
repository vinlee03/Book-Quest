// Fill out your copyright notice in the Description page of Project Settings.


#include "ChestMonsterMoveset.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AChestMonsterMoveset::AChestMonsterMoveset()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	AIControllerClass = AAIController::StaticClass(); // Assigns Unreal's built in AI controller class to this enemy character
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned; // Automatically gives the AI controller to this enemy character when it is placed in the world or spawned

}

// Called when the game starts or when spawned
void AChestMonsterMoveset::BeginPlay()
{
	Super::BeginPlay(); // Get a reference to the player character when the game starts
	PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0); // Get a reference to the player character when the game starts
	
}

// Called every frame
void AChestMonsterMoveset::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime); // Call the parent class's Tick function to ensure that any functionality defined in the parent class is executed
	CheckForPlayer(); // Check if the player is within detection range every frame

}

void AChestMonsterMoveset::CheckForPlayer()
{
	if (PlayerCharacter == nullptr) // Check if the player character reference is valid
	{
		return; // If not, exit the function early
	}

	float Distance = GetDistanceTo(PlayerCharacter); // Calculate the distance between the enemy and the player character
	//if enemy enters detection range then enemy chases player
	if (Distance <= DetectionRange && !bIsChasing)
	{
		AAIController* AIController = Cast<AAIController>(GetController()); // Get the AI controller for this enemy character

		if (AIController != nullptr)
		{
			AIController->MoveToActor(PlayerCharacter, 150.0f); // Move towards the player character if within detection range
			bIsChasing = true; // Set the chasing flag to true
		}
	}
	else if (Distance > DetectionRange && bIsChasingPlayer)
	{
		AAIController* AIController = Cast<AAIController>(GetController()); // Get the AI controller for this enemy character
		if (AIController != nullptr)
		{
			AIController->StopMovement(); // Stop moving towards the player character if they are out of detection range
			
		}
		bIsChasingPlayer = false; // Set the chasing flag to false
	}
}


// Called to bind functionality to input
void AChestMonsterMoveset::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

