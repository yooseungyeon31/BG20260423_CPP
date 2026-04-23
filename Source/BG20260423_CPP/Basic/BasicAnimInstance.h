// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "BasicAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class BG20260423_CPP_API UBasicAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	//인스턴스가 처음 생성될 때 딱 한번 실행
	virtual void NativeInitializeAnimation() override;
	//블루프린트의 업데이트 애니메이션이랑 같음. 매 프레임 실행
	virtual void NativeUpdateAnimation(float DeltaSecondes) override;
	//스레드 안전 업데이트 함수. 복잡한 계산은 가급적 여기서 처리
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

	//변수들을 언리얼엔진에 넣어주기
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
	float Speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Data")
	float Direction;
	
};
