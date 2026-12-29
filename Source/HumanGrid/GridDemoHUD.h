#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GridCore.h"
#include "GridDemoHUD.generated.h"

UCLASS()
class HUMANGRID_API AGridDemoHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    HumanGrid::Grid<3,1> Board;
    int Selected = 0;
    bool Started = false;
    bool Dirty = true;
};
