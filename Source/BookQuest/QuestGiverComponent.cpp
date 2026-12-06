// Fill out your copyright notice in the Description page of Project Settings.


#include "QuestGiverComponent.h"
#include "PlayerStatsComponent.h"
#include "Components/TextRenderComponent.h"
#include "GameFramework/Character.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Sets default values for this component's properties
UQuestGiverComponent::UQuestGiverComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UQuestGiverComponent::BeginPlay()
{
	Super::BeginPlay();

	//floating text above npc
	NPCText = CreateTextAbove(GetOwner());
	if (NPCText)
	{
		//hides the text until the player walks up
		NPCText->SetVisibility(false);
	}

	// ...
	
}


// Called every frame
void UQuestGiverComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	//parent tick needed for proper function in unreal
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);


	//only runs until player stats are identified. might need to refactor this code later because it' a bit too long and some parts waste resources
	if (!PlayerStats)
	{
		//get player character
		ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0);
		//if player exists then following logic runs *i think it's a good idea to refactor this logic**
		if (Player)
		{
			//find the playerstatscomponent on the player
			PlayerStats = Player->FindComponentByClass<UPlayerStatsComponent>();

		}

		//if player not ready then try again next fram
		if (!PlayerStats)
		{
			return;
		}

		//handlenemykilled runs every kill. keeps update tracker accurate
		PlayerStats->OnEnemyKilled.AddUniqueDynamic(this, &UQuestGiverComponent::HandleEnemyKilled);
	}

	//tru if npc is within player talk range

	bool playerNear = GetOwner()->GetDistanceTo(PlayerStats->GetOwner()) <= TalkRange;
	//if player close then start quest
	if (playerNear && !PlayerStats->bookQuestAccepted)
	{
		AcceptQuest();
	}

	//if npc text exists then enable logic for text manip

	if (NPCText)
	{
		//only visible when near player
		NPCText->SetVisibility(playerNear);
		//helps improve visibility of the npc text
		if (playerNear)
		{
			RefreshNPCText();
			FaceCamera(NPCText);
		}

	}

	//keeps message facing camera
	if (PlayerText && PlayerText->IsVisible())
	{
		FaceCamera(PlayerText);
	}
}

	void UQuestGiverComponent::AcceptQuest()
	{
		//quest start
		PlayerStats->bookQuestAccepted = true;
		//track kill count
		PlayerStats->QuestStartKills = PlayerStats->EnemiesDefeated;
	}

	void UQuestGiverComponent::HandleEnemyKilled(int32 TotalEnemiesDefeated)
	{
		//only track if player starts quest
		if (!PlayerStats || !PlayerStats->bookQuestAccepted || PlayerStats->bookQuestComplete)
		{
			return;
		}

		//if tracks when quest is completed
		if (GetKillProgress() >= KillsRequired)
		{
			CompleteQuest();
		}
		else
		{
			ShowPlayerText(FString::Printf(TEXT("Monsters defeated: %d / %d"), GetKillProgress(), KillsRequired), FColor::White, 2.0f);
		}

	}

	void UQuestGiverComponent::CompleteQuest()
	{
		//marks quest completion so quest reward only given once
		PlayerStats->bookQuestComplete = true;
		PlayerStats->AddLevels(LevelReward);
		//shows green text saying quest complete
		ShowPlayerText(FString::Printf(TEXT("Quest Complete! <br>+%d Levels"), LevelReward), FColor::Green, 4.0f);

	}

	int32 UQuestGiverComponent::GetKillProgress() const
	{
		//no player stat = no progress. this portion i want to refactor i didn't make this efficient enough
		if(!PlayerStats)
		{
			return 0;
		}

		//prevents quest display from going above 15/15
		return FMath::Min(PlayerStats->EnemiesDefeated - PlayerStats->QuestStartKills, KillsRequired);
	}

	void UQuestGiverComponent::RefreshNPCText()
	{
		//message above npc
		FString Message;
		//after quest is complete the npc thanks player
		if (PlayerStats->bookQuestComplete)
		{
			Message = TEXT("Thanks friend I appreciate it!");
		}
		else
		{
			Message = FString::Printf(TEXT("Hello my friend.<br> Please slap up %d monsters for me <br> and I will give you a cool reward bro<br>(%d/ %d)"), KillsRequired, GetKillProgress(), KillsRequired);
		}
		//needed to convert ftext to fstring
		NPCText->SetText(FText::FromString(Message));
	}
	void UQuestGiverComponent::ShowPlayerText(const FString& Message, FColor Color, float Duration)
	{
		if (!PlayerText)
		{
			PlayerText = CreateTextAbove(PlayerStats->GetOwner());
		}

		//if creation failed then show nothing
		if (!PlayerText)
		{
			return;
		}

		//text color and display set up
		PlayerText->SetText(FText::FromString(Message));
		PlayerText->SetTextRenderColor(Color);
		PlayerText->SetVisibility(true);
		FaceCamera(PlayerText);

		//hide the text after duration so it's not constantly hovering
		GetWorld()->GetTimerManager().SetTimer(PlayerTextTimer, this, &UQuestGiverComponent::HidePlayerText, Duration, false);

		
	}

	void UQuestGiverComponent::HidePlayerText()
	{
		//Hide players text
		if (PlayerText)
		{
			PlayerText->SetVisibility(false);
		}
	}

	void UQuestGiverComponent::FaceCamera(UTextRenderComponent* Text)
	{
		//make sure text faces camera
		APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);

		//safety buffer might need to remove this
		if (!Camera || !Text)
		{
			return;
		}

		//makes text augment to face cam
		FVector ToCamera = Camera->GetCameraLocation() - Text->GetComponentLocation();
		//turn text towards camera
		Text->SetWorldRotation(FRotator(0.0f, ToCamera.Rotation().Yaw, 0.0f));
	}

	UTextRenderComponent* UQuestGiverComponent::CreateTextAbove(AActor* Target)
	{
		//only attach text to valid actor components
		if (!Target || !Target->GetRootComponent())
		{
			return nullptr;
		}

		//text component owned by target actor
		UTextRenderComponent* Text = NewObject<UTextRenderComponent>(Target);
		//register with world so appears and updates properly
		Text->RegisterComponent();
		//Attach it to actor so it moves with them
		Text->AttachToComponent(Target->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		//placeabove actor properly

		Text->SetRelativeLocation(FVector(0.0f, 0.0f, TextHeight));
		//postion horizontally above actor
		Text->SetHorizontalAlignment(EHTA_Center);
		//formats bottom of text to render smoothly
		Text->SetVerticalAlignment(EVRTA_TextBottom);
		//Size of letters
		Text->SetWorldSize(18.0f);
		//text color
		Text->SetTextRenderColor(FColor::Yellow);
		//text has no collision otherwise it breaks things in the game
		Text->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Text;
	}



