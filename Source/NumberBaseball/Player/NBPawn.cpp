// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/NBPawn.h"

#include "NumberBaseball.h"

// Sets default values
ANBPawn::ANBPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ANBPawn::BeginPlay()
{
	Super::BeginPlay();
	FString NetRoleString = NBFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("NBPawn::BeginPlay() %s [%s]"), *NBFunctionLibrary::GetNetModeString(this), *NetRoleString);
	NBFunctionLibrary::MyPrintString(this, CombinedString, 10.0f);
}

void ANBPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	FString NetRoleString = NBFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("NBPawn::PossessedBy() %s [%s]"), *NBFunctionLibrary::GetNetModeString(this), *NetRoleString);
	NBFunctionLibrary::MyPrintString(this, CombinedString, 10.0f);
}

// Called every frame
void ANBPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ANBPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

