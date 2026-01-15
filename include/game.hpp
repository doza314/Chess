#pragma once

#include "labels.hpp"
#include <iostream>
#include <cmath>
#include <vector>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

class game
{
  public: 
    game(const gameType& s_or_m, const color& perspective);
    ~game() = default;

    void run();
    void initPieces();

  private: 
    std::array<std::array<int, 8>, 8> board; 
    std::vector<std::unique_ptr<piece>> pieces;
    
    int turn = 0; //White => Even, Black => Odd
    int dim = 8;
     
    sf::Texture boardTexture;
    sf::Sprite boardSprite;

    color startingColor = color::white;
};
