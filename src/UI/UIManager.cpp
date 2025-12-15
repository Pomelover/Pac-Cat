#include "Setting/Setting.h"
#include "UI/UIManager.h"

UIManager::UIManager()
{
	const Setting& setting = Setting::getInstance();
	TargetBar = Bar(setting.getBarCFG(BarClass::Target));
	ScoreBar = Bar(setting.getBarCFG(BarClass::Score));
	HealthBar = Bar(setting.getBarCFG(BarClass::Health));
	BuffBar = Bar(setting.getBarCFG(BarClass::Buff));
}

void UIManager::draw(sf::RenderTarget& target) const
{
	const sf::Texture& texture1 = TargetBar.GetTexture();
	sf::Sprite sprite1(texture1);
	sprite1.setPosition(TargetBar.GetPosition(-1, -1));
	target.draw(sprite1);
	const sf::Texture& texture2 = ScoreBar.GetTexture();
	sf::Sprite sprite2(texture2);
	sprite2.setPosition(ScoreBar.GetPosition(-1, -1));
	target.draw(sprite2);
	const sf::Texture& texture3 = HealthBar.GetTexture();
	sf::Sprite sprite3(texture3);
	sprite3.setPosition(HealthBar.GetPosition(-1, -1));
	target.draw(sprite3);
	const sf::Texture& texture4 = BuffBar.GetTexture();
	sf::Sprite sprite4(texture4);
	sprite4.setPosition(BuffBar.GetPosition(-1, -1));
	target.draw(sprite4);
	return;
}