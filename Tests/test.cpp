#include "../Source/HumanGrid/GridCore.h"
#include <cassert>
using namespace HumanGrid;
int main()
{
    Grid<3,3> g;
    auto& d=g.Desks;
    auto& c=g.Cells;
    d[3]={true,true,5};
    d[1]={true,true,3};
    d[5].Exists=d[7].Exists=true;
    assert(g.ToggleLink(3,5) && g.ToggleLink(1,7));
    assert(g.Run()==State::Done && c[5].Value==5 && c[7].Value==3);
    assert(c[5].Op==1 && c[5].A==-3 && c[5].B==0 && c[7].A==-1);
    d[4].Exists=true;
    assert(g.Run()==State::Done && !c[4].Raised);
    d[4].Constant=true;
    assert(g.Run()==State::Blocked && c[4].Raised && !c[5].Raised && !c[7].Raised);
    g.Remove(4);
    assert(!g.ToggleLink(3,7) && !g.ToggleLink(-1,5));
    d[4].Exists=true;
    assert(g.ToggleLink(3,4) && g.ToggleLink(1,4));
    assert(g.Step()==State::Done && c[4].Value==8 && c[5].Value==5 && c[7].Value==3);
    // Two-step addition with a downward relay.
    g.Remove(4);
    g.Remove(1);
    g.Remove(5);
    d[5]={true,true,3};
    d[4].Exists=true;
    assert(g.ToggleLink(3,4) && g.ToggleLink(5,4) && g.ToggleLink(4,7));
    assert(!g.ToggleLink(7,4));
    assert(g.Step()==State::Running && c[4].Value==8 && !c[7].Raised);
    assert(g.Step()==State::Done && c[7].Value==8);
    d[4].Op=4; d[5].Value=0;
    assert(g.Run()==State::Arithmetic && !c[4].Raised);
    g.Remove(3); g.Remove(5);
    assert(g.ToggleLink(7,4) && g.Run()==State::Waiting);
    g.Reset();
    assert(!c[4].Raised && g.Status==State::Editing);
}
