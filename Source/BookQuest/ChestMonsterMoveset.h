// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "ChestMonsterMoveset.generated.h"


UCLASS()
class BOOKQUEST_API AChestMonsterMoveset : public ACharacter
{
	GENERATED_BODY()
	bool bIsChasing = false; // tracks whether the enemy is currently chasing the player

public:
	// Sets default values for this character's properties
	AChestMonsterMoveset();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//distance where the enemy detects player
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy AI")
	float DetectionRange = 500.0f;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//Checks whether player is within detection range
	void CheckForPlayer();

	//Stores a reference to the Player

	AActor* PlayerCharacter;
	bool bIsChasingPlayer = false; // tracks whether the enemy is currently chasing the player

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
