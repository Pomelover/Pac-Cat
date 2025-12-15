#include "ResourceManager/GridManager.h"
#include"Setting/Setting.h"
#include"ResourceManager/Map.h"
#include"ResourceManager/TextureManager.h"
#include"Log/LogSystem.h"
#include"utils.h"
#include<iostream>
#include<algorithm>

/*
* 空白插槽记录
* 查询: O(1)
* 删除: O(1)
* 增加: O(1)
*/
void EmptyCellSet::insert(GridPos data)
{
	if (IndexRec.find(data) != IndexRec.end()) return;
	IndexRec[data] = EmptyCells.size();
	EmptyCells.push_back(data);
}

void EmptyCellSet::erase(GridPos data)
{
	auto it = IndexRec.find(data);
	if (it == IndexRec.end()) return;

	int targetIdx = it->second;
	int lastIdx = static_cast<int>(EmptyCells.size()) - 1;
	if (targetIdx != lastIdx) {
		EmptyCells[targetIdx] = EmptyCells[lastIdx];
		IndexRec[EmptyCells[targetIdx]] = targetIdx;
	}
	EmptyCells.pop_back();
	IndexRec.erase(it);
}


bool EmptyCellSet::exist(GridPos data) const
{
	if (IndexRec.find(data) == IndexRec.end()) return false;
	return true;
}

GridPos EmptyCellSet::randomEmptyCell() const
{
	int sz = EmptyCells.size();
	if (sz == 0) return{ -1,-1 };
	int randomIdx = GetRandomInt(0, sz - 1);
	return EmptyCells[randomIdx];
}

bool GridManager::setCellType(GridPos cell, CellType celltype)
{
	if (!EmptyCells.exist(cell))
	{
		return false;
	}
	Grid[cell.row][cell.col] = celltype;
	EmptyCells.erase(cell);
	OccupiedCells[cell] = celltype;
	return true;
}

bool GridManager::eraseOccuipiedCell(GridPos cell)
{
	if (OccupiedCells.find(cell) == OccupiedCells.end()) {
		LOG_ERROR("The Cell Don't Be Occupied! Failed to Erase Cell!");
		return false;
	}
	OccupiedCells.erase(cell);
	EmptyCells.insert(cell);
	Grid[cell.row][cell.col] = CellType::Empty;
	return true;
}

int EmptyCellSet::size() const
{
	return EmptyCells.size();
}
/*
* 网格管理
*/
GridManager::GridManager()
{
	const Setting& setting = Setting::getInstance();
	const GridUpdateCFG& GridCFG = setting.getGridUpdateCFG();
	std::vector<std::vector<int>> RawGrid = Map::LoadMapFromFile(setting.getMapPath());
	if (!Map::CheckGrid(RawGrid)) throw std::runtime_error("Input Grid is Invalid! Please Check Again!");
	const int rows = static_cast<int>(RawGrid.size());
	const int cols = static_cast<int>(RawGrid[0].size());
	Grid.assign(rows, std::vector<CellType>(cols, CellType::Empty));
	for (int row = 0; row < rows; ++row)
	{
		for (int col = 0; col < cols; ++col)
		{
			if (RawGrid[row][col] != 0)
			{
				Grid[row][col] = CellType::Wall;
			}
			else
			{
				EmptyCells.insert(GridPos(row, col)); // row, col
				Grid[row][col] = CellType::Empty;
			}
		}
	}


	int sz = EmptyCells.size();
	int InitialCoins = sz >> 1;

	while (InitialCoins-- > 0 && !EmptyCells.empty())
	{
		GridPos erasePos = EmptyCells.randomEmptyCell();
		EmptyCells.erase(erasePos);
		Grid[erasePos.row][erasePos.col] = CellType::Coin;
		OccupiedCells[erasePos] = CellType::Coin;
	}

	CoinTimer = GridCFG.coinInterval;
	CoinSetTimer = GridCFG.coinSetInterval;
	SpecialTimer = GridCFG.specialInterval;
}

void GridManager::updateGrid(double dt)
{
	const Setting& setting = Setting::getInstance();
	const GridUpdateCFG& GridCFG = setting.getGridUpdateCFG();

	SpecialTimer -= dt;
	if (SpecialTimer <= 1e-6)
	{
		SpecialTimer = GridCFG.specialInterval;
		spawnSpecial(GridCFG.specialNumPerRound);
	}

	CoinSetTimer -= dt;
	if (CoinSetTimer <= 1e-6)
	{
		CoinSetTimer = GridCFG.coinSetInterval;
		spawnCoinSet(GridCFG.coinSetNumPerRound);
	}

	CoinTimer -= dt;
	if (CoinTimer <= 1e-6)
	{
		CoinTimer = GridCFG.coinInterval;
		spawnCoin(GridCFG.coinNumPerRound);
	}
}
void GridManager::drawItems(sf::RenderTarget& target)
{
	const auto& itemTextures = TextureManager::getInstance().getItemTextures();
	const int TileSize = Setting::getInstance().getTileSize();
	for (const auto& kv : OccupiedCells)
	{
		const GridPos& pos = kv.first;
		CellType type = kv.second;

		int texIndex = CellType2Index(type);
		if (texIndex < 0 || texIndex >= static_cast<int>(itemTextures.size()))
			continue;

		sf::Sprite sprite(itemTextures[texIndex]);
		float x = static_cast<float>(pos.col * TileSize);
		float y = static_cast<float>(pos.row * TileSize);

		sprite.setPosition(sf::Vector2f({ x,y }));
		target.draw(sprite);
	}
}

/*
* 物品生成辅助函数
*/
void GridManager::spawnCoin(int count)
{
	if (count <= 0) return;
	while (count-- and !EmptyCells.empty())
	{
		GridPos cell = EmptyCells.randomEmptyCell();
		if (Grid[cell.row][cell.col] != CellType::Empty)
			throw std::runtime_error("Empty Cells Record is Wrong! Please Check the Algorithm!");
		Grid[cell.row][cell.col] = CellType::Coin;
		EmptyCells.erase(cell);
		OccupiedCells[cell] = CellType::Coin;

	}
}

void GridManager::spawnCoinSet(int count)
{
	if (count <= 0) return;
	// 清除上波生成的CoinSet
	for (GridPos& lastPos : LastCoinSet)
	{
		if (Grid[lastPos.row][lastPos.col] == CellType::CoinSet)
		{
			Grid[lastPos.row][lastPos.col] = CellType::Empty;
			EmptyCells.insert(lastPos);
			OccupiedCells.erase(lastPos);
		}
	}

	LastCoinSet.clear();
	// 生成新的CoinSet
	while (count-- and !EmptyCells.empty())
	{
		GridPos cell = EmptyCells.randomEmptyCell();
		if (Grid[cell.row][cell.col] != CellType::Empty)
			throw std::runtime_error("Empty Cells Record is Wrong! Please Check the Algorithm!");

		Grid[cell.row][cell.col] = CellType::CoinSet;
		EmptyCells.erase(cell);
		OccupiedCells[cell] = CellType::CoinSet;
		LastCoinSet.push_back(cell);
	}
}

void GridManager::spawnSpecial(int count)
{
	if (count <= 0) return;

	// 清除上一波特殊物品
	for (GridPos& pos : LastSpecial)
	{
		if (SpecialTypes.count(Grid[pos.row][pos.col]))
		{
			Grid[pos.row][pos.col] = CellType::Empty;
			EmptyCells.insert(pos);
			OccupiedCells.erase(pos);
		}
	}
	LastSpecial.clear();

	// 生成新的一波特殊物品
	while (count-- > 0 && !EmptyCells.empty())
	{
		GridPos pos = EmptyCells.randomEmptyCell();
		if (Grid[pos.row][pos.col] != CellType::Empty)
			throw std::runtime_error("Empty Cells Record is Wrong! Please Check the Algorithm!");

		// 按权重分布随机一种特殊物品类型
		CellType specialType = SampleOneSpecial();
		Grid[pos.row][pos.col] = specialType;
		EmptyCells.erase(pos);
		OccupiedCells[pos] = specialType;
		LastSpecial.push_back(pos);
	}
}
// 随机采样一个特殊类型
CellType GridManager::SampleOneSpecial()
{
	std::vector<CellType> SpecialVec = {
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

	std::vector<int> SpecialWeight = { 1,1,5,5,5,1,1,2,5 };
	static thread_local std::mt19937 gen(std::random_device{}());
	std::discrete_distribution<> dist(SpecialWeight.begin(), SpecialWeight.end());

	int index = dist(gen);
	return SpecialVec[index];
}


