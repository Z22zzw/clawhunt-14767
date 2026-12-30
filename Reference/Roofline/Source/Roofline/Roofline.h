#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameFramework/GameModeBase.h"
#include "Game.h"
#include "Roofline.generated.h"
UCLASS()
class ROOFLINE_API ARooflineHUD : public AHUD {
    GENERATED_BODY()
public:
    ARooflineHUD();
    virtual void Tick(float Seconds) override;
    virtual void DrawHUD() override;
private:
    Studio::Pad Control;
    Studio::Game Session;
    double Debt=0;
};
UCLASS()
class ROOFLINE_API ARooflineGameMode : public AGameModeBase {
    GENERATED_BODY()
public:
    ARooflineGameMode();
};
