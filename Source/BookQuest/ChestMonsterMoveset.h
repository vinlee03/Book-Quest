// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "ChestMonsterMoveset.generated.h"

class UAnimMontage; //needed for the animation montage to be used in the attack function
class UHealthComponent; //enemy hp value
class UWidgetComponent; //the bar showing enemy hp
class UAnimationAsset; //death animation for enemy
UCLASS()
class BOOKQUEST_API AChestMonsterMoveset : public ACharacter
{
	GENERATED_BODY()
	//bool enemyIsChasing = false; // tracks whether the enemy is currently chasing the player

public:
	// Sets default values for this character's properties
	AChestMonsterMoveset();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//distance where the enemy detects player
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy AI")
	float DetectionRange = 1500.0f;

	//how close enemy gets to player before stopping
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy AI")
	float StopDistance = 150.0f;

	//attack animation montage for enemy character plays ChestMonster_Attack01anim
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Enemy Battle")
	TObjectPtr<UAnimMontage>AttackMontage; //editanywhere allows change to the animation montage in the editor, BlueprintReadWrite allows access to blueprints, Category is for organization in the editor

	//Distance where the enemy starts attacking the player
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Battle")
	float AttackRange = 350.0f;

	//the amount of seconds between each attack
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Battle")
	float AttackCooldownTime = 2.0f;

	//damage delt to player each time the enemy lands an attack
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Battle")
	float attackDamage = 10.0f;

	//seconds after the attack starts when the attack lands. I might have to tweak this to match animation a bit better
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Battle")
	float attackDamageDelay = 0.5f;

	//death animation plays when enemy health reaches 0
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category ="Enemy Battle")
	TObjectPtr<UAnimationAsset>DeathAnimation;

	//Seconds after death before the enemy disappears
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category="Enemy Battle")
	float DeathDisappearDelay = 3.0f;
	
	//xp player gets from killing enemy
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category ="Enemy Battle")
	int32 XPReward = 50;
	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//Checks whether player is within detection range
	void CheckForPlayer();

	//Stores a reference to the Player. Uproperty will keep the reference valid even if the player is destroyed and respawned
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Enemy AI")
	TObjectPtr<ACharacter> PlayerCharacter;

	//tracks whether the enemy is currently chasing the player
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Enemy AI")
	bool enemyIsChasing = false;

	//set to true when enemy hp reaches 0
	UPROPERTY(VisibleInstanceOnly, BlueprintReadWrite, Category = "Enemy AI")
	bool enemyIsCooked = false;

	//set to true when enemy is attacking. important for tracking whether the enemy can attack again or not
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Enemy Battle")
	bool enemyIsAttackingNow = false;

	//AActor* PlayerCharacter;
	//bool enemyIsChasing = false; // tracks whether the enemy is currently chasing the player

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//keeps track of the enemy health and takes damage from player attacks
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHealthComponent> HealthComponent; //health component for the enemy character

	//floating health bar above the enemy's head
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UWidgetComponent> HealthBarWidgetComponent; //widget component for the enemy character's health bar

protected:
	

	//damage player if still close when attack lands
	UFUNCTION(BlueprintCallable, Category = "Enemy Battle")
	void DealDamageToPlayer();

	//called when attack animation is finished. lets monster move again
	UFUNCTION()
	void OnAttackAnimationFinished(UAnimMontage* Montage, bool bInterrupted);

	//turen enemy to face the player
	void FacePlayer();

	//called by health component after hp reaches 0
	UFUNCTION()
	void HandleDeath(AActor* Killer);

private: 
	void TryAttack();
	float LastAttackTime = -1000.f; // Initialize to negative 1000 to allow immediate attack on spawn
	FTimerHandle AttackCooldownTimerHandle; // Times when the bite attack lands
	//Cooldown code: start attack when cooldown is finished
	




};
