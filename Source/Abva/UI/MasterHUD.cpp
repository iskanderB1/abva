


#include "MasterHUD.h"

#include "Abva/Player/AbvaController.h"
#include "Abva/Weapons/WeaponBase.h"
#include "Abva/UI/UITypes/MainPauseUI.h"
#include "Abva/UI/UITypes/MainPlayerUI.h"
#include "Abva/UI/UITypes/MainWeaponUI.h"

AMasterHUD::AMasterHUD()
{}

void AMasterHUD::BeginPlay()
{
    Super::BeginPlay();
    check(IsValid(PauseUIClass) && IsValid(WeaponUIClass) && IsValid(PlayerUIClass))
    auto pc = Cast<AAbvaController>(GetOwner());

    //this line breaks if you simulate in editor. *sigh* i guess i will have to check here. kinda hurts
    if (pc == nullptr)
    {
        return;
    }

    DefaultWeaponUI = CreateWidget<UMainWeaponUI>(pc, WeaponUIClass);
    
	PauseUI = CreateWidget<UMainPauseUI>(pc, PauseUIClass);

	PlayerUI = CreateWidget<UMainPlayerUI>(pc, PlayerUIClass);
	PlayerUI->AddToViewport();

    pc->OnPaused.AddUObject(this, &AMasterHUD::TogglePauseMenu);
}

void AMasterHUD::TogglePauseMenu(bool bIsPaused)
{
    APlayerController* PC = GetOwningPlayerController();

    if (bIsPaused)
    {
        if (IsValid(PlayerUI))
        {
            PlayerUI->SetVisibility(ESlateVisibility::Hidden);
        }

        if (WeaponUI.IsValid())
        {
            WeaponUI.Get()->SetVisibility(ESlateVisibility::Hidden);
        }

        if (IsValid(PauseUI) && !PauseUI->IsInViewport())
        {
            PauseUI->AddToViewport();
        }

        if (PC)
        {
            FInputModeUIOnly InputMode;
            InputMode.SetWidgetToFocus(PauseUI->TakeWidget());
            PC->SetInputMode(InputMode);
            PC->bShowMouseCursor = true;
        }
    }
    else
    {
        if (IsValid(PauseUI) && PauseUI->IsInViewport())
        {
            PauseUI->RemoveFromParent();
        }

        if (PlayerUI)
        {
            PlayerUI->SetVisibility(ESlateVisibility::HitTestInvisible);
        }

        if (WeaponUI.IsValid())
        {
            WeaponUI.Get()->SetVisibility(ESlateVisibility::HitTestInvisible);
        }

        if (PC)
        {
            FInputModeGameOnly InputMode;
            PC->SetInputMode(InputMode);
            PC->bShowMouseCursor = false;
        }
    }
}

void AMasterHUD::AddWeaponWidget(AWeaponBase* weapon)
{
    check(weapon)
    if (IsValid(weapon->WidgetCache))
    {
        WeaponUI = weapon->WidgetCache;
    }
    else
    {
        WeaponUI = DefaultWeaponUI;
    }
    WeaponUI->BindToWeapon(weapon);
    WeaponUI->AddToViewport();
}

void AMasterHUD::RemoveWeaponWidget()
{
    WeaponUI->RemoveFromParent();
}
