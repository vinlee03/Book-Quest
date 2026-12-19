// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


class UUserWidget; // Forward declaration of UUserWidget to help create health bar widget

//code for health bar widget interactions with other code
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, CurrentHealth, float, MaxHealth); // Let other code scripts react to the changes in the health bar
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeath, AActor*, Killer); // Let other code scripts react to the death of the player

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BOOKQUEST_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this hp bar properties
	UHealthComponent();

	//health points the character starts with
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100.0f;

	//when the character reaches 0 health points, the character dies
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Health")
	float CurrentHealth = 0.0f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Health")
	bool bIsDead = false;


	//this portion allows this to only be set on the player. this on screen hud is left empty on enemy characters.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	TSubclassOf<UUserWidget> PlayerHUDClass;

	//health onchanged event
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChangedSignature OnHealthChanged; // health changed event


	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnDeath OnDeath; // death event 

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float HealAmount); // function to heal the player

	//full health restore for when player respawns
	UFUNCTION(BlueprintCallable, Category = "Health")
	void ResetHealth();

	//changes max health when player levels up
	UFUNCTION(BlueprintCallable, Category = "Health")
	void SetMaxHealth(float NewMaxHealth, bool bRefill);

	
	UFUNCTION(BlueprintPure, Category = "Health") // function to get the current health percentage
	float GetHealthPercent() const; // function to get the current health percentage

	//using a progress bar to show the health bar on the screen
	void SetHealthBarWidget(UUserWidget*Widget);

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	TObjectPtr<UUserWidget> PlayerHUDWidget; // pointer to the health bar widget


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	
	//void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);

	//void UpdateHealthBar(); // function to update the health bar widget when the health changes

	

private:

	//Unreal calls this function whenever applyDamage hits the character
	UFUNCTION()

	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);

	void UpdateHealthBar(); // function to update the health bar widget when the health changes

	UPROPERTY()
	TObjectPtr<UUserWidget> HealthBarWidget; // pointer to the health bar widget




//public:	
	// Called every frame
//	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
