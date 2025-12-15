#pragma once
#include<SFML/Graphics.hpp>

/*
* ÃüÁîÀà
*/
class Command
{
public:
	Command() = default;
	~Command() = default;

	virtual void execute() = 0;
};
class Pause
{

};
class Continue
{

};
class Start
{

};
class Reset
{

};
class Setting
{

};
/*
* °´Å¥Àà
*/
class Button
{
private:
	sf::Texture& texture;
	sf::Sprite sprite;
	Command* command;
public:
	void Onclick()
	{
		command->execute();
	}
};