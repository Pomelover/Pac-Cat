#include "PathFinding/AStar.h"
#include "Log/LogSystem.h"
#include<queue>
#include<climits>
#include<sstream>
#include<unordered_map>
#include<iostream>
namespace Pathfinding
{
    GridPos AStarSolver::operator()(const GridType& Grid, const GridPos& Source, const GridPos& Destination)
    {
        const int rows = Grid.size(), cols = Grid[0].size();
        // 启发式函数
        auto HeuristicFunc = [](const GridPos& Pos, const GridPos& Destination)->int
            {
                return abs(Pos.row - Destination.row) + abs(Pos.col - Destination.col);
            };

        // 优先级队列初始化
        using ElementType = std::pair<int, GridPos>;
        struct Compare
        {
            bool operator()(const ElementType& lhs, const ElementType& rhs) const noexcept
            {
                return lhs.first > rhs.first;
            }
        };
        std::priority_queue<ElementType, std::vector<ElementType>, Compare> q;

        // AStar
        std::vector<std::vector<int>> dist(rows, std::vector<int>(cols, INT_MAX));
        std::vector<GridPos> visited = {};
        std::vector<GridPos> bestPath = {};
        std::unordered_map<GridPos, GridPos> f;//存储父结点
        q.push({ HeuristicFunc(Source,Destination), Source });
        dist[Source.row][Source.col] = 0;
        f[Source] = Source;
        bool hasFound = false;
        std::vector<Movement> dirs = { Movement::Up,Movement::Right,Movement::Down,Movement::Left };

        while (!q.empty())
        {
            auto [cost, coords] = q.top();
            q.pop();
            int last_dist = cost - HeuristicFunc(coords, Destination);
            if (last_dist > dist[coords.row][coords.col]) continue;
            visited.push_back(coords);
            if (coords == Destination)
            {
                hasFound = true;
                break;
            }
            for (Movement dir : dirs)
            {
                GridPos newCoords = coords + Movement2ForwardVec(dir);
                if (!isValidCoords(newCoords, rows, cols) || Grid[newCoords.row][newCoords.col] == CellType::Wall) continue;
                int weight = 1;
                int newDist = dist[coords.row][coords.col] + weight;
                if (newDist < dist[newCoords.row][newCoords.col])
                {
                    dist[newCoords.row][newCoords.col] = newDist;
                    int newCost = newDist + HeuristicFunc(newCoords, Destination);
                    q.push({ newCost,newCoords });
                    f[newCoords] = coords;
                }
            }
        }

        //没有找到
        if (!hasFound)
        {
            LOG_ERROR("Dont Find Path! Your Map or Algorithm is Wrong!");
            return { 0,0 };
        }
        //成功找到
        bestPath = GetBestPath(f, Source, Destination);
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