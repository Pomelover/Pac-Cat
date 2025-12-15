#pragma once
#include"ResourceManager/GridManager.h"
#include"Setting/Setting.h"
/*
* BUFF 系统
*/
enum class BuffType {
	Invincible,      // 无敌
	Counterattack,   // 反击
	DoubleMoney,     // 翻倍金钱
	Shield,			 // 盾牌
	SpeedUp,         // 加速
	Sleep,			 // 睡眠
	SIZE,		     // 枚举数量
	None
};
struct Buff
{
	BuffType bufftype;
	double duration;
	Buff() :bufftype(BuffType::None), duration(0.0){}
	Buff(BuffType _bufftype, double _duration):bufftype(_bufftype),duration(_duration){}
};

inline int BuffType2Index(BuffType bufftype)
{
	switch (bufftype)
	{
	case BuffType::Invincible: return 0;
	case BuffType::Counterattack: return 1;
	case BuffType::DoubleMoney: return 2;
	case BuffType::Shield: return 3;
	case BuffType::SpeedUp: return 4;
	case BuffType::Sleep: return 5;
	default:
		return -1;
	}
}

inline BuffType Index2BuffType(int index)
{
	switch (index)
	{
	case 0: return BuffType::Invincible;
	case 1: return BuffType::Counterattack;
	case 2: return BuffType::DoubleMoney;
	case 3: return BuffType::Shield;
	case 4: return BuffType::SpeedUp;
	case 5: return BuffType::Sleep;
	default:
		return BuffType::None;
	}
}

inline BuffType CellType2BuffType(CellType celltype)
{
	switch (celltype)
	{
	case CellType::Potion:
		return BuffType::Invincible;
	case CellType::Sword:
		return BuffType::Counterattack;
	case CellType::GoldSand:
		return BuffType::DoubleMoney;
	case CellType::Shield:
		return BuffType::Shield;
	case CellType::Feather:
		return BuffType::SpeedUp;
	case CellType::Stone:
		return BuffType::Sleep;
	default:
		return BuffType::None;
	}
}

inline double GetBuffDuration(BuffDurationCFG buffDuration, BuffType bufftype)
{
	switch (bufftype)
	{
	case BuffType::Invincible: return buffDuration.Invincible;
	case BuffType::Counterattack: return buffDuration.Counterattack;
	case BuffType::DoubleMoney: return buffDuration.DoubleMoney;
	case BuffType::Shield: return buffDuration.Shield;
	case BuffType::SpeedUp: return buffDuration.SpeedUp;
	case BuffType::Sleep: return buffDuration.Sleep;
	default:
		return -1.0;
	}
}

