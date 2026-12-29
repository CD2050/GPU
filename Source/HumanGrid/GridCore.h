#pragma once
#include <array>
#include <cmath>

namespace HumanGrid
{
struct Cell
{
    double Value = 0;
    int Op = 0, A = 0, B = 0;
};

template<int W, int H>
struct Grid
{
    static_assert(W > 0 && H > 0);
    std::array<Cell, W * H> Cells{};
    bool Read(int i, int code, double& result) const
    {
        if (i < 0 || i >= W*H) return false;
        if (code >= 0) { result = code; return true; }
        if (code == -1 && i >= W) i -= W;
        else if (code == -2 && i < W*(H-1)) i += W;
        else if (code == -3 && i%W > 0) --i;
        else if (code == -4 && i%W < W-1) ++i;
        else return false;
        result = Cells[i].Value;
        return true;
    }

    // Return the failing index, or -1 after an atomic update.
    int Step()
    {
        auto next = Cells;
        for (int i = 0; i < W*H; ++i)
        {
            const auto& c = Cells[i];
            if (!c.Op) continue;
            double a, b;
            if (!Read(i,c.A,a) || !Read(i,c.B,b)) return i;
            double& v = next[i].Value;
            switch (c.Op)
            {
                case 1: v = a+b; break;
                case 2: v = a-b; break;
                case 3: v = a*b; break;
                case 4: if (b == 0) return i; v = a/b; break;
                case 5: v = a>b; break;
                case 6: v = a<b; break;
                default: return i;
            }
            if (!std::isfinite(v)) return i;
        }
        Cells = next;
        return -1;
    }
};
}
