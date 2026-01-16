// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingActor.generated.h"

UCLASS()
class HOMEWORK6_API AMovingActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingActor();

protected:
	
	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "MovingActor|Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "MovingActor|Components")
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "MovingActor|Properties")
	FVector StartLocation;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "MovingActor|Properties")
	float MoveSpeed;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "MovingActor|Properties")
	int MaxRange;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
