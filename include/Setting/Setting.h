#pragma once
#include<string>
#include <string_view> 
#include<vector>

struct GridUpdateCFG {
	double coinInterval = 0.0;
	double coinSetInterval = 0.0;
	double specialInterval = 0.0;
	int coinNumPerRound = 0;
	int coinSetNumPerRound = 0;
	int specialNumPerRound = 0;
};

struct BuffDurationCFG {
	double Invincible = 0.0;
	double Counterattack = 0.0;
	double DoubleMoney = 0.0;
	double Shield = 0.0;
	double SpeedUp = 0.0;
	double Sleep = 0.0;
};

struct ScoreCFG {
	int Coin = 0;
	int CoinSet = 0;
	int Poison = 0;
};

struct BarCFG {
	int Rows = 0, Cols = 0;
	double X = 0.0, Y = 0.0;
};

struct EnemyCFG
{
    std::string Type;
    double Speed;
    int Attack;
    double RecoverTime;
    double CollisionRadius;
    double AttackRadius;
};
enum class BarClass
{
	Target,
	Score,
	Health,
	Buff
};
class Setting
{
private:
	constexpr static std::string_view SettingPath = "Assets/Setting/setting.json";

	// 路径设置
	std::string MapPath;
	std::string TexturePath;

	// Player设置
	int PlayerMaxHealth = 0;
	int TargetScore = 0;
	double PlayerSpeed = 0.0;
	double PlayerCollisionRadius = 0.0;
	double PlayerCollectRadius = 0.0;

	// TileSize 不可修改
	int TileSize;

	// 网格更新参数配置
	GridUpdateCFG GridCFG;

	// BUFF SETTING
	BuffDurationCFG BuffDuration;

	// SCORE SETTING
	ScoreCFG ScoreSetting;

	// UI SETTING
	int UI_TileSize;
	int UI_Width;
	int UI_Height;
	BarCFG TargetBarCFG;
	BarCFG ScoreBarCFG;
	BarCFG HealthBarCFG;
	BarCFG BuffBarCFG;

    // ENEMY SETTING
    std::vector<EnemyCFG> EnemySetting;

	Setting();
	Setting(const Setting& s) = delete;
	Setting(Setting&& s) = delete;

	Setting& operator =(const Setting& s) = delete;
	Setting& operator=(Setting&& s) = delete;
public:
	static Setting& getInstance();

	// GET
	std::string getMapPath() const { return MapPath; }
	std::string getTexturesPath() const { return TexturePath; }
	int getTileSize() const { return TileSize; }
	int getPlayerMaxHealth() const { return PlayerMaxHealth; }
	int getTargetScore() const { return TargetScore; }
	double getPlayerSpeed() const { return PlayerSpeed; }
	GridUpdateCFG getGridUpdateCFG() const { return GridCFG; }
	double getPlayerCollisionRadius() const{ return PlayerCollisionRadius; }
	double getPlayerCollectRadius() const { return PlayerCollectRadius; }
	BuffDurationCFG getBuffDurationCFG() const { return BuffDuration; }
	ScoreCFG getScoreCFG() const{ return ScoreSetting; }
	BarCFG getBarCFG(BarClass barclass) const;
    EnemyCFG getEnemyCFG(int id) const { return EnemySetting[id]; }
	int getUITileSize() const { return UI_TileSize; }
	int getUIWidth() const { return UI_Width; }
	int getUIHeight() const { return UI_Height; }
	
	// SET
	bool setMapPath(const std::string& newMapPath);
	bool setTexturesPath(const std::string& newTexturePath);
};