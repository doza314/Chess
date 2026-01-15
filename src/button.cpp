#include "labels.hpp"
#include "button.hpp"

button::button(const std::string& label, sf::Vector2f pos, sf::Vector2f size, const actionType& act)
: hoverBox(size), active(false), onoff(false), action(act)
{
    hoverBox.setPosition(pos);
    hoverBox.setFillColor(sf::Color::Transparent);
    hoverBox.setOutlineColor(sf::Color::White);
    hoverBox.setOutlineThickness(3.f);

    buttonTexture.loadFromFile("res/" + label + ".png");   
    buttonSprite.setTexture(buttonTexture); 
    buttonSprite.setPosition(pos);

    pressedTexture.loadFromFile("res/" + label + " pressed.png");
    pressedSprite.setTexture(pressedTexture);
    pressedSprite.setPosition(pos);
};  


void button::drawSprite(sf::RenderWindow& win)
{
    if(active)
    {
        win.draw(pressedSprite);
    }
    else
    {
        win.draw(buttonSprite);
    }
};


void button::drawHoverBox(sf::RenderWindow& win)
{
    win.draw(hoverBox);
}


sf::FloatRect button::bounds()
{
    return buttonSprite.getGlobalBounds();
}


void button::press()
{
        active = true;
}

void button::release()
{
    active = false;
}

bool button::isactive()
{
    return active;
}

void button::toggle()
{
    onoff = !onoff;
};

actionType button::returnAction()
{
    return action;    
}

void button::setStartingColor(color& startingCol, color input)
{
    startingCol = input;
}
