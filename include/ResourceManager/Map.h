#pragma once
#include "Setting/Setting.h"
#include<vector>
#include <SFML/Graphics.hpp> 

namespace Map
{
	/*
	* 辅助函数
	*/
	bool CheckGrid(const std::vector<std::vector<int>>& grid);
	std::vector<std::vector<int>> LoadMapFromFile(const std::string& filePath);
	sf::Texture GenerateMap(const std::vector<std::vector<int>>& grid,
		const std::vector<sf::Texture>& textures, int tileSize);
	/*
	* 主调用函数
	*/
	sf::Texture LoadMap(const std::vector<sf::Texture>& textures);
}