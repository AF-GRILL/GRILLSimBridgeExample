// Fill out your copyright notice in the Description page of Project Settings.


#include "Custom_BPFL.h"
#include "Internationalization/Regex.h"

FString UCustom_BPFL::GetCustomConfigVar_String(FString SectionName, FString VariableName, bool& IsValid)
{
	//Taken from Rama's Victory Plugin
	if (!GConfig) return "";
	//~~~~~~~~~~~

	FString Value;
	IsValid = GConfig->GetString(
		*SectionName,
		*VariableName,
		Value,
		GGameIni
	);
	return Value;
}

void UCustom_BPFL::SetTmsUrl(UCesiumTileMapServiceRasterOverlay* TmsServer, FString NewUrl)
{
	TmsServer->Url = NewUrl;
	TmsServer->SetActive(true);
}

void UCustom_BPFL::SetRasterOverlayData(UCesiumIonRasterOverlay* IonRasterOverlay, FString NewIonAccessToken, int NewIonAssetId)
{
	IonRasterOverlay->IonAssetID = NewIonAssetId;
	IonRasterOverlay->IonAccessToken = NewIonAccessToken;
	IonRasterOverlay->SetActive(true);
}

bool UCustom_BPFL::RegexMatch(const FString& String, const FString& Pattern)
{
	FRegexPattern RegexPattern(Pattern);
	FRegexMatcher RegexMatcher(RegexPattern, String);
	return RegexMatcher.FindNext();
}

bool UCustom_BPFL::LessStringString(const FString& A, const FString& B)
{
	return (A < B);
}