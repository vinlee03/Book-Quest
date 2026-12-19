// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false; //health only changes when character is damaged or healed

	
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth; //set current health to max health at the start of the game

	//Listen for damage sent by UGameplayStatics::ApplyDamage. Works great because enemy bite uses this too
	if(AActor*OwnerActor = GetOwner())
	{
		OwnerActor->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleTakeAnyDamage);
	}

	//this is just for player character because only applies if actor has a HUD class set
	//this creates the health bar widget and adds it to the viewport
	
	if (PlayerHUDClass)
	{
		//APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
		if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0))
		{
			PlayerHUDWidget = CreateWidget<UUserWidget>(PlayerController, PlayerHUDClass);
			if (PlayerHUDWidget)
			{
				PlayerHUDWidget->AddToViewport();
				SetHealthBarWidget(PlayerHUDWidget);

			}
		}
	}

	UpdateHealthBar(); // Update the health bar at the start of the game

	
	
}

void UHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if(bIsDead || Damage <= 0.0f)
	{
		return; //if the character is already dead or damage is less than or equal to 0, do nothing
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 0.0f, MaxHealth); //clamp the current health between 0 and max health
	UpdateHealthBar(); // Update the health bar when damage is taken
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth); // Broadcast the health changed event

	if(CurrentHealth <= 0.0f)
	{
		bIsDead = true; //set the character to dead
		OnDeath.Broadcast(DamageCauser); // Broadcast the death event
	}
}

void UHealthComponent::Heal(float Amount)
{
	if(bIsDead || Amount <= 0.0f)
	{
		return; //if the character is already dead or heal amount is less than or equal to 0, do nothing
	}
	CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth); //clamp the current health between 0 and max health
	UpdateHealthBar(); // Update the health bar when healing is applied
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth); // Broadcast the health changed event
}

void UHealthComponent::ResetHealth()
{
	bIsDead = false; //reset the dead state
	CurrentHealth = MaxHealth; //reset the current health to max health
	UpdateHealthBar(); // Update the health bar when health is reset
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth); // Broadcast the health changed event
}

void UHealthComponent::SetMaxHealth(float NewMaxHealth, bool bRefill)
{
	MaxHealth = FMath::Max(1.0f, NewMaxHealth); //ensure max health is at least 1.0f
	CurrentHealth = bRefill ? MaxHealth : FMath::Min(CurrentHealth, MaxHealth); //if refill is true, set current health to max health, otherwise clamp current health to new max health
	UpdateHealthBar(); // Update the health bar when max health is changed
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth); // Broadcast the health changed event
}
float UHealthComponent::GetHealthPercent() const
{
	return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; //return the current health percentage
}

void UHealthComponent::SetHealthBarWidget(UUserWidget* Widget)
{
	HealthBarWidget = Widget; //set the health bar widget
	UpdateHealthBar(); // Update the health bar when the widget is set
	
}

void UHealthComponent::UpdateHealthBar()
{
	if (!HealthBarWidget)
	{
		return;
	}
	if(UProgressBar*Bar = Cast<UProgressBar>(HealthBarWidget->GetWidgetFromName(TEXT("HealthBar"))))
	{
		Bar->SetPercent(GetHealthPercent()); //set the health bar percentage to the current health percentage
	}
}



