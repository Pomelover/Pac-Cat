#pragma once
#include<SFML/Graphics.hpp>
#include"PathFinding/BaseSolver.h"
#include"Character/Player.h"

/*
* 敌人状态
*/
enum class EnemyState
{
    Idle,
    Appear,
    Death,
};
class Enemy
{
protected:
    // 网格信息
    GridManager& GridMgr = GridManager::getInstance();

	// 纹理信息
	const sf::Texture& Texture;
    sf::Sprite sprite;
	// 寻路算法
	Pathfinding::BaseSolver* PathFinding;
    double PathFindingTimer = 0;
    double PathFindingInterval = 0.2;
    // 基本设置
    double X = 0, Y = 0;
    double Speed = 0;
    int Attack = 0;
    GridPos ForwardVec{ 0,0 };
    GridPos LastMoveVec{ 0,0 };
    double RecoverInterval = 0;
    double RecoverTimer = 0;
    double RefreshInterval = 1.0 / 8;
    double RefreshTimer = 0;

	// 碰撞检测
    double CollisionRadius = 0;
    double AttackRadius = 0;

    // 动画分帧
    std::unordered_map<EnemyState, std::vector<sf::IntRect>> Animations;
    int FrameIndex = 0;
    EnemyState State;

    // Player
    Player& MainPlayer;

    /*
    * 寻路
    */
    void FindPlayer();

    /*
    * 攻击函数
    */
    bool CheckAttack();

    /*
    * 动画分帧函数
    */
    void SplitAnimation();

    /*
    * 设置状态
    */
    void SetState(EnemyState state);

    /*
    * 预计算碰撞检测
    */
    bool CanMoveForvard(double dt, sf::RenderTarget& target);

    /*
    * 格子中心
    */
    void SnapToTileCenter()
    {
        const int tileSize = Setting::getInstance().getTileSize();
        int col = static_cast<int>(X / tileSize);
        int row = static_cast<int>(Y / tileSize);

        X = (col + 0.5) * tileSize;
        Y = (row + 0.5) * tileSize;
    }

public:
    Enemy(const sf::Texture& texture, Player& player, Pathfinding::BaseSolver* solver = nullptr)
        :  Texture(texture), PathFinding(solver), MainPlayer(player), sprite(texture)
    {
        SplitAnimation();
        sprite.setOrigin({ 16.f, 16.f });
    }

    virtual void update(double dt, sf::RenderTarget& target) = 0;;
    virtual void draw(sf::RenderTarget& target) = 0;
    virtual ~Enemy() = default;
};
/*
* GREEN ENEMY
*/
class Green :public Enemy
{
public:
    Green(const sf::Texture& texture, Player& player, Pathfinding::BaseSolver* solver = nullptr);

    virtual void update(double dt, sf::RenderTarget& target) override;
    virtual void draw(sf::RenderTarget& target) override;
    virtual ~Green() = default;
};