
#pragma once

#include "CoreMinimal.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Character.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "CharacterExam.generated.h"


class UStaminaComponent;
class UInputMappingContext;
class UInputAction;
class UEnhancedInputComponent;
UCLASS()
class UE5_BASICS_API ACharacterExam : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterExam();
	
	UPROPERTY(EditAnywhere, Category = "Timeline")
	UCurveFloat* MovementCurve;

	UPROPERTY(EditAnywhere, Category = "Timeline")
	UCurveVector* OffsetCurve;

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	USceneComponent* StartFire;
	
	UPROPERTY(Editanywhere, BlueprintReadWrite, Category = "Movement")
	float BaseSpeed;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintFactor;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	UStaminaComponent* StaminaComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float LoseStaminaTick = 2.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float GainStaminaTick = 2.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	int LostStaminaOverTime = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	int GainedStaminaOverTime = 30;
	
	


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* SprintStartAction;
	
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* SprintEndAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina")
	bool IsSprinting = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina")
	bool IsStunned = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Stamina")
	float CurrentSpeed;
	
	float _timer = .0f;
	
	FTimerHandle LoseStaminaTimer;
	FTimerDelegate OnLoseStaminaTick;
	
	FTimerHandle GainStaminaTimer;
	FTimerDelegate OnGainStaminaTick;
	
	virtual void NotifyControllerChanged() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();
	
	
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoSprint();

	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoSprintEnd();
	
	
	UFUNCTION(BlueprintCallable, Category="Stamina")
	virtual void Stun();
	
	UFUNCTION(BlueprintCallable, Category="Stamina")
	virtual void StunEnd();
	
	UFUNCTION(BlueprintCallable, Category="Stamina")
	virtual void LoseStamina();
	
	UFUNCTION(BlueprintCallable, Category="Stamina")
	virtual void GainStamina();
};
