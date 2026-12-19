// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "QuestGiverComponent.generated.h"

class UTextRenderComponent; //3d text that floats in the game 
class UPlayerStatsComponent; //keeps track of player levels, kills and quest progress




//Blueprintspawnable allows me to add this to BP_RPGHERO by clicking the Add+ button in the bp editor
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BOOKQUEST_API UQuestGiverComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// constructor, Sets default values for this component's properties
	UQuestGiverComponent();

	//checks distance to the player so text only shows up at a certain distance and keeps the text facing the camera
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)override;

	//adds property to detail panel of npc for editing
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Quest")
	//number of monsters player must defeat to complete quest
	int32 KillsRequired = 15;

	//gain 10 levels when completing the quest as a reward
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	int32 LevelReward = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	//this controls how close the player has to be to the npc to start the quest
	float TalkRange = 400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	//how high above the npc the text floats
	float TextHeight = 130.0f;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	//bounds to onenemykilled event
	UFUNCTION()
	//called when player defeats enemy
	void HandleEnemyKilled(int32 TotalEnemiesDefeated);

	//start quest when player walks up
	void AcceptQuest();
	//updates npc text depending on player progress
	void CompleteQuest();
	void RefreshNPCText();
	//tracks quest progress
	int32 GetKillProgress() const;

	

	//text faces camera
	void FaceCamera(UTextRenderComponent* Text);

	//text component above actor
	UTextRenderComponent* CreateTextAbove(AActor* Target);

	//protect pointers from garbage collector
	UPROPERTY()
	TObjectPtr<UTextRenderComponent>NPCText;

	UPROPERTY()
	//quest info above player head based on progress
	TObjectPtr<UTextRenderComponent> PlayerText;

	UPROPERTY()
	TObjectPtr<UPlayerStatsComponent>PlayerStats;
	
	//timer to hide player text
	FTimerHandle PlayerTextTimer;

private:

	//message above players head for quest data 
	void ShowPlayerText(const FString& message, FColor Color, float Duration);
	void HidePlayerText();

	/*
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		*/
};
