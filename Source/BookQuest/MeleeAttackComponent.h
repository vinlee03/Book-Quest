// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MeleeAttackComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BOOKQUEST_API UMeleeAttackComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMeleeAttackComponent();

	//damage dealt to each enemy hit by one sword swing. level up and new weapon will change these stats
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Melee Attack")
	float AttackDamage = 25.0f;

	//how far in front of the player the swing reaches
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Melee Attack")
	float AttackReach = 200.0f;

	//width of the swing
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Melee Attack")
	float AttackRadius = 120.0f;

	//debug tool where a red sphere appears where the swing checks for enemies. i'll turn this off later
	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = "Melee Attack")
	bool bShowDebugSphere = true;

	//call this from the player's attack at the moment the sword should hit
	UFUNCTION(BlueprintCallable, Category = "Melee Attack")
	void DoMeleeHit();
/*
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		*/
};
