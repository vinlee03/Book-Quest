// Fill out your copyright notice in the Description page of Project Settings.


#include "ChestMonsterMoveset.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h" // Include the PathFollowingComponent header to access the StopMovement function
#include "Kismet/GameplayStatics.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "TimerManager.h"
#include "Engine/Engine.h" //onscreen help with debugging
#include "HealthComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimationAsset.h"
#include "PlayerStatsComponent.h"

// Sets default values
AChestMonsterMoveset::AChestMonsterMoveset()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	AIControllerClass = AAIController::StaticClass(); // Assigns Unreal's built in AI controller class to this enemy character
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned; // Automatically gives the AI controller to this enemy character when it is placed in the world or spawned

	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent")); // Create the health component for the enemy character


	HealthBarWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidget")); // Create floating hp bar above the enemy's head
	HealthBarWidgetComponent->SetupAttachment(GetRootComponent()); // Attach the health bar widget to the root component of the enemy character
	HealthBarWidgetComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 120.0f));//above enemy's head position. determines how high the hp bar is
	HealthBarWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen); // Set the widget space to screen space so that it always faces the camera
	HealthBarWidgetComponent->SetDrawSize(FVector2D(120.0f, 14.0f));



}

// Called when the game starts or when spawned
void AChestMonsterMoveset::BeginPlay()
{
	Super::BeginPlay(); // Get a reference to the player character when the game starts
	PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0); // Get a reference to the player character when the game starts

	//connects floating bar to hp component so component updates when enemy takes damage
	HealthBarWidgetComponent->InitWidget();
	HealthComponent->SetHealthBarWidget(HealthBarWidgetComponent->GetUserWidgetObject());

	//run handledeath when hp component reaches 0
	HealthComponent->OnDeath.AddDynamic(this, &AChestMonsterMoveset::HandleDeath);
	
}
// Called every frame
void AChestMonsterMoveset::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime); // Call the parent class's Tick function to ensure that any functionality defined in the parent class is executed
	CheckForPlayer(); // Check if the player is within detection range every frame

}
//working on animation functionality for enemy
void AChestMonsterMoveset::CheckForPlayer()
{
	AAIController* AIController = Cast<AAIController>(GetController()); // Get the AI controller for this enemy character
	if(AIController == nullptr)
	{
		return;
	}
	//dead enemy never moves again
	if(enemyIsCooked)
	{
		AIController->StopMovement();
		return;
	}

	//stand still until attack anim finshes
	if (enemyIsAttackingNow)
	{
		return;
	}
	//find player if player character was destroyed/respawned
	if (!IsValid(PlayerCharacter)) // Check if the PlayerCharacter reference is valid
	{
		PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0); // If not, try to get a valid reference to the player character
		if (!IsValid(PlayerCharacter))
		{
			return;
		}
	
	}
	float Distance = GetDistanceTo(PlayerCharacter); // Calculate the distance between the enemy and the player character

	//enemy starts chasing
	if (!enemyIsChasing)
	{
		if(Distance > DetectionRange)
		{
			return;
		}
		enemyIsChasing = true;
	}

	//close enough to attack then stop, face the player and attack
	if (Distance <= AttackRange)
	{
		AIController->StopMovement();
		FacePlayer();
		TryAttack();
		return;
	}

	// once chasing the enemy never gives up.
	if (AIController->GetMoveStatus() != EPathFollowingStatus::Moving)
	{
		EPathFollowingRequestResult::Type MoveResult = AIController->MoveToActor(PlayerCharacter, StopDistance); // Move the enemy towards the player character, stopping at StopDistance

		//attack player even if distance is slightly more than attack range. trying this to fix issue of enemy not attacking 
		if(MoveResult == EPathFollowingRequestResult::AlreadyAtGoal)
		{
			//AIController->StopMovement();
			FacePlayer();
			TryAttack();
		}

		//AIController->MoveToActor(PlayerCharacter, StopDistance); // this didn't work so i'll try new idea
	}



	/* AAIController* AIController = Cast<AAIController>(GetController()); // Get the AI controller for this enemy character
	if (AIController == nullptr)
	{
		return;
	}

	
	
	//if enemy enters detection range then enemy chases player
	if (Distance <= DetectionRange)
	{
		if (!enemyIsChasing || AIController->GetMoveStatus() == EPathFollowingStatus::Idle)
		{

			AIController->MoveToActor(PlayerCharacter, StopDistance);
			enemyIsChasing = true; // Set the chasing flag to true
		}
	}
	else if (Distance > DetectionRange && enemyIsChasing)
	{
		AIController->StopMovement(); // Stop the enemy's movement if the player is out of detection range
		enemyIsChasing = false; // Set the chasing flag to false
	} */
}

void AChestMonsterMoveset::TryAttack()
{
	float CurrentTime = GetWorld()->GetTimeSeconds();
	if(CurrentTime - LastAttackTime < AttackCooldownTime)
	{
		return; // Still in cooldown, cannot attack yet
	}
	LastAttackTime = CurrentTime; // Update the last attack time to the current time
	 
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if(AnimInstance == nullptr || AttackMontage == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s can't attack: Anim class or attack montage not currently set in the blueprint.try editing blueprint if error"), *GetName());
		if(GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, FString::Printf(TEXT("%s: this means montage or anim class is missing"), *GetName())); //debug message
		}
		return; // Cannot play attack animation if AnimInstance or AttackMontage is null
	}

	float MontageLength = AnimInstance->Montage_Play(AttackMontage);
	if (MontageLength <= 0.0f)
	{
		return;
	}

	enemyIsAttackingNow = true; // Set the attacking flag to true
	//debug message
	if (GEngine)GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("%s attacks (%.0f long"), *GetName(), MontageLength));


	//lets the enemy move again when the animation ends
	FOnMontageEnded EndDelegate;
	EndDelegate.BindUObject(this, &AChestMonsterMoveset::OnAttackAnimationFinished);
	AnimInstance->Montage_SetEndDelegate(EndDelegate, AttackMontage);

	//applys damage through animation
	GetWorldTimerManager().SetTimer(AttackCooldownTimerHandle, this, &AChestMonsterMoveset::DealDamageToPlayer, attackDamageDelay, false);
}

void AChestMonsterMoveset::DealDamageToPlayer()
{
	if(enemyIsCooked|| !IsValid(PlayerCharacter))
	{
		return; // Don't deal damage if the enemy is dead or the player character reference is invalid
	}

	//only hit if player is still close. a buffer that hits player even if they step back a small amount
	if (GetDistanceTo(PlayerCharacter) <= AttackRange + 50.0f)
	{
		UGameplayStatics::ApplyDamage(PlayerCharacter, attackDamage, GetController(), this, nullptr);
	}
}

void AChestMonsterMoveset::OnAttackAnimationFinished(UAnimMontage* Montage, bool bInterrupted)
{
	enemyIsAttackingNow = false; // Reset the attacking flag when the attack animation finishes
}

void AChestMonsterMoveset::FacePlayer()
{
	FVector ToPlayer = PlayerCharacter->GetActorLocation() - GetActorLocation();
	SetActorRotation(FRotator(0.0f, ToPlayer.Rotation().Yaw, 0.0f));// Rotate the enemy to face the player character without tilting
}

void AChestMonsterMoveset::HandleDeath(AActor* Killer)
{
	if (enemyIsCooked)
	{
		return;//already cooked
	}
	enemyIsCooked = true; //stops all chasing and attacking when this is true.
	if (Killer)
	{
		if (UPlayerStatsComponent* Stats = Killer->FindComponentByClass<UPlayerStatsComponent>())
		{
			Stats->AddKill(XPReward);
		}
	}
	enemyIsAttackingNow = false;

	//cancel bite animation
	GetWorldTimerManager().ClearTimer(AttackCooldownTimerHandle);

	//stop movement
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
	}
	GetCharacterMovement()->DisableMovement();

	//allows player to walk through the body no collision
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	//hide floating hp bar
	HealthBarWidgetComponent->SetVisibility(false);

	//play the death animation one time. holds frame does not loop
	if (DeathAnimation)
	{
		GetMesh()->PlayAnimation(DeathAnimation, false);
	}

	//remove the enemy from the level after a small delay
	SetLifeSpan(DeathDisappearDelay);
}


// Called to bind functionality to input
void AChestMonsterMoveset::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

