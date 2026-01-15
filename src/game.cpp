#include "labels.hpp"
#include "game.hpp"
#include "piece.hpp"
#include "menu.hpp"

#include <iostream>

game::game(const gameType& s_or_m, const color& colorInput)
{
    pieces.clear();
    startingColor = colorInput;
    initPieces();

    boardTexture.loadFromFile("res/board.png");
    boardSprite.setTexture(boardTexture);
    boardSprite.setPosition(sf::Vector2f({0, 0}));
}

void game::run()
{
    sf::RenderWindow gameWindow(sf::VideoMode({800, 800}), "CHESS");
    
    while(gameWindow.isOpen())
    {
        sf::Vector2i pixelPos = sf::Mouse::getPosition(gameWindow);
        sf::Vector2f worldPos = gameWindow.mapPixelToCoords(pixelPos);
        
        sf::Event event;
        while(gameWindow.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) {gameWindow.close();}
      
            if (event.type == sf::Event::MouseButtonPressed) //mouse press
            {
                if (event.mouseButton.button == sf::Mouse::Left) 
                {
                    for (auto& p : pieces)
                    {
                        if (p->bounds().contains(worldPos))
                        {
                            p->activate();
                        }   

                    }
                }
            }

            else if (event.type == sf::Event::MouseButtonReleased) //mouse release
            {
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    for (auto& p: pieces)
                    {
                        if(p->isActive() && p->bounds().contains(worldPos))
                        {
                            p->toggle();
                            p->release();
                        }
                        else 
                        {
                            p->release();       
                        }
                    }
                }
            }
        }
        gameWindow.clear(); 
        gameWindow.draw(boardSprite);

        for (auto& p: pieces)
        {
            if (p->toggled())
            {
                p->drawMoves(gameWindow);
            }
            p->drawSprite(gameWindow);
        }
         
    }

    
}









void game::initPieces() //initialize board pieces
{
    switch (startingColor)
    {
        case color::black:
        {
            for (int i = 1; i <= 6; i++) //initializing vector of pointers to piece objects
            {
                if (i == 1)
                {
                    for (int j = 1; j <= 8; j++) //Pawns
                    {
                        pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({7, j})));
                        pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({2, j})));
                    }
                }
                else if (i == 5 || i == 6) //Kings and Queens
                {
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({8, i - 1})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({1, i - 1})));
                }
                else if (i == 2) //Bishop
                {
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({8, 3})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({8, 6})));

                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({1, 3})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({1, 6})));
                }
                else if (i == 3) //Knight
                {
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({8, 2})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({8, 4})));

                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({1, 2})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({1, 4})));
                }
                else if (i == 4)
                {
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({8, 1})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({8, 8})));

                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({1, 1})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({1, 8})));
                }
            }
            break;
        }

        case color::white:
        {
            for (int i = 1; i <= 6; i++) //initializing vector of pointers to piece objects
            {
                if (i == 1)
                {
                    for (int j = 1; j <= 8; j++) //Pawns
                    {
                        pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({2, j})));
                        pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({7, j})));
                    }
                }
                else if (i == 5 || i == 6) //Kings and Queens
                {
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({1, i - 1})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({8, i - 1})));
                }
                else if (i == 2) //Bishop
                {
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({1, 3})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({1, 6})));

                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({8, 3})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({8, 6})));
                }
                else if (i == 3) //Knight
                {
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({1, 2})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({1, 4})));

                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({8, 2})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({8, 4})));
                }
                else if (i == 4)
                {
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({1, 1})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::black, std::vector<int>({1, 8})));

                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({8, 1})));
                    pieces.emplace_back(std::make_unique<piece>(i, color::white, std::vector<int>({8, 8})));
                }
            }
            break;
        }
    }
}