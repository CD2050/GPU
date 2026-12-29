#pragma once
#include <array>
#include <cmath>

namespace HumanGrid
{
enum class WireMode { Add, Sub, Mul, Div };
struct Desk
{
    bool Exists = false;
    bool Constant = false;
    double Value = 0;
    int Op = 1;
    int Source[2] = {-1,-1};
    WireMode Modes[2] = {};
};
struct Cell
{
    double Value = 0;
    int Op = 0, A = 0, B = 0;
    bool Raised = false;
    int Input[2] = {-1,-1};
    WireMode Modes[2] = {};
};
enum class State { Editing, Running, Done, Blocked, Waiting, Invalid, Arithmetic };

template<int W, int H>
struct Grid
{
    static_assert(W > 0 && H > 0);
    static constexpr int Count = W*H;
    std::array<Desk,Count> Desks{};
    std::array<Cell,Count> Cells{};
    State Status = State::Editing;
    int Problem = -1;

    static bool Inside(int i) { return i >= 0 && i < Count; }
    static int Direction(int to, int from)
    {
        if (!Inside(to) || !Inside(from) || from == to) return 0;
        if (to%W == from%W) return from < to ? -1 : -2;
        if (to/W == from/W) return from < to ? -3 : -4;
        return 0;
    }
    void Reset()
    {
        Compile();
        for (auto& c:Cells) c.Raised=false;
        if (Status!=State::Invalid) Status=State::Editing;
    }

    bool CanFinish(int from, int to, WireMode mode=WireMode::Add) const
    {
        if (!Direction(to,from) || !Desks[from].Exists) return false;
        const auto& d=Desks[to];
        if (d.Source[0]==from || d.Source[1]==from) return true;
        Grid preview=*this;
        if (!preview.Desks[to].Exists) preview.Desks[to]=Desk{true};
        return preview.ToggleLink(from,to,mode) && preview.Status!=State::Invalid;
    }
    bool Finish(int from, int to, WireMode mode=WireMode::Add)
    {
        if (!CanFinish(from,to,mode)) return false;
        if (!Desks[to].Exists) Desks[to]=Desk{true};
        return ToggleLink(from,to,mode);
    }
    bool ToggleLink(int from, int to, WireMode mode=WireMode::Add)
    {
        if (!Direction(to,from) || !Desks[from].Exists || !Desks[to].Exists) return false;
        auto& d = Desks[to];
        auto& s = d.Source;
        if (s[0] == from) { d.Modes[0]=d.Modes[1]; s[0] = s[1]; s[1] = -1; }
        else if (s[1] == from) s[1] = -1;
        else if (d.Constant || s[1] >= 0) return false;
        else
        {
            int slot=s[0]>=0 ? 1 : 0;
            s[slot]=from;
            d.Modes[slot]=mode;
        }
        Reset();
        return true;
    }
    void Remove(int i)
    {
        if (!Inside(i)) return;
        for (int j=0; j<Count; ++j)
            if (Desks[j].Source[0]==i || Desks[j].Source[1]==i) ToggleLink(i,j);
        Desks[i] = {};
        Reset();
    }
    State Fail(State s, int i) { Problem = i; return Status = s; }
    State Compile()
    {
        Cells={};
        Problem=-1;
        std::array<int,Count> axes{};
        auto stride=[](int from,int to) {
            return (from%W==to%W ? W : 1)*(to>from ? 1 : -1);
        };
        // Only interiors of original wires can be independent crossings.
        for (int i=0;i<Count;++i)
        {
            const auto& d=Desks[i];
            if (!d.Exists) continue;
            if (d.Constant)
            {
                if (!std::isfinite(d.Value) || d.Source[0]!=-1) return Fail(State::Invalid,i);
                Cells[i]={d.Value,0,0,0,true};
            }
            if (d.Source[1]!=-1 && (d.Source[0]==-1 || d.Source[0]==d.Source[1]))
                return Fail(State::Invalid,i);
            for (int src:d.Source)
            {
                if (src==-1) continue;
                if (!Direction(i,src) || !Desks[src].Exists) return Fail(State::Invalid,i);
                int step=stride(src,i);
                for (int j=src+step;j!=i;j+=step) axes[j]|=(src%W==i%W ? 1 : 2);
            }
        }
        bool pending=false;
        for (int i=0;i<Count;++i)
        {
            if (!Desks[i].Exists) continue;
            if (axes[i]==3 && Desks[i].Constant) return Fail(State::Invalid,i);
            for (int src:Desks[i].Source)
            {
                if (src==-1) continue;
                if (axes[src]==3 || axes[i]==3) return Fail(State::Invalid,i);
                int step=stride(src,i), prev=src;
                for (int j=src+step;;j+=step)
                {
                    const auto& d=Desks[j];
                    if (!d.Exists || axes[j]==3) continue;
                    if (d.Constant || d.Op<1 || d.Op>6) return Fail(State::Invalid,j);
                    auto& c=Cells[j];
                    if (c.Input[0]!=prev && c.Input[1]!=prev)
                    {
                        if (c.Input[1]!=-1) return Fail(State::Invalid,j);
                        int slot=c.Input[0]<0 ? 0 : 1;
                        c.Input[slot]=prev;
                        if (j==i) c.Modes[slot]=Desks[i].Modes[Desks[i].Source[0]==src ? 0 : 1];
                        (slot==0 ? c.A : c.B)=Direction(j,prev);
                        c.Op=d.Op;
                        pending=true;
                    }
                    if (j==i) break;
                    prev=j;
                }
            }
        }
        // Modes apply once at the original destination. Plain + wires retain manual desk operations.
        for (int i=0;i<Count;++i)
        {
            auto& c=Cells[i];
            int a=int(c.Modes[0]), b=int(c.Modes[1]);
            if (!a && !b) continue;
            bool pair=c.Input[1]>=0;
            if (pair && (a/2!=b/2 || ((a&1) && (b&1)))) return Fail(State::Invalid,i);
            c.Op=1+(a/2)*2+((a|b)&1);
            if (!pair) c.B=a/2;
            if (a&1)
            {
                int first=c.Input[0];
                c.Input[0]=c.Input[1];
                c.Input[1]=first;
                int tmp=c.A; c.A=c.B; c.B=tmp;
            }
        }
        return Status=pending ? State::Running : State::Done;
    }
    State Step()
    {
        if (Status==State::Editing) Compile();
        if (Status!=State::Running) return Status;
        auto next = Cells;
        bool progress=false;
        int waiting=-1;
        for (int i=0; i<Count; ++i)
        {
            const auto& c=Cells[i];
            if (!c.Op || c.Raised) continue;
            double input[2]={0,0};
            bool ready=true;
            for (int k=0; k<2; ++k)
            {
                int src=c.Input[k];
                if (src==-1) { input[k]=k==0 ? c.A : c.B; continue; }
                if (!Cells[src].Raised) ready=false;
                else input[k]=Cells[src].Value;
            }
            if (!ready) { waiting=i; continue; }
            double a=input[0], b=input[1];
            double& v=next[i].Value;
            switch (c.Op)
            {
                case 1: v=a+b; break;
                case 2: v=a-b; break;
                case 3: v=a*b; break;
                case 4: if (b==0) return Fail(State::Arithmetic,i); v=a/b; break;
                case 5: v=a>b; break;
                case 6: v=a<b; break;
                default: return Fail(State::Invalid,i);
            }
            if (!std::isfinite(v)) return Fail(State::Arithmetic,i);
            next[i].Raised=true;
            progress=true;
        }
        Cells=next;
        if (waiting<0) return Status=State::Done;
        if (!progress) return Fail(State::Waiting,waiting);
        return Status;
    }
    State Run()
    {
        Compile();
        while (Status==State::Running) Step(); // each continuing step raises at least one board
        return Status;
    }
};
}
