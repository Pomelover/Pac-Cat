#include "Pathfinding/BFS.h"
#include "Log/LogSystem.h"

#include <queue>
#include <unordered_map>
#include <vector>
#include<iostream>

namespace Pathfinding
{
    GridPos bfsSolver::operator()(const GridType& Grid,
        const GridPos& Source,
        const GridPos& Destination)
    {
        // 防御：空地图
        if (Grid.empty() || Grid[0].empty())
        {
            LOG_ERROR("Grid is empty!");
            return Movement2ForwardVec(Movement::Stay); // (0,0)
        }

        // 起点就是终点：不动
        if (Source == Destination)
        {
            return Movement2ForwardVec(Movement::Stay); // (0,0)
        }

        const int rows = static_cast<int>(Grid.size());
        const int cols = static_cast<int>(Grid[0].size());

        std::queue<GridPos> q;
        std::unordered_map<GridPos, GridPos> parent;
        std::vector<GridPos> bestPath;

        q.push(Source);
        parent[Source] = Source;
        bool hasFound = false;
        std::vector<Movement> dirs = {
            Movement::Up,
            Movement::Right,
            Movement::Down,
            Movement::Left
        };

        while (!q.empty() && !hasFound)
        {
            GridPos coords = q.front();
            q.pop();

            for (Movement dir : dirs)
            {
                GridPos newCoords = coords + Movement2ForwardVec(dir);
                if (!isValidCoords(newCoords, rows, cols)) continue;
                if (Grid[newCoords.row][newCoords.col] == CellType::Wall) continue;
                if (parent.find(newCoords) == parent.end())
                {
                    parent[newCoords] = coords;
                    q.push(newCoords);

                    if (newCoords == Destination)
                    {
                        hasFound = true;
                        break;
                    }
                }
            }
        }

        // 没有找到路径
        if (!hasFound)
        {
            LOG_ERROR("BFS: Can't Find Path From Source To Destination!");
            return Movement2ForwardVec(Movement::Stay); // (0,0)
        }

        // 成功找到：回溯路径
        bestPath = GetBestPath(parent, Source, Destination);
        if (bestPath.size() < 2)
        {
            return Movement2ForwardVec(Movement::Stay);
        }

        GridPos cur = bestPath[0];
        GridPos next = bestPath[1];
        GridPos dir = next - cur;
        return dir;
    }
}
