#pragma once
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <random>
#include <filesystem>
#include <math.h>
#include<vector>
#include "Character/Character.h"
#include "ResourceManager/GridManager.h"
#include"Setting/Setting.h"

/*
* 获取当前系统时间
* 输出： 格式化时间字符串
*/
inline std::string GetCurTime()
{
    using namespace std::chrono;

    auto now = system_clock::now();
    std::time_t t = system_clock::to_time_t(now);

    std::tm tm{};
    localtime_s(&tm, &t);   // Windows
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}
/*
* 检查文件扩展名
* 输入： 文件名 与 期望扩展名
* 输出： 布尔值
*/
inline bool CheckExtension(const std::string& filename, const std::string& extension)
{
    std::filesystem::path path(filename);
    if (path.extension().string() != extension)
        return false;
    return true;
}
/*
* 检查路径是否存在
* 输入： 文件名 与 期望扩展名
* 输出： 布尔值
*/
inline bool CheckPathExists(const std::string& path)
{
    return std::filesystem::exists(path);
}
/*
* 生成随机整数
* 输入： MIN 与 MAX (n)
* 输出： [MIN, MAX]内随机整数
*/
inline int GetRandomInt(int min, int max)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(min, max);

    return dist(gen);
}
inline std::vector<int> GetRandomInt(int min, int max, int n)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(min, max);

    std::vector<int> result;
    result.reserve(n);
    for (int i = 0; i < n; ++i) {
        result.push_back(dist(gen));
    }
    return result;
}
/*
* 预计算合法移动
* 目前全部用的圆形碰撞体
*/
inline bool IsValidMovement(const GridManager& GridMgr,
    double centerX,
    double centerY,
    double CollisionRadius,
    GridPos dir,
    sf::RenderTarget& target)
{
    const int tileSize = Setting::getInstance().getTileSize();
    double probeX = centerX + static_cast<double>(dir.col) * CollisionRadius;
    double probeY = centerY + static_cast<double>(dir.row) * CollisionRadius;

    // 调试所用圆形
    sf::CircleShape circle(static_cast<float>(CollisionRadius/2.0));
    circle.setFillColor(sf::Color::Yellow);
    circle.setOrigin({ circle.getRadius(), circle.getRadius() });
    circle.setPosition({ static_cast<float>(probeX), static_cast<float>(probeY) });
    target.draw(circle);

    // 检测碰撞点网格
    GridPos NextPos = Coords2GridPos(probeX, probeY, tileSize);
    if (GridMgr.getCellType(NextPos) == CellType::Wall)
        return false;

    return true;
}
/*
* 计算距离
*/
inline double L2Distance(double x1, double y1, double x2, double y2)
{
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

