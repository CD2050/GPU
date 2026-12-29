#pragma once
#include <array>
#include <cmath>

namespace HumanGrid
{
struct Desk
{
    bool Exists = false;
    bool Constant = false;
    double Value = 0;
    int Op = 1;
    int Source[2] = {-1,-1};
};
struct Cell
{
    double Value = 0;
    int Op = 0, A = 0, B = 0;
    bool Raised = false;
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
    void Reset() { Cells = {}; Status = State::Editing; Problem = -1; }
    bool ToggleLink(int from, int to)
    {
        if (!Direction(to,from) || !Desks[from].Exists || !Desks[to].Exists) return false;
        auto& d = Desks[to];
        auto& s = d.Source;
        if (s[0] == from) { s[0] = s[1]; s[1] = -1; }
        else if (s[1] == from) s[1] = -1;
        else if (d.Constant || s[1] >= 0) return false;
        else s[s[0] >= 0 ? 1 : 0] = from;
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
        Reset();
        bool pending = false;
        for (int i=0; i<Count; ++i)
        {
            const auto& d = Desks[i];
            if (!d.Exists) continue;
            const auto& s = d.Source;
            if (d.Constant)
            {
                if (s[0]!=-1 || s[1]!=-1 || !std::isfinite(d.Value)) return Fail(State::Invalid,i);
                Cells[i] = {d.Value,0,0,0,true};
                continue;
            }
            if (s[0]==-1 && s[1]==-1) continue; // silent desk
            if (d.Op<1 || d.Op>6 || !Direction(i,s[0]) || !Desks[s[0]].Exists ||
                (s[1]!=-1 && (!Direction(i,s[1]) || !Desks[s[1]].Exists || s[0]==s[1])))
                return Fail(State::Invalid,i);
            Cells[i] = {0,d.Op,Direction(i,s[0]),Direction(i,s[1]),false};
            pending = true;
        }
        return Status = pending ? State::Running : State::Done;
    }
    // The endpoint stays fixed even if a nearer board rises.
    bool Obstructed(int to, int from) const
    {
        if (!Direction(to,from)) return true;
        int stride = (to%W==from%W ? W : 1)*(from>to ? 1 : -1);
        for (int j=to+stride; j!=from; j+=stride)
            if (Cells[j].Raised) return true;
        return false;
    }
    State Step()
    {
        if (Status==State::Editing) Compile();
        if (Status!=State::Running) return Status;
        auto next = Cells;
        bool progress=false;
        int waiting=-1, blocked=-1;
        for (int i=0; i<Count; ++i)
        {
            const auto& c=Cells[i];
            if (!c.Op || c.Raised) continue;
            double input[2]={0,0};
            bool ready=true;
            for (int k=0; k<2; ++k)
            {
                int src=Desks[i].Source[k];
                if (src==-1 && k==1) continue;
                if (Obstructed(i,src)) { blocked=i; ready=false; }
                else if (!Cells[src].Raised) ready=false;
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
        if (!progress) return blocked>=0 ? Fail(State::Blocked,blocked) : Fail(State::Waiting,waiting);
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
