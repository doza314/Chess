#pragma once

#include "labels.hpp"
#include <iostream>
#include <SFML/Graphics.hpp>

class button
{
    public:
        button(const std::string& label, sf::Vector2f pos, sf::Vector2f size, const actionType& act);
        ~button() = default;
        
        void drawSprite(sf::RenderWindow& win);

        void drawHoverBox(sf::RenderWindow& win);

        sf::FloatRect bounds();

        void press();
        
        void release();
   
        actionType returnAction();
        
        bool isactive();
        
        void setStartingColor(color& startingCol, color input);

        void toggle();
 
    private: 
        sf::RectangleShape hoverBox;
        bool active;
        actionType action;

        int pos[2]; 
        int width;
        int height; 

        bool onoff;
        
        sf::Texture buttonTexture;
        sf::Sprite buttonSprite;

        sf::Texture pressedTexture;
        sf::Sprite pressedSprite;        
};

