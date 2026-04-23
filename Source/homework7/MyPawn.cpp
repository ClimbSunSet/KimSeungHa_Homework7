// MyPawn.cpp


#include "MyPawn.h"

#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "GameFramework/PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

// Sets default values
AMyPawn::AMyPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 캡슐 컴포넌트 생성.
	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));

	RootComponent = CapsuleComp;
	CapsuleComp->SetSimulatePhysics(false);
	CapsuleComp->SetCapsuleSize(100.0f, 100.0f);

	// 스켈레탈 컴포넌트 생성.
	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));

	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	SkeletalMeshComp->SetSimulatePhysics(false);
	SkeletalMeshComp->SetRelativeLocation(FVector(0.f, 0.f, -100.f));
	SkeletalMeshComp->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

	// 스프링 암 생성.
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));

	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.f;
	SpringArmComp->bUsePawnControlRotation = false;

	// 카메라 컴포넌트 생성.
	CamaraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camara"));

	CamaraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CamaraComp->bUsePawnControlRotation = false;
}

// Called when the game starts or when spawned
void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 1. EnhancedInputComponent 캐스팅.
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// 2. IMC 등록.
		APlayerController* PlayerController = Cast<APlayerController>(GetController());

		if (PlayerController)
		{
			if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
			{
				if (UEnhancedInputLocalPlayerSubsystem* subsystem = LocalPlayer->
					GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
				{
					if (InputMappingContext)
					{
						subsystem->AddMappingContext(InputMappingContext, 0);
					}
				}
			}
		}

		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyPawn::Move);
		}

		if (LookAction)
		{
			EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyPawn::Look);
		}
	}
}

void AMyPawn::Move(const FInputActionValue& value)
{
	FVector2D MoveInput = value.Get<FVector2D>();

	FVector Forward(1, 0, 0);
	Forward.Z = 0;
	Forward = Forward.GetSafeNormal();
	Forward *= MoveInput.X * MoveSpeed * GetWorld()->GetDeltaSeconds();

	FVector Right = GetActorRightVector();
	Right.Z = 0;
	Right = Right.GetSafeNormal();
	Right *= MoveInput.Y * MoveSpeed * GetWorld()->GetDeltaSeconds();

	AddActorLocalOffset(Forward + Right, false);
}

void AMyPawn::Look(const FInputActionValue& value)
{
	FVector2D LookInput = value.Get<FVector2D>();

	FRotator CurrentRot = SpringArmComp->GetRelativeRotation();
	CurrentRot.Pitch += LookInput.Y * LookSpeed * GetWorld()->GetDeltaSeconds();
	SpringArmComp->SetRelativeRotation(CurrentRot);
	
	FRotator Yaw(0, LookInput.X * LookSpeed * GetWorld()->GetDeltaSeconds(), 0);

	AddActorLocalRotation(Yaw, false);
}

