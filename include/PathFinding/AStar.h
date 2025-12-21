#pragma once
#include"PathFinding/BaseSolver.h"

namespace Pathfinding
{
    class AStarSolver :public BaseSolver
    {
    public:
        using GridType = BaseSolver::GridType;
        using PathType = BaseSolver::PathType;

        AStarSolver() = default;
        ~AStarSolver() = default;

        GridPos operator()(const GridType& Grid, const GridPos& Source, const GridPos& Destination, Movement LastMove) override;
    };
}