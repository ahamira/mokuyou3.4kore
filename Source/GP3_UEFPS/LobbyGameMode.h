// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GP3_UEFPSGameMode.h"
#include "LobbyGameMode.generated.h"

/**
 * 
 */
UCLASS()
class GP3_UEFPS_API ALobbyGameMode : public AGP3_UEFPSGameMode
{
	GENERATED_BODY()

	virtual FString InitNewPlayer(APlayerController* NewPlayer, const FUniqueNetIdRepl& UniqueId,
		const FString& Options, const FString& Portal) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;
};
void ALobbyGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (!HasAuthority()) return; // サーバのみ

    // URLオプションを読む（HostSession=1 なら起動直後にセッション作成）
    const FString HostSessionOpt = UGameplayStatics::ParseOption(
        GetWorld()->GetAuthGameMode()->OptionsString,
        TEXT("HostSession")
    );

    const bool bShouldHost = (HostSessionOpt == TEXT("1") || HostSessionOpt.Equals(TEXT("true"), ESearchCase::IgnoreCase));

    if (bShouldHost)
    {
        UE_LOG(LogTemp, Log, TEXT("HostSession option detected. Starting CreateSession flow..."));
        if (auto* Sub = GetGameInstance()->GetSubsystem<USessionSubsystem>())
        {
            Sub->StartSession();
        }
    }
}
