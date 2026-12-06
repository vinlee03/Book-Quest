// Fill out your copyright notice in the Description page of Project Settings.


#include "MeleeAttackComponent.h"
#include "HealthComponent.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"


// Sets default values for this component's properties
UMeleeAttackComponent::UMeleeAttackComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false; //only does work when the player swings

	// ...
}

void UMeleeAttackComponent::DoMeleeHit()
{
	AActor* OwnerActor = GetOwner();
	if (OwnerActor == nullptr)
	{
		return;
	}

	//the hit area is a sphere in front of player character
	FVector HitCenter = OwnerActor->GetActorLocation() + OwnerActor->GetActorForwardVector() * (AttackReach * 0.5f);

	//only look for characters and never hit self
	TArray<TEnumAsByte<EObjectTypeQuery>>ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	TArray<AActor*>IgnoreActors;
	IgnoreActors.Add(OwnerActor);

	TArray<AActor*> HitActors;
	UKismetSystemLibrary::SphereOverlapActors(this, HitCenter, AttackRadius, ObjectTypes, AActor::StaticClass(), IgnoreActors, HitActors);

	if (bShowDebugSphere)
	{
		DrawDebugSphere(GetWorld(), HitCenter, AttackRadius, 12, FColor::Red, false, 1.0f);

	}

	APawn* OwnerPawn = Cast<APawn>(OwnerActor);
	AController* OwnerController = OwnerPawn ? OwnerPawn->GetController() : nullptr;

	for (AActor* HitActor : HitActors)
	{
		//only damage things that have health
		if (HitActor && HitActor->FindComponentByClass<UHealthComponent>())
		{
			UGameplayStatics::ApplyDamage(HitActor, AttackDamage, OwnerController, OwnerActor, nullptr);
		}
	}
}

/*
// Called when the game starts
void UMeleeAttackComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UMeleeAttackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
*/
