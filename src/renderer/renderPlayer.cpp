#include "renderPlayer.h"
#include <SFML/Graphics.hpp>
#include "entities/player.h"
#include "core/configParser.h"
#include "types/Direction.h"
//#include <cmath>
void renderPlayer(sf::RenderWindow& window, sf::Vector2f pos,int TILE_SIZE, sf::Sprite& sprite, Player& plr){
    sf::Vector2i animCoords = plr.getAnimationCoordinates();
    sprite.setTextureRect(sf::IntRect({animCoords.x*Engine_Constants::getTileSize(),animCoords.y*2*Engine_Constants::getTileSize()},{Engine_Constants::getTileSize(),Engine_Constants::getTileSize()*2}));
    sprite.setScale({(((plr.getDirection()) == Direction::LEFT) ? -1.f : 1.f),1.f}); //flips if plr moves left
    float xpos = (plr.getDirection() == Direction::LEFT)?pos.x+Engine_Constants::getTileSize():pos.x;
    sprite.setPosition(sf::Vector2f(xpos,pos.y-Engine_Constants::getTileSize()));
    window.draw(sprite);
}