// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicPlayer.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ABasicPlayer::ABasicPlayer()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	GetMesh()->SetRelativeLocationAndRotation(
		FVector(0, 0, -GetCapsuleComponent()->GetScaledCapsuleHalfHeight()),
		FRotator(0, -90.f, 0)
	);

}

// Called when the game starts or when spawned
void ABasicPlayer::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABasicPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
//에셋과 코드를 이어주는 역할
void ABasicPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	//입력 신호 연결
	UEnhancedInputComponent* UIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (UIC)
	{
		UIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ABasicPlayer::Move);
		UIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ABasicPlayer::Look);

		UIC->BindAction(IA_Jump, ETriggerEvent::Triggered, this, &ABasicPlayer::Jump);
		UIC->BindAction(IA_Jump, ETriggerEvent::Completed, this, &ABasicPlayer::Jump);
		UIC->BindAction(IA_Jump, ETriggerEvent::Canceled, this, &ABasicPlayer::Jump);

	}
}
//move랑 look함수가 없으면? 안움직임.
//이유: 언리얼 엔진은 사용자가 키를 눌렀다는 신호(IA_Move)는 받지만, 그 신호를 받았을 때 
//"어떤 물리적인 힘을 줄지" 적힌 지시서(Move 함수)가 없기 때문입니다.

void ABasicPlayer::Move(const FInputActionValue& Value)
{
	FVector2D Direction = Value.Get<FVector2D>(); //W/S->X, A/D->Y

	//카메라 방향으로 바닥을 기준으로 움직이게 설정
	//폰 회전이나 스프링암 회전은 컨트롤러 회전에 따른 정의 따라 회전함.

	//컨트롤러가 현재 어디를 보는지 가져옴
	FRotator CameraRotation = GetControlRotation();

	//바닥에서만 움직여야하므로 고개 숙임/ 기울기 pitch, roll은 0으로 설정. 
	FRotator CameraRotationInFloor = FRotator(0, CameraRotation.Yaw, 0);

	//회전값으로부터 앞과 오른쪽 벡터를 추출
	FVector CameraForwardInFloor = UKismetMathLibrary::GetForwardVector(CameraRotationInFloor);
	FVector CameraRightInFloor = UKismetMathLibrary::GetRightVector(CameraRotationInFloor);

	//입력값만큼 이동(X는 앞뒤, Y는 좌우
	//앞이랑 오른쪽만 알면 나머지 방향은  -를 통해 구할 수 있음 -> 기저 벡터 개념
	AddMovementInput(CameraForwardInFloor * Direction.X);

	AddMovementInput(CameraRightInFloor, Direction.Y); //




}
//카메라 시점 돌리는 로직
void ABasicPlayer::Look(const FInputActionValue& Value)
{
	FVector2D RotationDirection = Value.Get<FVector2D>();

	AddControllerPitchInput(RotationDirection.Y * -1.f);
	AddControllerYawInput(RotationDirection.X);
}
