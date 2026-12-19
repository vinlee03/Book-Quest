// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerStatsComponent.h"
#include "HealthComponent.h"
#include "MeleeAttackComponent.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"

// Sets default values for this component's properties
UPlayerStatsComponent::UPlayerStatsComponent()
{
	//component does not run every frame that's not needed
	PrimaryComponentTick.bCanEverTick = false;

	
}


// Called when the game starts
void UPlayerStatsComponent::BeginPlay()
{
	Super::BeginPlay();

	//connect to the other components on the player
	//AActor* OwnerActor = GetOwner();
	if (AActor* OwnerActor = GetOwner())
	{
		HealthComp = OwnerActor->FindComponentByClass<UHealthComponent>();
		MeleeComp = OwnerActor->FindComponentByClass<UMeleeAttackComponent>();
	}

	//remember level 1 vals so every higher level can add on top of it
	if (HealthComp)
	{
		startingHP = HealthComp->MaxHealth;
	}
	if (MeleeComp)
	{
		startingAttackPow = MeleeComp->AttackDamage;
	}
	RecalculateStats(true);

	//hud created by hp component, small frame delay before it is updated
	GetWorld()->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &UPlayerStatsComponent::UpdateHUD));
	
}
//called by enemy when a monster is killed by the player.
void UPlayerStatsComponent::AddKill(int32 XPReward)
{
	EnemiesDefeated++;
	OnEnemyKilled.Broadcast(EnemiesDefeated);
	AddXp(XPReward);
}

void UPlayerStatsComponent::AddXp(int32 Amount)
{
	//once the character reaches max level they stop gaining xp
	if (Level >= MaxLevel || Amount <= 0)
	{
		UpdateHUD();
		return;
	}

	CurrentXP += Amount;
	bool bLeveledUp = false;

	//a big xp gain can Level up more than once
	while (Level < MaxLevel)
	{
		int32 Needed = GetXPForNextLevel();
		if (CurrentXP < Needed)
		{
			break;
		}
		CurrentXP -= Needed;
		Level++;
		bLeveledUp = true;
	}

	//helps improve the xp visual once the player reaches max level
	if (Level >= MaxLevel)
	{
		CurrentXP = 0;
	}

	if (bLeveledUp)
	{
		//Level up refils hp bar
		RecalculateStats(true);
		OnLevelUp.Broadcast(Level);
	}
	UpdateHUD();
}

//attack power increase the player gets when they level up
void UPlayerStatsComponent::AddBonusAttack(float Amount)
{
	BonusAttack += Amount;
	RecalculateStats(false);
	UpdateHUD();
}

//boosts level after completing quest
void UPlayerStatsComponent::AddLevels(int32 Amount)
{
	if (Amount <= 0)
	{
		return;
	}

	Level = FMath::Clamp(Level + Amount, 1, MaxLevel);
	if (Level >= MaxLevel)
	{
		CurrentXP = 0;
	}
	RecalculateStats(true);
	OnLevelUp.Broadcast(Level);
	UpdateHUD();

}

//makes each level cost a bit more xp than the previous level
int32 UPlayerStatsComponent::GetXPForNextLevel() const
{
	return XPPerLevel * Level;
}

//stats for level ups are created by rebuilding on level one stats. this is more consistent than using only current values.
void UPlayerStatsComponent::RecalculateStats(bool bRefilHealth)
{
	if (HealthComp)
	{
		HealthComp->SetMaxHealth(startingHP + (Level - 1) * HealthPerLevel, bRefilHealth);
	}
	if (MeleeComp)
	{
		MeleeComp->AttackDamage = startingAttackPow + (Level - 1) * AttackPerLevel + BonusAttack;
	}
}

void UPlayerStatsComponent::UpdateHUD()
{	//put here as a safety measure to prevent game from crashing if the hud does not currently exist
	if (!HealthComp || !HealthComp->PlayerHUDWidget)
	{
		return;
	}
	if (UTextBlock* LevelText = Cast<UTextBlock>(HealthComp->PlayerHUDWidget->GetWidgetFromName(TEXT("LevelText"))))
	{
		FString Text;
		const float currentPlayerPower = MeleeComp ? MeleeComp->AttackDamage : 0.0f;
		//const string attackHudDisplay = "Level %d (MAX) Attack %.0f";
		

		if (Level >= MaxLevel)
		{
			
			//this creates the HUD layout for level up display
			Text = FString::Printf(TEXT("Level %d (MAX) Attack %.0f"), Level, currentPlayerPower);
		}
		else
		{
			//this creates the HUD layout for level up display
			Text = FString::Printf(TEXT("Level %d XP %d / %d Attack %.0f"), Level, CurrentXP, GetXPForNextLevel(),currentPlayerPower);
		}
		LevelText->SetText(FText::FromString(Text));
	}
}


/*
// Called every frame
void UPlayerStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}*/

