#include "UI/Component/Bar.h"
#include"ResourceManager/TextureManager.h"
#include"ResourceManager/Map.h"
sf::Texture Bar::LoadTexture(int _r, int _c)
{
	if (_r <= 0 or _c <= 0) {
		throw std::runtime_error("Can't Create NEG OR ZERO Cols/Rows Bars! Please Check Your Parameters!");
	}
	const TextureManager& TextureMgr = TextureManager::getInstance();
	_r += 2, _c += 2;
	std::vector<std::vector<int>> BarGrid(_r, std::vector<int>(_c, 4));
	for (int i = 0; i < _r; ++i) BarGrid[i][0] = 3;
	for (int i = 0; i < _r; ++i) BarGrid[i][_c-1] = 5;
	for (int i = 0; i < _c; ++i) BarGrid[0][i] = 1;
	for (int i = 0; i < _c; ++i) BarGrid[_r - 1][i] = 7;
	BarGrid[0][0] = 0;
	BarGrid[0][_c - 1] = 2;
	BarGrid[_r - 1][0] = 6;
	BarGrid[_r - 1][_c - 1] = 8;
	return Map::GenerateMap(BarGrid, TextureMgr.getBarBlockTextures(), Setting::getInstance().getTileSize());
}

Bar::Bar() :X(0.0), Y(0.0), Rows(1), Cols(1), Texture(LoadTexture(Rows, Cols)) {}

Bar::Bar(double x, double y, int rows, int cols) :X(x), Y(y), Rows(rows), Cols(cols), Texture(LoadTexture(Rows, Cols)) {}

Bar::Bar(BarCFG barCFG): X(barCFG.X), Y(barCFG.Y), Rows(barCFG.Rows), Cols(barCFG.Cols), Texture(LoadTexture(Rows, Cols)) {}


sf::Vector2f Bar::GetPosition(int col, int row) const
{
	float x = (col + 1) * Setting::getInstance().getTileSize() + X;
	float y = (row + 1) * Setting::getInstance().getTileSize() + Y;
	return sf::Vector2f({ x,y });
}
