#include "Character/Player.h"
#include "Setting/Setting.h"
#include "ResourceManager/TextureManager.h"
#include "Log/LogSystem.h"
#include <iostream>
void Player::SplitAnimation()
{
	Animations[PlayerState::Idle] = {
		sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(32, 0), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(64, 0), sf::Vector2i(32, 32)),
	};
	Animations[PlayerState::Walk] = {
		sf::IntRect(sf::Vector2i(0, 32), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(32, 32), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(64, 32), sf::Vector2i(32, 32)),
	};
	Animations[PlayerState::Run] = {
		sf::IntRect(sf::Vector2i(0, 64), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(32, 64), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(64, 64), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(64, 64), sf::Vector2i(32, 32)),
	};
	Animations[PlayerState::Sleep] = {
		sf::IntRect(sf::Vector2i(0, 96), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(32, 96), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(64, 96), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(96, 96), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(128, 96), sf::Vector2i(32, 32)),
	};
	Animations[PlayerState::Death] = {
		sf::IntRect(sf::Vector2i(0, 128), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(32, 128), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(64, 128), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(96, 128), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(128, 128), sf::Vector2i(32, 32)),
	};
	Animations[PlayerState::Win] = {
		sf::IntRect(sf::Vector2i(0, 160), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(32, 160), sf::Vector2i(32, 32)),
		sf::IntRect(sf::Vector2i(64, 160), sf::Vector2i(32, 32)),
	};
}

Movement Player::HandleKeyboardInput()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))  return Movement::Up;
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))  return Movement::Right;
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))  return Movement::Down;
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) return Movement::Left;
	return Movement::Stay;
}

void Player::CollectItems()
{
	const Setting& setting = Setting::getInstance();
	const int rows = GridMgr.rows(), cols = GridMgr.cols();
	int Left = std::max(static_cast<int>((X - CollectRadius) / TileSize), 0);
	int Right = std::min(static_cast<int>((X + CollectRadius) / TileSize), cols - 1);
	int Up = std::max(static_cast<int>((Y - CollectRadius) / TileSize), 0);
	int Down = std::min(static_cast<int>((Y + CollectRadius) / TileSize), rows - 1);
	for (int col = Left; col <= Right; ++col)
	{
		for (int row = Up; row <= Down; ++row)
		{
			CellType celltype = GridMgr.getCellType({ row,col });
			if (celltype == CellType::Empty or celltype == CellType::Wall) continue;
			auto [x, y] = GridPos2Coords({ row,col }, TileSize);
			double dist = std::sqrt((X - x) * (X - x) + (Y - y) * (Y - y));
			if (dist >= CollectRadius) continue;
			if (celltype == CellType::Coin) Score += ScoreSetting.Coin;
			else if (celltype == CellType::CoinSet) Score += ScoreSetting.CoinSet;
			else if (celltype == CellType::Poison) Score += ScoreSetting.Poison;
			else if (BuffTypes.count(celltype)) addBuff(celltype);
			else if (celltype == CellType::Medicine) CurHealth = (MaxHealth, CurHealth + 1);
			// TODO: Handle CellType::Plant
			GridMgr.eraseOccuipiedCell({ row,col });
		}
	}
}

Player::Player() :texture(TextureManager::getInstance().getPlayerTexture()), sprite(texture)
{ 
	// 得到设置实例
	const Setting& setting = Setting::getInstance();

	// 配置参数
	TileSize = setting.getTileSize();
	MaxHealth = setting.getPlayerMaxHealth();
	CurHealth = MaxHealth;
	Speed = setting.getPlayerSpeed();
	GridPos cell = GridMgr.randomEmptyCell();
	X = (cell.col + 0.5) * static_cast<double>(TileSize);
	Y = (cell.row + 0.5) * static_cast<double>(TileSize);
	State = PlayerState::Idle;
	CollsionRadius = setting.getPlayerCollisionRadius();
	CollectRadius = setting.getPlayerCollectRadius();
	BuffDuration = setting.getBuffDurationCFG();
	ScoreSetting = setting.getScoreCFG();

	for (int idx = 0; idx < static_cast<int>(BuffType::SIZE); ++idx)
	{
		BuffType bufftype = Index2BuffType(idx);
		Buffs[bufftype] = -1.0;
	}

	TargetScore = setting.getTargetScore();

	// 动画分帧
	SplitAnimation();

	sprite.setOrigin({ 16.f, 16.f });

	return;
}

void Player::draw(sf::RenderTarget& target)
{
	float x = static_cast<float>(X);
	float y = static_cast<float>(Y);
	sprite.setPosition(sf::Vector2f({ x,y }));
	target.draw(sprite);
}

void Player::update(double dt, sf::RenderTarget& target)
{
	// BUFF 更新
	for (int idx = 0; idx < static_cast<int>(BuffType::SIZE); ++idx)
	{
		BuffType bufftype = Index2BuffType(idx);
		if (Buffs[bufftype] >= 0) Buffs[bufftype] -= dt;
	}

	// 动画刷新
	RefreshTimer -= dt;
	if (RefreshTimer <= 0)
	{
		if (State == PlayerState::Sleep) FrameIndex = std::min(static_cast<int>(Animations[State].size()) - 1, FrameIndex + 1);
		else FrameIndex = (FrameIndex + 1) % (Animations[State].size());
		const auto& frames = Animations[State];
		sprite.setTextureRect(frames[FrameIndex]);
		RefreshTimer = RefreshInterval;
	}
    if (State == PlayerState::Death) return;
    // 判断是否死亡
    if (CurHealth < 0)
    {
        setState(PlayerState::Death);
        return;
    }
	if (State == PlayerState::Sleep) 
	{
		if (Buffs[BuffType::Sleep] <= 0.0) setState(PlayerState::Idle);
		return;
	}
	else if (Buffs[BuffType::Sleep] > 0.0)
	{	
		setState(PlayerState::Sleep);
		return;
	}

	// 处理移动
	Movement movement = HandleKeyboardInput();
	double velocity = Speed;
	if (movement == Movement::Stay) setState(PlayerState::Idle);
	else if (Buffs[BuffType::SpeedUp] >= 0.0) {
		velocity *= 2.0;
		setState(PlayerState::Run);
	}
	else
	{
		setState(PlayerState::Walk);
	}
	// 预计算移动后位置
	GridPos ForwardVec = Movement2ForwardVec(movement);

    if (movement == Movement::Left) sprite.setScale({ -1.0f,1.0f });
    else if (movement == Movement::Right) sprite.setScale({ 1.0f,1.0f });

	double NextX = X + velocity * static_cast<double>(ForwardVec.col) * dt;
	double NextY = Y + velocity * static_cast<double>(ForwardVec.row) * dt;

	if (IsValidMovement(GridMgr, NextX, NextY, CollsionRadius, ForwardVec, target))
	{
		X = NextX;
		Y = NextY;
	}
	CollectItems();
}

void Player::GetHurt(int Attack)
{
    if (Buffs[BuffType::Invincible] >= 0 or Buffs[BuffType::Counterattack] >= 0)
    {
        return;
    }
    CurHealth -= Attack;
    LOG_INFO("Cur Health: " + std::to_string(CurHealth));
}

bool Player::addBuff(CellType celltype)
{
	BuffType bufftype = CellType2BuffType(celltype);
	double duration = GetBuffDuration(BuffDuration, bufftype);
	int index = BuffType2Index(bufftype);
	if (index == -1)
	{
		LOG_ERROR("Character Can't Accept This Buff Type!");
		return false;
	}
	Buffs[bufftype] = duration;
	return true;;
}

void Player::setState(PlayerState state)
{
	if (State == state) return;
	State = state;
	FrameIndex = 0;
}
