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
    if (!Started)
    {
        PC->bShowMouseCursor = true;
        PC->SetInputMode(FInputModeGameAndUI());
        Started = true;
    }
    const float S = FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/800.f);
    if (S<=0) return;
    const float X=(Canvas->SizeX-1280*S)/2, Y=(Canvas->SizeY-800*S)/2;
    auto Press=[PC](FKey Key,FKey Pad)
    {
        return PC->WasInputKeyJustPressed(Key) || PC->WasInputKeyJustPressed(Pad);
    };
    auto& D=Board.Desks;
    auto Place=[&](int I)
    {
        D[I].Exists=true;
        Board.Reset();
        InvalidLink=false;
    };
    if (StartDesk<0) LineMode=0;
    else if (Press(EKeys::Q,EKeys::Gamepad_LeftShoulder)) LineMode=(LineMode+3)%4;
    else if (Press(EKeys::E,EKeys::Gamepad_RightShoulder)) LineMode=(LineMode+1)%4;
    auto Mode=HumanGrid::WireMode(LineMode);
    auto Link=[&](int I)
    {
        if (!Board.CanFinish(StartDesk,I,Mode)) return;
        InvalidLink=!Board.Finish(StartDesk,I,Mode);
        if (InvalidLink) return;
        Selected=I;
        StartDesk=-1;
    };
    float MX=0, MY=0;
    int Hover=-1;
    if (PC->GetMousePosition(MX,MY))
    {
        MX=(MX-X)/S; MY=(MY-Y)/S;
        if (MX>=40 && MX<760 && MY>=40 && MY<760)
            Hover=int((MY-40)/72)*10+int((MX-40)/72);
    }
    if (PC->WasInputKeyJustPressed(EKeys::RightMouseButton))
    {
        StartDesk=-1;
        InvalidLink=false;
        if (Hover>=0 && D[Hover].Exists) Selected=Hover;
    }
    if (Hover>=0 && PC->WasInputKeyJustPressed(EKeys::LeftMouseButton))
    {
        if (StartDesk>=0) Link(Hover);
        else if (D[Hover].Exists) { StartDesk=Hover; MouseWire=true; InvalidLink=false; }
        else { Place(Hover); Selected=Hover; }
    }
    if (Press(EKeys::Left,EKeys::Gamepad_DPad_Left) && Selected%10) --Selected;
    if (Press(EKeys::Right,EKeys::Gamepad_DPad_Right) && Selected%10<9) ++Selected;
    if (Press(EKeys::Up,EKeys::Gamepad_DPad_Up) && Selected>=10) Selected-=10;
    if (Press(EKeys::Down,EKeys::Gamepad_DPad_Down) && Selected<90) Selected+=10;
    if (Press(EKeys::SpaceBar,EKeys::Gamepad_FaceButton_Bottom))
    {
        if (StartDesk>=0) Link(Selected);
        else if (!D[Selected].Exists) Place(Selected);
        else { StartDesk=Selected; MouseWire=false; }
    }
    auto& Desk=D[Selected];
    if (Press(EKeys::Delete,EKeys::Gamepad_FaceButton_Right))
    {
        if (StartDesk<0) Board.Remove(Selected);
        StartDesk=-1;
        InvalidLink=false;
    }
    int Change=int(Press(EKeys::W,EKeys::Gamepad_RightShoulder))
              -int(Press(EKeys::S,EKeys::Gamepad_LeftShoulder));
    if (StartDesk<0 && (Change || PC->WasInputKeyJustPressed(EKeys::Zero)) && Desk.Source[0]<0)
    {
        Place(Selected);
        Desk.Constant=true;
        Desk.Value=!Change ? 0.0 : FMath::Clamp(Desk.Value+Change,-99.0,99.0);
        Board.Reset();
    }
    if (Press(EKeys::O,EKeys::Gamepad_FaceButton_Top))
    {
        bool First=Desk.Constant || !Desk.Exists;
        Place(Selected);
        Desk.Constant=false;
        Desk.Op=First ? 1 : Desk.Op%6+1;
        Board.Reset();
    }
    if (Press(EKeys::R,EKeys::Gamepad_FaceButton_Left))
    {
        Board.Reset(); StartDesk=-1; InvalidLink=false;
    }
    if (Press(EKeys::Enter,EKeys::Gamepad_Special_Right)) Board.Run();
    if (Press(EKeys::Tab,EKeys::Gamepad_RightTrigger)) Board.Step();

    FLinearColor Dark(.012f,.025f,.036f), Mint(.16f,.92f,.68f), Gold(1,.65f,.16f);
    DrawRect(Dark,0,0,Canvas->SizeX,Canvas->SizeY);
    auto Label=[&](FString T,float U,float V,float Size=1.7f)
    {
        DrawText(T,FLinearColor::White,X+U*S,Y+V*S,nullptr,Size*S);
    };
    auto Line=[&](float A,float B,float C,float E,FLinearColor Color,float Thick)
    {
        DrawLine(X+A*S,Y+B*S,X+C*S,Y+E*S,Color,Thick*S);
    };
    auto CX=[](int I){return 76.f+72*(I%10);};
    auto CY=[](int I){return 76.f+72*(I/10);};
    const TCHAR* Ops[]={TEXT(""),TEXT("+"),TEXT("-"),TEXT("*"),TEXT("/"),TEXT(">"),TEXT("<")};
    const int Target=MouseWire ? Hover : Selected;
    const bool Valid=StartDesk>=0 && Board.CanFinish(StartDesk,Target,Mode);
    for (int I=0; I<100; ++I)
    {
        float U=CX(I)-26,V=CY(I)-26;
        const auto& C=Board.Cells[I];
        if ((Valid && I==Target) || (StartDesk<0 && I==Selected) || I==StartDesk || I==Board.Problem)
            DrawRect(Valid && I==Target ? Mint : I==Board.Problem ? FLinearColor::Red : I==StartDesk ? Mint : Gold,
                     X+(U-4)*S,Y+(V-4)*S,60*S,60*S);
        DrawRect(C.Raised ? FLinearColor(.02f,.32f,.23f) :
                 D[I].Exists ? FLinearColor(.09f,.16f,.22f) : Dark,X+U*S,Y+V*S,52*S,52*S);
        if (!D[I].Exists)
        {
            for (int J=0; J<50; J+=10)
                for (int K : {0,52})
                {
                    Line(U+J,V+K,U+J+6,V+K,FLinearColor::Gray,1);
                    Line(U+K,V+J,U+K,V+J+6,FLinearColor::Gray,1);
                }
            continue;
        }
        if (Board.Status==HumanGrid::State::Editing && !C.Op && !D[I].Constant && D[I].Op==1) continue;
        FString T=C.Raised ? FString::SanitizeFloat(C.Value,0) :
            D[I].Constant ? FString::FromInt(int(D[I].Value)) : FString(Ops[C.Op ? C.Op : D[I].Op]);
        Label(T.Left(4),U+5,V+7,1.45f);
    }
    for (int I=0; I<100; ++I)
        for (int Slot=0; Slot<2; ++Slot)
        {
            int J=D[I].Source[Slot];
            int M=int(D[I].Modes[Slot]);
            if (J<0) continue;
            float A=CX(J), B=CY(J), U=CX(I), V=CY(I);
            float DX=(U>A)-(U<A), DY=(V>B)-(V<B);
            U-=27*DX; V-=27*DY;
            FLinearColor Ink=Board.Problem==I ?
                FLinearColor::Red : (M&1) ? Gold : Mint;
            Line(A+27*DX,B+27*DY,U,V,Ink,3);
            Label(Ops[M+1],U-9*DX+14*DY-5,V-9*DY+14*DX-10,1.25f);
            for (int K : {-1,1}) Line(U,V,U-9*DX+6*K*DY,V-9*DY+6*K*DX,Ink,3);
        }
    if (Valid)
        Line(CX(StartDesk),CY(StartDesk),CX(Target),CY(Target),(LineMode&1) ? Gold : Mint,3);
    if (StartDesk>=0) Label(FString::Printf(TEXT("Q/E or LB/RB:   %s"),Ops[LineMode+1]),790,625);
    const auto& Code=Board.Cells[Selected];
    Label(FString::Printf(TEXT("OpA %d    OpB %d    OpC %d"),Code.Op,Code.A,Code.B),790,100);
    Label(TEXT("HUMAN GRID    /    10 x 10"),790,65,2);
    const TCHAR* Names[]={TEXT("EDIT"),TEXT("RUNNING"),TEXT("DONE"),TEXT("BLOCKED"),
                          TEXT("WAITING"),TEXT("INVALID"),TEXT("MATH ERROR")};
    Label(Names[int(Board.Status)],790,135,2.2f);
    Label(TEXT("L: place/link   R-click: edit/cancel"),790,215);
    Label(TEXT("Arrows / D-pad: move"),790,265);
    Label(TEXT("Space / A: place or link"),790,315);
    Label(TEXT("W S / RB LB: value + / -  (0: zero)"),790,365);
    Label(TEXT("O / Y: cycle operation"),790,415);
    Label(TEXT("Del / B: cancel or delete"),790,465);
    Label(TEXT("Enter / Menu: run"),790,515);
    Label(TEXT("Tab / RT: step    R / X: reset"),790,565);
    if (InvalidLink) Label(TEXT("Cannot link these desks"),790,625);
    if (Board.Cells[Selected].Raised)
        Label(FString::SanitizeFloat(Board.Cells[Selected].Value),790,690);
}
