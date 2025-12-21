#pragma once

#include "PathFinding/BaseSolver.h"

namespace Pathfinding
{
    class bfsSolver : public BaseSolver
    {
    public:
        using GridType = BaseSolver::GridType;
        using PathType = BaseSolver::PathType;

        bfsSolver() = default;
        ~bfsSolver() override = default;

        GridPos operator()(const GridType& Grid, const GridPos& Source, const GridPos& Destination, Movement LastMove) override;
    };
}