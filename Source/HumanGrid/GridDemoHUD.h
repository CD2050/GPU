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
    HumanGrid::Grid<10,10> Board;
    int Selected = 0;
    int StartDesk = -1;
    int LineMode = 0;
    bool MouseWire = false;
    bool Started = false;
    bool InvalidLink = false;
};
