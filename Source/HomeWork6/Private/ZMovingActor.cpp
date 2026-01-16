// Fill out your copyright notice in the Description page of Project Settings.


#include "ZMovingActor.h"

// Sets default values
AZMovingActor::AZMovingActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<	USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Low_Poly_Sci-Fi_Corridor/Models/Constructions/SM_Ceiling_04_C.SM_Ceiling_04_C"));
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
void AZMovingActor::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
}

// Called every frame
void AZMovingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector NewLocation = GetActorLocation();

	NewLocation.Z += MoveSpeed * DeltaTime;
	if (NewLocation.Z >= StartLocation.Z + MaxRange || NewLocation.Z <= StartLocation.Z - MaxRange)
	{
		MoveSpeed *= -1.0f;
	}
	SetActorLocation(NewLocation);
}

