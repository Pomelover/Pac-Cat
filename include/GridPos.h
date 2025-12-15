#pragma once
#include <ostream>

class GridPos
{
public:
    int row = 0;
    int col = 0;

public:
    GridPos() = default;

    GridPos(int r, int c)
        : row(r), col(c) {
    }

    GridPos operator+(const GridPos& other) const {
        return GridPos(row + other.row, col + other.col);
    }

    GridPos operator-(const GridPos& other) const {
        return GridPos(row - other.row, col - other.col);
    }

    bool operator==(const GridPos& other) const noexcept {
        return row == other.row && col == other.col;
    }

    bool operator!=(const GridPos& other) const noexcept {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const GridPos& p) {
        os << "(" << p.row << ", " << p.col << ")";
        return os;
    }
};

// 哈希函数
namespace std
{
    template <>
    struct hash<GridPos>
    {
        std::size_t operator()(const GridPos& p) const noexcept
        {
            uint64_t key = (uint64_t(uint32_t(p.row)) << 32) | uint32_t(p.col);
            return std::hash<uint64_t>()(key);
        }
    };
}
/*
* 像素坐标得到网格坐标
*/
inline GridPos Coords2GridPos(double x, double y, int TileSize)
{
    GridPos pos;
    pos.row = static_cast<int>(y / TileSize);
    pos.col = static_cast<int>(x / TileSize);
    return pos;
}
/*
* 网格坐标得到像素坐标
*/
inline std::pair<double, double> GridPos2Coords(GridPos pos, int TileSize)
{
    double x = (pos.col + 0.5) * TileSize;
    double y = (pos.row + 0.5) * TileSize;
    return { x,y };
}
/*
* 移动方位
*/
enum class Movement
{
    Up,
    Right,
    Down,
    Left,
    Stay,
};

inline GridPos Movement2ForwardVec(Movement movement)
{
    switch (movement)
    {
    case Movement::Up:    return GridPos(-1, 0);
    case Movement::Down:  return GridPos(1, 0);
    case Movement::Left:  return GridPos(0, -1);
    case Movement::Right: return GridPos(0, 1);
    default:
        return GridPos(0, 0);
    }
}