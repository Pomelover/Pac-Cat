#include"Character/EnemyManger.h"
#include"ResourceManager/TextureManager.h"
#include"Log/LogSystem.h"
#include"Character/Player.h"
#include"PathFinding/AStar.h"
EnemyManger::EnemyManger() :EnemyTextures(TextureManager::getInstance().getEnemyTextures())
{
    Solver = new Pathfinding::AStarSolver();
}

void EnemyManger::createEnemy(int id)
{
    switch (id)
    {
    case 0:
    {
        Enemy* GreenEnemy = new Green(EnemyTextures[id], Player::getInstance(), Solver);
        Enemies.push_back(GreenEnemy);
        break;
    }
    case 1:
    {
        Enemy* Orange = new Green(EnemyTextures[id], Player::getInstance(), Solver);
        Enemies.push_back(Orange);
        break;
    }
    default:
        LOG_ERROR("Wrong Enemy Type!")
    }
}

void EnemyManger::update(double dt, sf::RenderTarget& target)
{
    for (Enemy* Enemy : Enemies)
    {
        Enemy->update(dt,target);
    }
}

void EnemyManger::draw(sf::RenderTarget& target)
{
    for (Enemy* Enemy : Enemies)
    {
        Enemy->draw(target);
    }
}

EnemyManger::~EnemyManger()
{
    delete Solver;
    for (Enemy* e : Enemies)
        delete e;
}
