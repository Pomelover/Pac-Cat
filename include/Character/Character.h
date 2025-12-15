#pragma once

#include<SFML/Graphics.hpp>
#include"GridPos.h"
class Player;
/*
* ½ÇÉ«»ùÀà
*/
class Character
{
public:
	Character() = default;
	virtual void draw(sf::RenderTarget& target) = 0;
	virtual void update(double dt, sf::RenderTarget& target) = 0;
	virtual ~Character() = default;
};
