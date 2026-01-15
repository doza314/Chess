#pragma once

#include "labels.hpp"
#include "button.hpp"
#include <iostream>
#include <string>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>

class menu
{
  public:
    menu(const menuType& t);
    ~menu() = default;

    actionType run();

  private:
    
    menuType type;

    std::string winLabel;

    static std::string resDir;

    sf::Font font;
    sf::Vector2f dims; //button dimensions

    sf::RectangleShape background;

    sf::Sprite logo;
    sf::Texture logoTexture; 
    
    sf::Sprite gameOver;
    sf::Texture gameOverTexture;

    std::vector<std::unique_ptr<button>> buttons;
}; 
