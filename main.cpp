#include <SFML/Graphics.hpp>
#include <optional>                 // 你用了 std::optional，需要这个
#include <iostream>

#include "ResourceManager/TextureManager.h"
#include "ResourceManager/GridManager.h"
#include "Setting/Setting.h"
#include"Character/Player.h"
#include "UI/UIManager.h"
#include"Character/EnemyManger.h"

int main()
{
    // 单例初始化
    Setting& GameSetting = Setting::getInstance();
    TextureManager& GameTextureManager = TextureManager::getInstance();
    GridManager& gridMgr = GridManager::getInstance();
    Player& player = Player::getInstance();
    UIManager& UIMgr = UIManager::getInstance();
    EnemyManger& EnemyMgr = EnemyManger::getInstance();

    EnemyMgr.createEnemy(0);
    // 地图纹理 & 窗口大小
    const sf::Texture& mapTexture = GameTextureManager.getMapTexture();
    const sf::Texture& UIBackGround = GameTextureManager.getUIBackGround();
    sf::Vector2u size = mapTexture.getSize();
    sf::Vector2u uiSize = UIBackGround.getSize();
    unsigned int width = size.x + uiSize.x;
    unsigned int height = size.y;
    std::cout << "Width:" << width << " Height:" << height << std::endl;
    sf::Sprite mapSprite(mapTexture);
    sf::Sprite uiSprite(UIBackGround);
    mapSprite.setPosition({ 0.f, 0.f });
    uiSprite.setPosition({ 800, 0. });
    uiSprite.setColor(sf::Color(0, 0, 247));

    sf::RenderWindow window(sf::VideoMode({ width, height }), "PacMan");
    window.setFramerateLimit(60);
    sf::Clock clock;
    const int tileSize = 32;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if (event->is<sf::Event::KeyPressed>() &&
                event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Escape)
            {
                window.close();
            }
        }
        float dt = clock.restart().asSeconds();
        gridMgr.updateGrid(dt);

        window.clear();
        window.draw(mapSprite); 
        window.draw(uiSprite); 
        gridMgr.drawItems(window);
        player.update(dt,window);
        player.draw(window);
        UIMgr.draw(window);
        EnemyMgr.update(dt, window);
        EnemyMgr.draw(window);
        window.display();
    }

    return 0;
}
