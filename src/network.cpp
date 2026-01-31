#include "network.hpp"
#include <SFML/Network.hpp>

void player::broadcast()
{
    auto a1 = sf::IpAddress::Broadcast;

    sf::IpAddress::getLocalAddress(Time timeout) 
}