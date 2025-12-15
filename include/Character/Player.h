#pragma once
#include"Character/Character.h"
#include"Character/Buff.h"
#include"GridPos.h"
#include<ResourceManager/GridManager.h>
#include<vector>
#include<iostream>

/*
* 玩家状态
*/
enum class PlayerState
{
	Idle,
	Walk,
	Run,
	Sleep,
	Win,
	Death
};

/*
* 玩家类
*/
class Player : public Character
{
private:
	// 网格信息
	GridManager& GridMgr = GridManager::getInstance();

	// 纹理
	const sf::Texture& texture;
	sf::Sprite sprite;

	// TILE SIZE 不可修改
	int TileSize;

	// 角色设定
	int MaxHealth;
	int CurHealth;
	double X, Y;
	PlayerState State;
	std::unordered_map<BuffType, double> Buffs;
	int Score = 0;
	int TargetScore = 0;
	double Speed;
	double CollsionRadius;
	double CollectRadius;

	// 动画分帧
	std::unordered_map<PlayerState, std::vector<sf::IntRect>> Animations;
	int FrameIndex = 0;

	// 固定刷新率
	const double RefreshInterval = 1.0 / 8;
	double RefreshTimer = RefreshInterval;

	// 其它设置
	BuffDurationCFG BuffDuration;
	ScoreCFG ScoreSetting;

	// 私有辅助函数
	void SplitAnimation();
	Movement HandleKeyboardInput();
	void CollectItems();
	bool addBuff(CellType celltype);
	void setState(PlayerState state);

	// BUFF
	std::unordered_set<CellType> BuffTypes{
		CellType::Potion,
		CellType::Sword,
		CellType::GoldSand,
		CellType::Shield,
		CellType::Feather,
		CellType::Stone
	};

	// 实现单例模式
	Player();
	Player(const Player& s) = delete;
	Player(Player&& s) = delete;

	Player& operator =(const Player& s) = delete;
	Player& operator=(Player&& s) = delete;

public:
	// 单例模式
	static Player& getInstance() {
		static Player player;
		return player;
	}

	// 更新函数
	virtual void draw(sf::RenderTarget& target) override;
	virtual void update(double dt, sf::RenderTarget& target) override;

	// GET
	const sf::Texture& getTexture() const { return texture; }
	int getMaxHealth() const { return MaxHealth; }
	int getCurHealth() const { return CurHealth; }
	PlayerState getPlayerState() const { return State; }
	std::pair<double, double> getPosition() const { return { X,Y }; }

    // 受伤
    void GetHurt(int Attack);
	// 析构函数
	virtual ~Player() = default;
};