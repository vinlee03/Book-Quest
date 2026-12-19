// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h" //allows usage of imporant unreal var types
#include "Components/ActorComponent.h" //logic that allows us to attach to any actor in the game
#include "PlayerStatsComponent.generated.h"

// tells the compiler that these classes exist and allows usage
class UHealthComponent;
class UMeleeAttackComponent;

//this builds the logic for level up mechanic for the game
//tracks enemies defeated needed for quest mechanic
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyKilled, int32, TotalEnemiesDefeated);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLevelUp, int32, NewLevel);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BOOKQUEST_API UPlayerStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerStatsComponent();

	//sets the players starting leve to 1
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Stats")
	int32 Level = 1;

	//experience stored for next level up
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category ="Stats")
	int32 CurrentXP = 0;

	//total enemies defeated this part i need to use for the quest mechanic
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category ="Stats")
	int32 EnemiesDefeated = 0;

	//Permanent extra attack from quest reward
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Stats")
	float BonusAttack = 0.0f;

	//Quest progress mechanic startsout with quest not going. it has to being by approaching npc
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Quest")
	bool bookQuestAccepted = false;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Quest")
	bool bookQuestComplete = false;

	//sets enemy defeat tracker to 0 at the start of the quest.
	//really good mechanic it prevents previous gameplay from messing up the quest values
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category ="Quest")
	int32 QuestStartKills = 0;
	

	//sets the maximum level to 99
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category ="Stats")
	int32 MaxLevel = 99;

	//xp needed for the level level
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	int32 XPPerLevel = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float HealthPerLevel = 10.0f;

	//attack damage increase each level
	UPROPERTY(EditAnywhere, BlueprintReadWrite,Category ="Stats")
	float AttackPerLevel = 5.0f;

	UPROPERTY(BlueprintAssignable, Category = "Stats")
	FOnEnemyKilled OnEnemyKilled;

	UPROPERTY(BlueprintAssignable, Category ="Stats")
	FOnLevelUp OnLevelUp;

	//called by an enemy when the player kills it
	UFUNCTION(BlueprintCallable, Category ="Stats")
	void AddKill(int32 XPReward);

	UFUNCTION(BlueprintCallable, Category ="Stats")
	void AddXp(int32 Amount);

	//permanent attack increase, might alter later for quest reward
	UFUNCTION(BlueprintCallable, Category ="Stats")
	void AddBonusAttack(float Amount);

	//this creates quest reward of an instant 10+ level boost
	UFUNCTION(BlueprintCallable, Category ="Stats")
	void AddLevels(int32 Amount);

	UFUNCTION(BlueprintPure, Category = "Stats")
	int32 GetXPForNextLevel() const;

	//level bonus to max hp and damage
//	void RecalculateStats(bool bRefilHealth);

	//update the level up text as part of the player HUD
	//void UpdateHUD();


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY()
	TObjectPtr<UHealthComponent> HealthComp;

	UPROPERTY()
	TObjectPtr<UMeleeAttackComponent> MeleeComp;

	//start values for the player at level 1
	float startingHP = 100.0f;
	float startingAttackPow = 25.0f;

private:


	//level bonus to max hp and damage
	void RecalculateStats(bool bRefilHealth);
	//update the level up text as part of the player HUD
	void UpdateHUD();

		
};
