// Fill out your copyright notice in the Description page of Project Settings.


#include "StaminaComponent.h"

// Sets default values for this component's properties
UStaminaComponent::UStaminaComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	CurrentStamina = MaxStamina;
	// ...
}


// Called when the game starts
void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}


void UStaminaComponent::ChangeStamina(int Stamina)
{
	CurrentStamina += Stamina;
	
	if (CurrentStamina > MaxStamina)
	{
		CurrentStamina = MaxStamina;
		onStaminaMax.Broadcast();
	}
	else if (CurrentStamina <= 0)
	{
		CurrentStamina = 0;
		OnStaminaZero();
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, "Current Stamina: " + FString::FromInt(CurrentStamina));

}


void UStaminaComponent::OnStaminaZero()
{
	onStaminaZero.Broadcast();
}
