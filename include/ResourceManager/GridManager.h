#pragma once
#include"GridPos.h"
#include<unordered_map>
#include<unordered_set>
#include<vector>
#include<SFML/Graphics.hpp>
/*
* 插槽枚举类型
*/
enum class CellType
{
    Wall,
    Empty,
    Coin,
    CoinSet,
    Potion,
    Sword,
    GoldSand,
    Shield,
    Feather,
    Medicine,
    Stone,
    Plant,
    Poison
};
inline int CellType2Index(CellType gridtype)
{
    switch (gridtype)
    {
    case CellType::Coin: return 0;
    case CellType::CoinSet: return 1;
    case CellType::Potion: return 2;
    case CellType::Sword: return 3;
    case CellType::GoldSand: return 4;
    case CellType::Shield: return 5;
    case CellType::Feather: return 6;
    case CellType::Medicine: return 7;
    case CellType::Stone: return 8;
    case CellType::Plant: return 9;
    case CellType::Poison: return 10;
    default: return -1;
    }
}
/*
* 空白插槽记录
* 查询: O(1)
* 删除: O(1)
* 增加: O(1)
*/
class EmptyCellSet
{
private:
	std::unordered_map<GridPos, int> IndexRec;
	std::vector<GridPos> EmptyCells;
public:
    EmptyCellSet() :IndexRec({}), EmptyCells({}) {}

	void insert(GridPos data);
	void erase(GridPos data);
	bool exist(GridPos data) const;
    int size() const;
    bool empty() const { return size() == 0; }
	GridPos randomEmptyCell() const;
};
/*
* 网格管理
*/
class GridManager
{
private:
    // 基础数据结构
    std::vector<std::vector<CellType>> Grid;
	std::unordered_map<GridPos, CellType> OccupiedCells;
	EmptyCellSet EmptyCells;
    
    // 时间定时器
    double CoinTimer;
    double CoinSetTimer;
    double SpecialTimer;
    // 存储待消失的物品
    std::vector<GridPos> LastCoinSet = {};
    std::vector<GridPos> LastSpecial = {};
    
    // 特殊物品类记录
    std::unordered_set<CellType> SpecialTypes = {
        CellType::Potion,
        CellType::Sword,
        CellType::GoldSand,
        CellType::Shield,
        CellType::Feather,
        CellType::Medicine,
        CellType::Stone,
        CellType::Plant,
        CellType::Poison 
    };

    GridManager();
    GridManager(const GridManager& s) = delete;
    GridManager(GridManager&& s) = delete;

    GridManager& operator =(const GridManager& s) = delete;
    GridManager& operator=(GridManager&& s) = delete;

    // 物品生成辅助函数
    void spawnCoin(int count);
    void spawnCoinSet(int count);
    void spawnSpecial(int count);

    // 随机特殊物品实现
    CellType SampleOneSpecial();
public:
    static GridManager& getInstance() {
        static GridManager gridManager;
        return gridManager;
    }
    void updateGrid(double dt);
    void drawItems(sf::RenderTarget& target);
    GridPos randomEmptyCell() const { return EmptyCells.randomEmptyCell(); }
    bool setCellType(GridPos cell, CellType celltype);
    bool eraseOccuipiedCell(GridPos data);
    CellType getCellType(GridPos cell) const { return Grid[cell.row][cell.col]; }
    int rows() const { return Grid.size(); }
    int cols() const { return Grid[0].size(); }
    std::vector<std::vector<CellType>> getGrid() const { return Grid; }
};