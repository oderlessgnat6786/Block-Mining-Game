#pragma once
#include <SFML/Graphics.hpp>
#include "entities/player.h"
void renderPlayer(sf::RenderWindow& window, sf::Vector2f pos,int TILE_SIZE,sf::Sprite& sprite, Player& plr);