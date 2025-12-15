#include"ResourceManager/TextureManager.h"
#include"Setting/Setting.h"
#include"Log/LogSystem.h"
#include"ResourceManager/Map.h"
#include <string>
#include <stdexcept>
#include<iostream>

namespace TexFileName
{
	/*
	* 定义纹理文件名
	*/
	const std::vector<std::string> MapBlocks = {
		"Map/Empty.png",
		"Map/HorizontalWall.png",
		"Map/VerticalWall.png",
		"Map/LUCorner.png",
		"Map/LDCorner.png",
		"Map/RUCorner.png",
		"Map/RDCorner.png",
        "Map/TCorner1.png",
        "Map/TCorner2.png",
        "Map/TCorner3.png",
        "Map/TCorner4.png",
	};

	const std::string Player = "Player/PlayerSheet.png";

	const std::vector<std::string> Items = {
		"Items/Coin.png",
		"Items/CoinSet.png",
		"Items/Potion.png",
		"Items/Sword.png",
		"Items/GoldSand.png",
		"Items/Shield.png",
		"Items/Feather.png",
		"Items/Medicine.png",
		"Items/Stone.png",
		"Items/Plant.png",
		"Items/Poison.png",
	};

	const std::vector<std::string> BarBlocks = {
		"UI/Component/BarBlocks/LUBlock.png",
		"UI/Component/BarBlocks/UpBlock.png",
		"UI/Component/BarBlocks/RUBlock.png",
		"UI/Component/BarBlocks/LeftBlock.png",
		"UI/Component/BarBlocks/MiddleBlock.png",
		"UI/Component/BarBlocks/RightBlock.png",
		"UI/Component/BarBlocks/LDBlock.png",
		"UI/Component/BarBlocks/DownBlock.png",
		"UI/Component/BarBlocks/RDBlock.png",
	};

    const std::vector<std::string> Enemies = {
        "Enemies/Green.png",
        "Enemies/Orange.png"
    };
}

TextureManager::TextureManager()
{
	LoadTextures();
}
/*
* 辅助函数
*/
void TextureManager::LoadTextures()
{
	LOG_INFO("Load Textures...");
	LoadMapBlockTextures();
	LOG_INFO("Load Map Blcok Textures Successfully!");
	LoadMapTexture();
	LoadPlayerTexture();
	LOG_INFO("Load Player Textures Successfully!");
	LoadItemTextures();
	LOG_INFO("Load Items Textures Successfully!");
	LoadBarBlockTextures();
	LOG_INFO("Load Bar Block Textures Successfully!");
	LoadUIBackGround();
	LOG_INFO("Load UI BackGround Successfully!");
    LoadEnemiesTexture();
    LOG_INFO("Load Enemy Textures Successfully!");
}

void TextureManager::LoadMapBlockTextures()
{
    const std::string textureDir = Setting::getInstance().getTexturesPath();
	const std::vector<std::string>& mapFiles = TexFileName::MapBlocks;
	MapBlockTextures.reserve(mapFiles.size());

	for (int i = 0; i < mapFiles.size(); ++i) {
		const std::string filename = textureDir + '/' + mapFiles[i];
		sf::Texture tex;
		if (!tex.loadFromFile(filename)) {
			throw std::runtime_error("Map Textures Load Failed! Path: " + filename);
		}
		MapBlockTextures.push_back(std::move(tex));
	}

}
void TextureManager::LoadMapTexture()
{
	MapTexture= Map::LoadMap(MapBlockTextures);
}

void TextureManager::LoadPlayerTexture()
{
    const std::string textureDir = Setting::getInstance().getTexturesPath();
	const std::string& playerFile = textureDir + '/' + TexFileName::Player;
	if (!PlayerTexture.loadFromFile(playerFile)) {
		throw std::runtime_error("Player Texture Load Failed! Path: " + playerFile);
	}
}

void TextureManager::LoadItemTextures()
{
    const std::string textureDir = Setting::getInstance().getTexturesPath();
	const std::vector<std::string>& itemFiles = TexFileName::Items;
    ItemTextures.reserve(itemFiles.size());

	for (int i = 0; i < itemFiles.size(); ++i) {
		const std::string filename = textureDir + '/' + itemFiles[i];
		sf::Texture tex;
		if (!tex.loadFromFile(filename)) {
			throw std::runtime_error("Map Textures Load Failed! Path: " + filename);
		}
		ItemTextures.push_back(std::move(tex));
	}
}

void TextureManager::LoadBarBlockTextures()
{
    const std::string textureDir = Setting::getInstance().getTexturesPath();
	const std::vector<std::string>& barBlockFiles = TexFileName::BarBlocks;
    BarBlockTextures.reserve(barBlockFiles.size());

	for (int i = 0; i < barBlockFiles.size(); ++i) {
		const std::string filename = textureDir + '/' + barBlockFiles[i];
		sf::Texture tex;
		if (!tex.loadFromFile(filename)) {
			throw std::runtime_error("Map Textures Load Failed! Path: " + filename);
		}
		BarBlockTextures.push_back(std::move(tex));
	}
}

void TextureManager::LoadUIBackGround()
{
	const Setting& setting = Setting::getInstance();
	const int Width = setting.getUIWidth(), Height = setting.getUIHeight();
	const int UI_TileSize = setting.getTileSize();
	int rows = Height / UI_TileSize, cols = Width / UI_TileSize;
	std::vector<std::vector<int>> UIGrid(rows, std::vector<int>(cols, 0));
	UIBackGround = Map::GenerateMap(UIGrid, MapBlockTextures, setting.getTileSize());
}

void TextureManager::LoadEnemiesTexture()
{
    const std::string textureDir = Setting::getInstance().getTexturesPath();
    const std::vector<std::string>& enemiesFiles = TexFileName::Enemies;
    EnemyTextures.reserve(enemiesFiles.size());

    for (int i = 0; i < enemiesFiles.size(); ++i) {
        const std::string filename = textureDir + '/' + enemiesFiles[i];
        sf::Texture tex;
        if (!tex.loadFromFile(filename)) {
            throw std::runtime_error("Map Textures Load Failed! Path: " + filename);
        }
        EnemyTextures.push_back(std::move(tex));
    }
}

