#include "GridDemoHUD.h"
#include "Engine/Canvas.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, HumanGrid)

void AGridDemoHUD::DrawHUD()
{
    Super::DrawHUD();
    auto* PC = GetOwningPlayerController();
    if (!PC || !Canvas) return;
    auto Press = [PC](FKey Keyboard, FKey Pad)
    {
        return PC->WasInputKeyJustPressed(Keyboard) || PC->WasInputKeyJustPressed(Pad);
    };
    auto& C = Board.Cells;
    if (!Started || Press(EKeys::R, EKeys::Gamepad_FaceButton_Left))
    {
        C[0] = {1,0,0,0};
        C[1] = {0,1,-3,-4};
        C[2] = {2,0,0,0};
        Selected = 0;
        Started = Dirty = true;
    }
    if (Press(EKeys::Left,EKeys::Gamepad_DPad_Left)) Selected = 0;
    if (Press(EKeys::Right,EKeys::Gamepad_DPad_Right)) Selected = 2;
    int Delta = int(Press(EKeys::Up,EKeys::Gamepad_DPad_Up))
              - int(Press(EKeys::Down,EKeys::Gamepad_DPad_Down));
    if (Delta)
    {
        C[Selected].Value = FMath::Clamp(C[Selected].Value + Delta,-99.0,99.0);
        Dirty = true;
    }
    if (Press(EKeys::Enter,EKeys::Gamepad_FaceButton_Bottom))
        Dirty = Board.Step() != -1;

    float S = FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/800.f);
    float X = (Canvas->SizeX-1280*S)/2;
    float Y = (Canvas->SizeY-800*S)/2;
    DrawRect(FLinearColor(.01f,.02f,.04f),0,0,Canvas->SizeX,Canvas->SizeY);
    auto Label = [&](FString Text,float U,float V,float Size)
    {
        DrawText(Text,FLinearColor::White,X+U*S,Y+V*S,nullptr,Size*S);
    };
    Label(TEXT("HUMAN GRID    /    01     Make 10"),100,120,2.5f);
    for (int I=0; I<3; ++I)
    {
        float U = 100+370*I;
        DrawRect(I==Selected ? FLinearColor(.02f,.28f,.28f) : FLinearColor(.05f,.09f,.16f),
                 X+U*S,Y+260*S,330*S,220*S);
        Label(I==1 ? TEXT("ADD  -3  -4") : I==0 ? TEXT("LEFT") : TEXT("RIGHT"),U+30,290,2);
        Label(I==1 && Dirty ? FString(TEXT("?")) : FString::FromInt(int(C[I].Value)),U+30,350,4);
    }
    Label(!Dirty && C[1].Value==10 ? TEXT("Solved!") : TEXT("D-pad / arrows: select and edit"),100,550,2);
    Label(TEXT("A / Enter: step      X / R: reset"),100,620,2);
}
