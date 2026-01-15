#include "labels.hpp"
#include "menu.hpp"
#include "button.hpp"
#include <memory>
#include <vector>
#include <string>
std::string menu::resDir = "res/";

menu::menu(const menuType& t)
: background(sf::Vector2f(600, 350))
{ 
  type = t;

  background.setFillColor(sf::Color(255, 255, 255, 128));
  background.setPosition(0, 0); 
  
  font.loadFromFile("res/ARCADECLASSIC.TTF");
  dims = {150.f, 50.f};
  
  switch(t)
  {
    case menuType::start:
    {
      winLabel = "CHESS";
      buttons.clear();
      buttons.emplace_back(std::make_unique<button>("multiplayer", sf::Vector2f{100.f, 175.f}, dims, actionType::multiscreen));
      buttons.emplace_back(std::make_unique<button>("singleplayer", sf::Vector2f{100.f, 100.f}, dims, actionType::startgame));
      break;
    }
    
    case menuType::multiplayer:
    {
      winLabel = "MULTIPLAYER";
      buttons.clear();
      buttons.emplace_back(std::make_unique<button>("lan", sf::Vector2f{100.f, 100.f}, dims, actionType::lanmenu));
      buttons.emplace_back(std::make_unique<button>("online", sf::Vector2f{100.f, 175.f}, dims, actionType::onlinemenu));
      break;
    }

    case menuType::pause:
    { 
      winLabel = "PAUSED";
      buttons.clear();
      buttons.emplace_back(std::make_unique<button>("resume", sf::Vector2f{100.f, 100.f}, dims, actionType::resume));
      buttons.emplace_back(std::make_unique<button>("main menu", sf::Vector2f{100.f, 175.f}, dims, actionType::restart));
      buttons.emplace_back(std::make_unique<button>("exit", sf::Vector2f{100.f, 250.f}, dims, actionType::exit));

      break;
    }

    case menuType::end:
    {
      winLabel = "GAME OVER";
      buttons.clear();
      buttons.emplace_back(std::make_unique<button>("main menu", sf::Vector2f{100.f, 100.f}, dims, actionType::restart));
      buttons.emplace_back(std::make_unique<button>("exit", sf::Vector2f{100.f, 175.f}, dims, actionType::exit));
      break;
    }
  }
}



actionType menu::run()
{
  sf::RenderWindow menuWindow(sf::VideoMode({600, 350}), winLabel);

  while(menuWindow.isOpen())
  {
    sf::Vector2i pixelPos = sf::Mouse::getPosition(menuWindow);
    sf::Vector2f worldPos = menuWindow.mapPixelToCoords(pixelPos);

    sf::Event event;
    while (menuWindow.pollEvent(event)) //event polling
    {
      if (event.type == sf::Event::Closed) {menuWindow.close();}
      
      if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) //left mouse press
      {
          for (auto& butt : buttons)
          {
            if (butt->bounds().contains(worldPos))
            {
              butt->press();
            }
          }
      }
      else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) //left mouse release
      {
          for (auto& butt: buttons)
          {
            if(butt->bounds().contains(worldPos) && butt->isactive())
            {
              butt->release();
              return butt->returnAction();
            }
            else
            {
              butt->release();
            }
          }
      }
    }

    menuWindow.clear();

    menuWindow.draw(background);

    for (auto& butt: buttons)
    {
      if(!sf::Mouse::isButtonPressed(sf::Mouse::Left) && butt->bounds().contains(worldPos)) //mouse not pressed, hovering
      {
        butt -> drawHoverBox(menuWindow);
      }
      butt -> drawSprite(menuWindow);
    }
    
    menuWindow.display();
  }
}