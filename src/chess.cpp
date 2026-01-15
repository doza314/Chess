#include "labels.hpp"
#include "game.hpp"
#include "piece.hpp"
#include "menu.hpp"
#include "button.hpp"
#include <iostream>
#include <filesystem>

int main()
{
    color startngColor;

    //std::cout << std::filesystem::current_path() << "\n"; 

    menu mainMenu(menuType::start); 
    menu P(menuType::pause);
    menu E(menuType::end);
 
    actionType gameType = mainMenu.run();
    
    game G(gameType);
    
    while (true)
    {
        G.run();
        
    } 
    return 0;
}