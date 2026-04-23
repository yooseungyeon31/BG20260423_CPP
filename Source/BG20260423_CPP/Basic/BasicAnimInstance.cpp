// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicAnimInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UBasicAnimInstance::NativeInitializeAnimation()
{
}
//프레임마다 실행되는 것. 
void UBasicAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{

	Super::NativeUpdateAnimation(DeltaSeconds);

	//애니메이션의 주인을 찾아서 캐릭터 타입으로 변환하는 과정
	ACharacter* Player = Cast<ACharacter>(TryGetPawnOwner());

	//플레이어가 널이냐 라고 물어보는것

	//check(Player); 
	// 플레이어가 없으면 즉시 종료 시킴
	//ensure(Player);
	//플레이어가 없으면 로그에 빨간 에러 띄움. 게임은 멈추지 않음


	//안전장치-> 만약 플레이어가 있다면,
	if (Player)
	{
		//플레이어가 현재 이동하는 속도에서 평면상의 길이만 추출한다. 얼마나 빨리 뛰는가를 speed에 넣는다. 이 값이 커지면
		//run 이 재생
		Speed = Player->GetCharacterMovement()->Velocity.Size2D();

		//캐릭터가 바라보는 방향과 실제로 움직이는 방향 사이의 각도를 계산. 
		//-> 섞어주기
		Direction = UKismetAnimationLibrary::CalculateDirection(Player->GetCharacterMovement()->Velocity, Player->GetActorRotation());
		
	}
}

void UBasicAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
}
