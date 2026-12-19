// Fill out your copyright notice in the Description page of Project Settings.


#include "ThirdPersonCameraActorComponent.h"

// Sets default values for this component's properties
UThirdPersonCameraActorComponent::UThirdPersonCameraActorComponent()
{
	//this component runs every frame
	PrimaryComponentTick.bCanEverTick = true;

	
}


// Called when the game starts
void UThirdPersonCameraActorComponent::BeginPlay()
{
	Super::BeginPlay();

	
	
}


// Called every frame
void UThirdPersonCameraActorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

