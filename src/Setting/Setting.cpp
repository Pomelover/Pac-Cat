#include "Setting/Setting.h"
#include "utils.h"
#include"Log/LogSystem.h"
#include<nlohmann/json.hpp>
#include<iostream>
#include<fstream>
#include <sstream>
#include <random>

/*
* LOAD FUNCTION
*/
using json = nlohmann::json;
Setting::Setting()
{
	const std::string settingPath = std::string(SettingPath);
	LOG_INFO("Loading Setting...");
	// 检查路径合法性
	if (!CheckExtension(settingPath, ".json"))
		throw std::runtime_error("Setting File Path is Invalid! The Correct File Extensions is JSON!");

	std::ifstream settingFile(settingPath);
	if (!settingFile.is_open())
		throw std::runtime_error("Failed to Open JSON File: " + settingPath + "! Please Check Your Setting File Path!");

	// 加载设置
	json settingJson;
	settingFile >> settingJson;

	// 加载地图文件名
	if (settingJson["Type"]["RandomMode"]) {
		const int RandomMapSize = settingJson["RandomMap"]["Size"].get<int>();
		const std::string RandomMapIndex = std::to_string(GetRandomInt(1, RandomMapSize));
		MapPath = settingJson["Path"]["RandomMapDir"] + "/" + settingJson["RandomMap"][RandomMapIndex];
	}
	else
	{
		MapPath = settingJson["Default"]["DefaultMap"].get<std::string>();
	}

	// 设置纹理路径
	TexturePath = settingJson["Path"]["TextureDir"].get<std::string>();

	// 得到素材TileSize
	TileSize = settingJson["Texture"]["TileSize"].get<int>();

	// 设置Player状态
	PlayerMaxHealth = settingJson["Player"]["MaxHealth"].get<int>();
	TargetScore = settingJson["Player"]["TargetScore"].get<int>();
	PlayerSpeed = settingJson["Player"]["Speed"].get<double>();
	PlayerCollisionRadius = settingJson["Player"]["CollisionRadius"].get<double>();
	PlayerCollectRadius = settingJson["Player"]["CollectRadius"].get<double>();

	// 设置网格更新参数
	GridCFG.coinInterval = settingJson["Grid"]["CoinInterval"].get<double>();
	GridCFG.coinSetInterval = settingJson["Grid"]["CoinSetAppearInterval"].get<double>();
	GridCFG.specialInterval = settingJson["Grid"]["SpecialAppearInterval"].get<double>();
	GridCFG.coinNumPerRound = settingJson["Grid"]["CoinNumPerRound"].get<int>();
	GridCFG.coinSetNumPerRound = settingJson["Grid"]["CoinSetNumPerRound"].get<int>();
	GridCFG.specialNumPerRound = settingJson["Grid"]["SpecialNumPerRound"].get<int>();

	// BUFF SETTING
	BuffDuration.Invincible = settingJson["BuffDuration"]["Invincible"].get<double>();
	BuffDuration.Counterattack = settingJson["BuffDuration"]["Counterattack"].get<double>();
	BuffDuration.DoubleMoney = settingJson["BuffDuration"]["DoubleMoney"].get<double>();
	BuffDuration.Shield = settingJson["BuffDuration"]["Shield"].get<double>();
	BuffDuration.SpeedUp = settingJson["BuffDuration"]["SpeedUp"].get<double>();
	BuffDuration.Sleep = settingJson["BuffDuration"]["Sleep"].get<double>();

	// SCORE SETTING
	ScoreSetting.Coin= settingJson["Score"]["Coin"].get<int>();
	ScoreSetting.CoinSet = settingJson["Score"]["CoinSet"].get<int>();
	ScoreSetting.Poison = settingJson["Score"]["Poison"].get<int>();

	// UI SETTING
	auto loadBarCFGFromJson = [&](BarCFG& barCFG, const std::string& name) -> void
		{
			barCFG.Cols = settingJson["UI"][name]["Cols"].get<int>();
			barCFG.Rows = settingJson["UI"][name]["Rows"].get<int>();
			barCFG.X = settingJson["UI"][name]["X"].get<double>();
			barCFG.Y = settingJson["UI"][name]["Y"].get<double>();
		};
	UI_TileSize = settingJson["UI"]["UI_TileSize"].get<int>();
	UI_Width= settingJson["UI"]["Width"].get<int>();
	UI_Height= settingJson["UI"]["Height"].get<int>();
	loadBarCFGFromJson(TargetBarCFG, "TargetBar");
	loadBarCFGFromJson(ScoreBarCFG, "ScoreBar");
	loadBarCFGFromJson(HealthBarCFG, "HealthBar");
	loadBarCFGFromJson(BuffBarCFG, "BuffBar");

    //ENEMY SETTING
    int EnemyTypeNum = settingJson["Enemy"]["Size"].get<int>();
    EnemySetting.resize(EnemyTypeNum);
    for (int id = 0; id < EnemyTypeNum; ++id)
    {
       std::string idStr = std::to_string(id);
       EnemySetting[id].Type = settingJson["Enemy"][idStr]["Type"];
       EnemySetting[id].Speed = settingJson["Enemy"][idStr]["Speed"].get<double>();
       EnemySetting[id].Attack = settingJson["Enemy"][idStr]["Attack"].get<int>();
       EnemySetting[id].RecoverTime = settingJson["Enemy"][idStr]["RecoverTime"].get<double>();
       EnemySetting[id].CollisionRadius = settingJson["Enemy"][idStr]["CollisionRadius"].get<double>();
       EnemySetting[id].AttackRadius = settingJson["Enemy"][idStr]["AttackRadius"].get<double>();
    }

	// 设置Setting状态，防止多次Load
	LOG_INFO("Setting Loaded Successfully!");
}

Setting& Setting::getInstance()
{
	static Setting setting;
	return setting;
}

BarCFG Setting::getBarCFG(BarClass barclass) const
{
	switch (barclass)
	{
	case BarClass::Target: return TargetBarCFG;
	case BarClass::Score: return ScoreBarCFG;
	case BarClass::Health: return HealthBarCFG;
	case BarClass::Buff: return BuffBarCFG;
	default:
		return BarCFG();
	}
	return BarCFG();
}

/*
* SET FUNCTION
*/
bool Setting::setMapPath(const std::string& newMapPath) {
	if (!CheckExtension(newMapPath, ".csv")) {
		LOG_ERROR("The New Map File is NOT CSV File! Failed to Set! Please Check Again!");
		return false;
	}
	if (!CheckPathExists(newMapPath)) {
		LOG_ERROR("Can't Find New Map File! Failed to Set! Please Check Again!");
		return false;
	}
	MapPath = newMapPath;
	return true;
}

bool Setting::setTexturesPath(const std::string& newTexturePath) {
	if (!CheckPathExists(newTexturePath)) {
		LOG_ERROR("Can't Find New Texture Dir! Failed to Set! Please Check Again!");
		return false;
	}
	TexturePath = newTexturePath;
	return true;
}
