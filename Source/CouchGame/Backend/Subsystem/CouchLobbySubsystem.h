// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CheckpointManagerSubsystem.h"
#include "Backend/CouchDevSettings.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CouchLobbySubsystem.generated.h"

class UCouchGameFlowSubsystem;
// Player Info for the entire game, if you need to stock info about a player that needs to stay in every level, it is done here
USTRUCT(BlueprintType)
struct COUCHGAME_API FCouchPlayerInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Couch|Player")
	int32 CouchPlayerIndex = INDEX_NONE;

	UPROPERTY(BlueprintReadOnly, Category = "Couch|Player")
	ECouchInputScheme Scheme = ECouchInputScheme::KeyboardA;

	UPROPERTY(BlueprintReadOnly, Category = "Couch|Player")
	FCouchInputSchemeMapping SchemeMapping;

	UPROPERTY(BlueprintReadOnly, Category = "Couch|Player")
	FKey TriggerKey;

	UPROPERTY(BlueprintReadOnly, Category = "Couch|Player")
	int32 DeviceId = INDEX_NONE;
	
	UPROPERTY(BlueprintReadOnly, Category = "Couch|Player")
	TObjectPtr<UCouchPlayerAvatarData> Avatar = nullptr;
};


DECLARE_DYNAMIC_MULTICAST_DELEGATE_SixParams(FOnCouchPlayerJoined,
	int32, CouchPlayerIndex,
	ECouchInputScheme, Scheme,
	FCouchInputSchemeMapping, SchemeMapping,
	FKey, TriggerKey,
	int32, DeviceId,
	UCouchPlayerAvatarData*, Avatar
	);


/**
 * 
 */
UCLASS()
class COUCHGAME_API UCouchLobbySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
private:
	static constexpr int32 MaximumCouchPlayers = 2;

	TSet<int32> ClaimedPlayerIndices;
	TSet<ECouchInputScheme> ClaimedKeyboardSchemes;
	bool bJoiningOpen = false;
	
	void ClaimPlayerIndex(int32 CouchPlayerIndex, ECouchInputScheme Scheme, const FKey& Key, int32 DeviceId, bool bCreateLocalPlayer);
	int32 FindFreeCouchPlayerIndex() const;
	bool TryClaimInputSource(ECouchInputScheme Scheme, const FKey& Key, int32 DeviceId, int32& OutCouchPlayerIndex);
	
	void ApplyInputMappingForPlayerIndex(int32 CouchPlayerIndex, ULocalPlayer* LocalPlayer);
	
	void TryGetGameFlowSubsystem();

	UPROPERTY(Transient)
	TMap<int32, TWeakObjectPtr<ULocalPlayer>> PlayerIndexLocalPlayers;

	TMap<int32, int32> GamepadDeviceToPlayerIndex;
	
	UPROPERTY(Transient)
	UCheckpointManagerSubsystem* CheckpointManagerSubsystem;
	
	UPROPERTY(Transient)
	UCouchGameFlowSubsystem* GameFlowSubsystem;
	
protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
public:
	bool NotifyKeyboardSchemeInput(ECouchInputScheme Scheme, const FKey& Key, FInputDeviceId Device);
	
	APlayerController* GetPlayerControllerForScheme(ECouchInputScheme Scheme) const;
	
	bool ClaimNextUnassignedLocalPlayer(ULocalPlayer* LocalPlayer, int32& OutCouchPlayerIndex);
	APlayerController* GetPlayerControllerForPlayerIndex(int32 CouchPlayerIndex) const;


	UFUNCTION(BlueprintCallable, Category = "Couch|Lobby")
	void OpenJoining();

	UFUNCTION(BlueprintCallable, Category = "Couch|Lobby")
	void CloseJoining();

	UFUNCTION(BlueprintPure, Category = "Couch|Lobby")
	bool IsJoiningOpen() const;

	UFUNCTION(BlueprintPure, Category = "Couch|Lobby")
	bool IsPlayerIndexClaimed(int32 CouchPlayerIndex) const;

	UFUNCTION(BlueprintPure, Category = "Couch|Lobby")
	int32 GetJoinedPlayerCount() const;
	
	UPROPERTY()
	TMap<int32, FCouchPlayerInfo> JoinedPlayers;

	UPROPERTY(BlueprintAssignable, Category = "Couch|Lobby")
	FOnCouchPlayerJoined OnCouchPlayerJoined;
	
	UFUNCTION(BlueprintCallable, Category = "Couch|Lobby")
	void ResetJoins();
	
	bool NotifyGamepadInput(const FKey& Key, FInputDeviceId Device);
	APlayerController* GetPlayerControllerForGamepadDevice(int32 DeviceId) const;
	UCouchPlayerAvatarData* GetAvatarForPlayerIndex(int32 CouchPlayerIndex) const;
	
	bool AskToRespawnPlayer(AGameModeBase* CurrentGameMode, APlayerController* PlayerController, int PlayerId);
	
#if WITH_EDITOR
	bool EnsurePIEPlayers();
#endif
};
