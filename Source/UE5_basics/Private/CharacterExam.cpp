// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterExam.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "StaminaComponent.h"



// Sets default values
ACharacterExam::ACharacterExam()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false;
	
	
	StaminaComponent = CreateDefaultSubobject<UStaminaComponent>(TEXT("StaminaComponent"));
	
	IsSprinting = false;
	_timer = 0.0f;
	CurrentSpeed = BaseSpeed;
	
	GetCharacterMovement()->MaxWalkSpeed = CurrentSpeed;
}

// Called when the game starts or when spawned
void ACharacterExam::BeginPlay()
{
	Super::BeginPlay();
	
	StaminaComponent->onStaminaZero.AddDynamic(this , &ACharacterExam::Stun);
	StaminaComponent->onStaminaMax.AddDynamic(this , &ACharacterExam::StunEnd);
	
}

// Called every frame
void ACharacterExam::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	_timer += DeltaTime;
	if (IsStunned || !IsSprinting)
	{
		if (_timer > GainStaminaTick)
		{
			StaminaComponent->ChangeStamina(FMath::Abs(GainedStaminaOverTime));
			_timer = 0.0f;
		}
	}	
	else if	(IsSprinting)
	{
		if (_timer > LoseStaminaTick)
		{
			StaminaComponent->ChangeStamina(-FMath::Abs(LostStaminaOverTime));
			_timer = 0.0f;
		}
	}
}


void ACharacterExam::Stun()
{
	if (IsStunned) return;
	
	IsStunned = true;
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, "Stunnato!!");
	_timer = 0.f;
}

void ACharacterExam::StunEnd()
{
	if (!IsStunned) return;
	IsStunned = false;
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, "Fine Stun!!");
}


void ACharacterExam::GainStamina()
{
	StaminaComponent->ChangeStamina(FMath::Abs(GainedStaminaOverTime));
}

void ACharacterExam::LoseStamina()
{
	StaminaComponent->ChangeStamina(-FMath::Abs(LostStaminaOverTime));

}
#pragma region Movement


void ACharacterExam::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACharacterExam::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ACharacterExam::Look);
		
		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACharacterExam::Look);
		
		// Sprint
		EnhancedInputComponent->BindAction(SprintStartAction, ETriggerEvent::Triggered, this, &ACharacterExam::DoSprint);
		EnhancedInputComponent->BindAction(SprintEndAction, ETriggerEvent::Triggered, this, &ACharacterExam::DoSprintEnd);
	}
}

void ACharacterExam::Move(const FInputActionValue& Value)
{
	if (IsStunned) return;
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void ACharacterExam::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ACharacterExam::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void ACharacterExam::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ACharacterExam::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void ACharacterExam::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}


void ACharacterExam::DoSprint()
{
	IsSprinting = true;
	CurrentSpeed = SprintSpeed;
	_timer = 0.f;
	GetCharacterMovement()->MaxWalkSpeed = CurrentSpeed;
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green, "Inizio Sprint!");

}


void ACharacterExam::DoSprintEnd()
{
	IsSprinting = false;
	CurrentSpeed = BaseSpeed;
	_timer = 0.f;
	GetCharacterMovement()->MaxWalkSpeed = CurrentSpeed;
	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, "Fine Sprint!");
}


void ACharacterExam::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (!DefaultMappingContext)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, "DefaultMappingContext e' NULL!");
		return;
	}

	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
			GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green, "IMC aggiunto");
		}
	}
}
#pragma endregion
