#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameFramework/GameModeBase.h"
#include "Game.h"
#include "RooflineStarter.generated.h"
UCLASS()
class ROOFLINESTARTER_API ARooflineStarterHUD : public AHUD {
    GENERATED_BODY()
public:
    ARooflineStarterHUD();
    virtual void Tick(float Seconds) override;
    virtual void DrawHUD() override;
private:
    Studio::Pad Control;
    Studio::Game Session;
    double Debt=0;
};
UCLASS()
class ROOFLINESTARTER_API ARooflineStarterGameMode : public AGameModeBase {
    GENERATED_BODY()
public:
    ARooflineStarterGameMode();
};
