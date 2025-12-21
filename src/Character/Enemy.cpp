#include"Character/Enemy.h"
#include"utils.h"
#include"ResourceManager/TextureManager.h"
#include "Character/Player.h"
#include"Log/LogSystem.h"
/*
* ENEMY BASE CLASS
*/
bool Enemy::CheckAttack()
{
    auto [PlayerX, PlayerY] = MainPlayer.getPosition();
    return L2Distance(PlayerX, PlayerY, X, Y) <= AttackRadius;
}

bool Enemy::CanMoveForvard(double dt, sf::RenderTarget& target)
{
    double NextX = X + Speed * static_cast<double>(ForwardVec.col) * dt;
    double NextY = Y + Speed * static_cast<double>(ForwardVec.row) * dt;
    if (IsValidMovement(GridMgr, NextX, NextY, CollisionRadius, ForwardVec, target))
        return true;
    else return false;
}

void Enemy::SplitAnimation()
{
    Animations[EnemyState::Idle] = {
        sf::IntRect(sf::Vector2i(0, 32), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(32, 32), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(64, 32), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(96, 32), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(128, 32), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(160, 32), sf::Vector2i(32, 32)),
    };
    Animations[EnemyState::Appear] = {
        sf::IntRect(sf::Vector2i(0, 64), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(32, 64), sf::Vector2i(32, 32)),
    };
    Animations[EnemyState::Death] = {
        sf::IntRect(sf::Vector2i(0, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(32, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(64, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(96, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(128, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(160, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(192, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(224, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(256, 96), sf::Vector2i(32, 32)),
        sf::IntRect(sf::Vector2i(288, 96), sf::Vector2i(32, 32))
    };
}

void Enemy::SetState(EnemyState state)
{
    State = state;
    FrameIndex = 0;
}

void Enemy::FindPlayer()
{
    const int TileSize = Setting::getInstance().getTileSize();
    GridPos EnemyPos = Coords2GridPos(X, Y, TileSize);
    auto [PlayerX, PlayerY] = MainPlayer.getPosition();
    GridPos PlayerPos = Coords2GridPos(PlayerX, PlayerY, TileSize);

    Movement lastMove = Vec2Movement(LastMoveVec);
    ForwardVec = PathFinding->operator()(GridMgr.getGrid(), EnemyPos, PlayerPos, lastMove);
}
/*
* GREEN ENEMY
*/
Green::Green(const sf::Texture& texture, Player& player, Pathfinding::BaseSolver* solver): Enemy(texture,player,solver)
{
    const Setting& setting = Setting::getInstance();
    EnemyCFG GreenCFG = setting.getEnemyCFG(0);
    GridPos InitialPos = GridMgr.randomEmptyCell();
    X = (InitialPos.col + 0.5) * static_cast<double>(setting.getTileSize());
    Y = (InitialPos.row + 0.5) * static_cast<double>(setting.getTileSize());

    Speed = GreenCFG.Speed;
    Attack = GreenCFG.Attack;
    RecoverInterval = GreenCFG.RecoverTime;
    RecoverTimer = GreenCFG.RecoverTime;
    CollisionRadius = GreenCFG.CollisionRadius;
    AttackRadius = GreenCFG.AttackRadius;
    SetState(EnemyState::Idle);
    FindPlayer();
}

void Green::update(double dt, sf::RenderTarget& target)
{
    // ¶¯»­Ë¢ÐÂ
    RefreshTimer -= dt;
    if (RefreshTimer <= 0)
    {
        FrameIndex = (FrameIndex + 1) % (Animations[State].size());
        const auto& frames = Animations[State];
        sprite.setTextureRect(frames[FrameIndex]);
        RefreshTimer = RefreshInterval;
    }
    if (State == EnemyState::Death)
    {
        if (RecoverTimer >= 0)
        {
            RecoverTimer -= dt;
            return;
        }
        else
        {
            RecoverTimer = RecoverInterval;
            SetState(EnemyState::Idle);
            return;
        }
    }
    PathFindingTimer -= dt;
    if (CanMoveForvard(dt, target))
    {
        double NextX = X + Speed * static_cast<double>(ForwardVec.col) * dt;
        double NextY = Y + Speed * static_cast<double>(ForwardVec.row) * dt;
        LastMoveVec = ForwardVec;
        X = NextX, Y = NextY;
        if (PathFindingTimer <= 0)
        {
            SnapToTileCenter();
            FindPlayer();
            PathFindingTimer = PathFindingInterval;
        }
    }
    else
    {
        FindPlayer();
    }

    if (CheckAttack())
    {
        MainPlayer.GetHurt(Attack);
        SetState(EnemyState::Death);
    }
}

void Green::draw(sf::RenderTarget& target)
{
    float x = static_cast<float>(X);
    float y = static_cast<float>(Y);
    sprite.setPosition(sf::Vector2f({ x,y }));
    target.draw(sprite);
}