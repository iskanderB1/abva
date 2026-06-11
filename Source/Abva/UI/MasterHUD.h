

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MasterHUD.generated.h"

/**
 * 
 */

class UMainWeaponUI;
class UMainPlayerUI;
class UMainPauseUI;
class AWeaponBase;

UCLASS()
class ABVA_API AMasterHUD : public AHUD
{
	GENERATED_BODY()
	AMasterHUD();
protected:
    virtual void BeginPlay() override;


	TWeakObjectPtr<UMainWeaponUI> WeaponUI;

	UPROPERTY()
	TObjectPtr<UMainWeaponUI> DefaultWeaponUI;

	UPROPERTY()
	TObjectPtr<UMainPlayerUI> PlayerUI;

	UPROPERTY()
	TObjectPtr<UMainPauseUI> PauseUI;
protected:
 
	UPROPERTY(EditAnywhere)
	TSubclassOf<UMainWeaponUI> WeaponUIClass;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UMainPlayerUI> PlayerUIClass;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UMainPauseUI> PauseUIClass;

public:
    void TogglePauseMenu(bool bIsPaused);
	void AddWeaponWidget(AWeaponBase* weapon);
	void RemoveWeaponWidget();
};
