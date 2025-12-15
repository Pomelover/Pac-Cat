#include "ResourceManager/Map.h"
#include "Log/LogSystem.h"
#include<iostream>
#include<fstream>
#include <sstream>

namespace Map
{
	/*
	* 辅助函数
	*/
	bool CheckGrid(const std::vector<std::vector<int>>& grid)
	{
		// 检查网格合法性
		const int rows = static_cast<int>(grid.size());
		if (rows == 0) return false;

		const int cols = static_cast<int>(grid[0].size());
		if (cols == 0) return false;

		for (int r = 0; r < rows; ++r) {
			if (grid[r].size() != cols) {
				return false;
			}
		}
		return true;
	}

	std::vector<std::vector<int>> LoadMapFromFile(const std::string& filePath)
	{
		// 检测合法性
		if (!CheckExtension(filePath,".csv"))
			throw std::runtime_error("Map File Path is Invalid! The Correct File Extensions is CSV!");
		std::ifstream mapFile(filePath);
		if(!mapFile.is_open())
			throw std::runtime_error("Failed to Open CSV File: " + filePath + "! Please Check Your Map File Path!");

		// 读取Map
		std::vector<std::vector<int>> grid;
		std::string line;
		
		while (std::getline(mapFile, line))
		{
			if (line.empty()) continue;

			std::stringstream ss(line);
			std::string cell;
			std::vector<int> row;

			while (std::getline(ss, cell, ','))
			{
				if (!cell.empty() && (cell[0] == ' ' || cell[0] == '\t'))
					cell.erase(0, cell.find_first_not_of(" \t"));

				if (!cell.empty())
					row.push_back(std::stoi(cell));
			}

			if (!row.empty())
				grid.push_back(std::move(row));
		}

		if (!CheckGrid(grid))
			throw std::runtime_error("The Grid from Map File is Invalid! Please Check Your Map Size! Path: " + filePath);
		return grid;
	}

	sf::Texture GenerateMap(const std::vector<std::vector<int>>& grid,
		const std::vector<sf::Texture>& textures, int tileSize)
	{
		// 检查网格合法性
		if (!CheckGrid(grid))
			throw std::runtime_error("Grid Size is Invalid!");

		// 生成地图
		const int rows = grid.size();
		const int cols = grid[0].size();
		const unsigned width = static_cast<unsigned>(cols * tileSize);
		const unsigned height = static_cast<unsigned>(rows * tileSize);

		sf::RenderTexture renderTexture(sf::Vector2u{ width, height });

		renderTexture.clear(sf::Color::Black);


		for (int y = 0; y < rows; ++y) {
			for (int x = 0; x < cols; ++x) {
				int id = grid[y][x];
				if (id < 0 || id >= textures.size())
					throw std::runtime_error("Grid Type is Invalid!");
				sf::Sprite sprite(textures[id]);
				sprite.setPosition({ (float)x * tileSize, (float)y * tileSize });
				renderTexture.draw(sprite);
			}
		}
		renderTexture.display();
		return renderTexture.getTexture();
	}

	/*
	* 主接口
	*/
	sf::Texture LoadMap(const std::vector<sf::Texture>& textures)
	{
		const Setting& GameSetting = Setting::getInstance();
		const std::string mapFile = GameSetting.getMapPath();
		const int tileSize = GameSetting.getTileSize();
		LOG_INFO("Loading Map...");
		std::vector<std::vector<int>> grid = LoadMapFromFile(mapFile);
		LOG_INFO("Load Grid Successfully!");
		sf::Texture Map = GenerateMap(grid, textures, tileSize);
		LOG_INFO("Load Map Successfully!");
		return Map;
	}
}