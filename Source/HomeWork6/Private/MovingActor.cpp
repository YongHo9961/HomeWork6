// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingActor.h"

// Sets default values
AMovingActor::AMovingActor()
{

	SceneRoot = CreateDefaultSubobject<	USceneComponent>(TEXT("SceneRoot"));	// SceneRoot 를 루트 컴포넌트로 설정
	SetRootComponent(SceneRoot);
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));	// SceneRoot 에 스태틱매시 컴포넌트 부착
	StaticMeshComp->SetupAttachment(SceneRoot);
	
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset (TEXT("/Game/Low_Poly_Sci-Fi_Corridor/Models/Constructions/SM_Ceiling_06_B.SM_Ceiling_06_B"));
	if (MeshAsset.Succeeded())		// MeshAsset 에 경로가 제대로 갔다면 스태틱매시에 해당 매시 적용
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset1(TEXT("/Game/Low_Poly_Sci-Fi_Corridor/Materials/MI_Glass.MI_Glass"));
	if (MaterialAsset1.Succeeded())		// MaterialAsset1 에 경로가 제대로 갔다면 메테리얼에 해당 메테리얼 적용
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset1.Object);
	}
	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset2(TEXT("/Game/Low_Poly_Sci-Fi_Corridor/Materials/MI_Atlas.MI_Atlas"));
	if (MaterialAsset2.Succeeded())		// MaterialAsset2 에 경로가 제대로 갔다면 메테리얼에 해당 메테리얼 적용
	{
		StaticMeshComp->SetMaterial(1, MaterialAsset2.Object);
	}

	PrimaryActorTick.bCanEverTick = true;
	MoveSpeed = 100.0f;
	MaxRange = 300;
}

// Called when the game starts or when spawned
void AMovingActor::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
	
}

// Called every frame
void AMovingActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector NewLocation = GetActorLocation();
	
	NewLocation.Y += MoveSpeed * DeltaTime;
	if (NewLocation.Y >= StartLocation.Y + MaxRange || NewLocation.Y <= StartLocation.Y - MaxRange)
	{
		MoveSpeed *= -1.0f;
	}
	SetActorLocation(NewLocation);

	
}

