// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include <CesiumRuntime/Public/CesiumIonRasterOverlay.h>
#include <CesiumRuntime/Public/CesiumTileMapServiceRasterOverlay.h>
#include "Custom_BPFL.generated.h"

/**
 * 
 */
UCLASS()
class GRILLSIMBRIDGEEXAMPLE_API UCustom_BPFL : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	/** Get Custom Config Var! These are stored in Saved/Config/Windows/Game.ini */
	UFUNCTION(BlueprintPure)
	static FString GetCustomConfigVar_String(FString SectionName, FString VariableName, bool& IsValid);

	UFUNCTION(BlueprintCallable)
	static void SetTmsUrl(UCesiumTileMapServiceRasterOverlay* TmsServer, FString NewUrl);

	UFUNCTION(BlueprintCallable)
	static void SetRasterOverlayData(UCesiumIonRasterOverlay* IonRasterOverlay, FString NewIonAccessToken, int NewIonAssetId);

	/**
	* Returns true if a regex match was found in the given String.
	*/
	UFUNCTION(BlueprintPure, Meta = (DisplayName = "Regex Match"))
	static bool RegexMatch(const FString& String, const FString& Pattern);

	/**
	* Returns true if A is less than B (A < B)
	*/
	UFUNCTION(BlueprintPure, Meta = (DisplayName = "String < String", CompactNodeTitle = "<"))
	static bool LessStringString(const FString& A, const FString& B);
};
