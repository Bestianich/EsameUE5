// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FStaminaDelegate);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UE5_BASICS_API UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UStaminaComponent();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina")
	int MaxStamina = 100;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina")
	int CurrentStamina;
	
	FStaminaDelegate onStaminaZero;
	FStaminaDelegate onStaminaMax;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable , Category="Stamina")
	virtual void ChangeStamina(int Stamina);
	
	
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	virtual void OnStaminaZero();
};
