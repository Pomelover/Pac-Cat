#pragma once
#include"Character/Enemy.h"

class EnemyManger
{
private:
    const std::vector<sf::Texture>& EnemyTextures;
    std::vector<Enemy*> Enemies;
    Pathfinding::BaseSolver* Solver;

    // 实现单例模式
    EnemyManger();
    EnemyManger(const EnemyManger& s) = delete;
    EnemyManger(EnemyManger&& s) = delete;

    EnemyManger& operator =(const EnemyManger& s) = delete;
    EnemyManger& operator=(EnemyManger&& s) = delete;
public:
    static EnemyManger& getInstance()
    {
        static EnemyManger EnemyMgr;
        return EnemyMgr;
    }
    void createEnemy(int id);
    void update(double dt, sf::RenderTarget& target);
    void draw(sf::RenderTarget& target);
    ~EnemyManger();
};