#pragma once

#include<SFML/Graphics.hpp>
#include<iostream>
#include "Setting/Setting.h"
/*
* Bar
*/
class Bar
{
private:
	double X, Y;
	int Rows, Cols;
	sf::Texture Texture;
	sf::Texture LoadTexture(int _r, int _c);
public:
	Bar();
	Bar(double x, double y, int rows, int cols);
	Bar(BarCFG barCFG);
	sf::Vector2f GetPosition(int col, int row) const;
	const sf::Texture& GetTexture() const { return Texture; }
	~Bar() = default;
};