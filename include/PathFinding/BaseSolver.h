#pragma once
#include<vector>
#include "ResourceManager/GridManager.h"
#include"GridPos.h"
namespace Pathfinding 
{
    class BaseSolver
    {
    public:
        using GridType = std::vector<std::vector<CellType>>;
        using PathType = std::vector<GridPos>;
        BaseSolver() = default;
        virtual ~BaseSolver() = default;
        virtual GridPos operator()(const GridType& Grid, const GridPos& Source, const GridPos& Destination, Movement LastMove) = 0;
    };
    /*
    * ¸¨Öúº¯Êý
    */
    inline std::vector<GridPos> GetBestPath(const std::unordered_map<GridPos, GridPos>& fatherRec,
        GridPos source, GridPos destination)
    {
        GridPos cur = destination;
        std::vector<GridPos> bestPath;
        while (cur != source) {
            if (fatherRec.find(cur) == fatherRec.end()) return {};
            bestPath.push_back(cur);
            cur = fatherRec.at(cur);
        }
        bestPath.push_back(source);
        std::reverse(bestPath.begin(), bestPath.end());
        return bestPath;
    }

    inline bool isValidCoords(GridPos coords, int Movement, int n)
    {
        if (coords.row >= Movement and coords.col >= n) return false;
        if (coords.row < 0 and coords.col < 0) return false;
        return true;
    }
}
