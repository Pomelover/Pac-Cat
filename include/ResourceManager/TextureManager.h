#pragma once
#include<SFML/Graphics.hpp>
#include<vector>

namespace TexFileName
{
	/*
	* 定义纹理文件名
	*/
	extern const std::vector<std::string> MapBlocks;
	extern const std::string Player;
	extern const std::vector<std::string> Items;
	extern const std::vector<std::string> BarBlocks;
    extern const std::vector<std::string> Enemies;
}
class Setting;
class TextureManager
{
private:
	// 纹理存储
	std::vector<sf::Texture> MapBlockTextures;
	sf::Texture PlayerTexture;
	sf::Texture MapTexture;
	std::vector<sf::Texture> ItemTextures;
	std::vector<sf::Texture> BarBlockTextures;
	sf::Texture UIBackGround;
    std::vector<sf::Texture> EnemyTextures;

	TextureManager();
	TextureManager(const TextureManager& s) = delete;
	TextureManager(TextureManager&& s) = delete;

	TextureManager& operator =(const TextureManager& s) = delete;
	TextureManager& operator=(TextureManager&& s) = delete;

	// 加载纹理函数
	void LoadTextures();
	void LoadMapBlockTextures();
	void LoadMapTexture();
	void LoadPlayerTexture();
	void LoadItemTextures();
	void LoadBarBlockTextures();
	void LoadUIBackGround();
    void LoadEnemiesTexture();
public:
	static TextureManager& getInstance() {
		static TextureManager texManager;
		return texManager;
	}
	// GET
	const std::vector<sf::Texture>& getMapBlockTextures() const { return MapBlockTextures; }
	const sf::Texture& getMapBlockTexture(std::size_t index) const { return MapBlockTextures.at(index); }
	const sf::Texture& getMapTexture() const { return MapTexture; }
	const sf::Texture& getPlayerTexture() const { return PlayerTexture; }
	const std::vector<sf::Texture>& getItemTextures() const { return ItemTextures; }
	const sf::Texture& getItemTexture(std::size_t index) const { return ItemTextures.at(index); }
	const std::vector<sf::Texture>& getBarBlockTextures() const { return BarBlockTextures; }
	const sf::Texture& getUIBackGround() const { return UIBackGround; }
    const std::vector<sf::Texture>& getEnemyTextures() const { return EnemyTextures; }
};