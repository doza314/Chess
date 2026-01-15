#pragma once

#include "labels.hpp"
#include <iostream>
#include <vector>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class piece
{
  public: 
  
    piece(pieceType p, std::vector<int> pos);
    ~piece() = default;

    sf::FloatRect bounds();

    void drawSprite(sf::RenderWindow& win);

    void drawMoves(sf::RenderWindow& win);

    void activate();

    bool isActive();

    void release();

    void toggle();

    bool toggled();

  private: 
    std::vector<std::vector<int>> moves; //{horizontal, vertical}
    
    std::vector<int> coords;
    
    sf::Vector2f sfcoords;

    std::vector<sf::Sprite> moveSprites;

    sf::Texture boxTexture;
    sf::Sprite boxSprite;

    color pieceColor;

    bool alive; 

    bool active;

    bool selected;

    sf::Texture pieceTexture;
    sf::Sprite pieceSprite;
    
    static std::string resDir;

    sf::Texture moveTexture;
};
