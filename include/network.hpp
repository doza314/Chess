#pragma once

#include <iostream>
#include <SFML/Network.hpp>
#include <vector>

class player
{
    public:
        player();
        ~player() = default;

    private:
        void broadcast();
    
};