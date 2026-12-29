#include "../Source/HumanGrid/GridCore.h"
#include <cassert>
int main()
{
    HumanGrid::Grid<3,1> g;
    auto& c = g.Cells;
    c[0].Value = 1;
    c[1] = {0,1,-3,-4};
    c[2].Value = 2;
    assert(g.Step()==-1 && c[1].Value==3);
    c[0] = {1,1,-4,0};
    assert(g.Step()==-1 && c[0].Value==3 && c[1].Value==3);
    c[2] = {2,4,1,0};
    assert(g.Step()==2 && c[1].Value==3);
    c[2].B = -4;
    assert(g.Step()==2);
    HumanGrid::Grid<1,3> column;
    column.Cells[0].Value = -1;
    column.Cells[1] = {0,2,-1,-2};
    column.Cells[2].Value = 3;
    assert(column.Step()==-1 && column.Cells[1].Value==-4);
}
