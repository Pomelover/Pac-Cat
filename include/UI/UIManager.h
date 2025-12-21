#pragma once
#include<SFML/Graphics.hpp>

class UIManager
{
private:
	UIManager();
	UIManager(const UIManager& s) = delete;
	UIManager(UIManager&& s) = delete;

	UIManager& operator =(const UIManager& s) = delete;
	UIManager& operator=(UIManager&& s) = delete;
public:
	static UIManager& getInstance() {
		static UIManager UIMgr;
		return UIMgr;
	}

	void draw(sf::RenderTarget& target) const;
};