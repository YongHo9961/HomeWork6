// Fill out your copyright notice in the Description page of Project Settings.


#include "XMovingActor.h"

// Sets default values
AXMovingActor::AXMovingActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<	USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Low_Poly_Sci-Fi_Corridor/Models/Constructions/SM_Ceiling_01_F.SM_Ceiling_01_F"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("/Game/Low_Poly_Sci-Fi_Corridor/Materials/MI_Atlas.MI_Atlas"));
	if (MaterialAsset.Succeeded())
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object);
	}
	MoveSpeed = 100.0f;
	MaxRange = 300;
}

// Called when the game starts or when spawned
void AXMovingActor::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
}

// Called every frame
void AXMovingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector NewLocation = GetActorLocation();

	NewLocation.X += MoveSpeed * DeltaTime;
	if (NewLocation.X >= StartLocation.X + MaxRange || NewLocation.X <= StartLocation.X - MaxRange)
	{
		MoveSpeed *= -1.0f;
	}
	SetActorLocation(NewLocation);

}

