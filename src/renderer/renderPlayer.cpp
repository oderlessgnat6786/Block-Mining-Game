#include "renderPlayer.h"
#include <SFML/Graphics.hpp>
#include "entities/player.h"
#include "core/configParser.h"
#include "types/Direction.h"
// #include <cmath>
void renderPlayer(sf::RenderWindow &window, sf::Vector2f pos, int TILE_SIZE, sf::Sprite &sprite, Player &plr)
{
    sf::Vector2i animCoords = plr.getAnimationCoordinates();
    sprite.setTextureRect(sf::IntRect({animCoords.x * Engine_Constants::getTileSize(), animCoords.y * 2 * Engine_Constants::getTileSize()}, {Engine_Constants::getTileSize(), Engine_Constants::getTileSize() * 2}));
    sprite.setScale({(((plr.getDirection()) == Direction::LEFT) ? -1.f : 1.f), 1.f}); // flips if plr moves left
    float xpos = (plr.getDirection() == Direction::LEFT) ? pos.x + Engine_Constants::getTileSize() : pos.x;
    sprite.setPosition(sf::Vector2f(xpos, pos.y - Engine_Constants::getTileSize()));
    window.draw(sprite);
}
void renderOpticBlast(sf::RenderWindow &window, Player &plr,float timeSec)
{
    float t = (float)Engine_Constants::getTileSize();
    sf::Vector2i mining_block = plr.getMiningTargetPos();
    if (mining_block.x < 0 || mining_block.y < 0)
        return; // if no mining is taking place
    sf::Vector2f plr_pos = plr.getPos();
    sf::Vector2f eye_pos(((plr_pos.x + t * ((plr.getDirection() == Direction::LEFT) ? 0.39f : 0.58f))),(plr_pos.y - t) + (t * 2.f) * 0.21f);
    sf::Vector2f block_pos((mining_block.x+0.5)*t,(mining_block.y+0.5)*t);

    sf::Vector2f diff = block_pos - eye_pos;
    float len = std::hypot(diff.x,diff.y); // distance formula
    sf::Angle angle = sf::radians(std::atan2(diff.y,diff.x)); //find angle from (tan x) -> tan^-1 (y/x)

    float pulse = 1.f + 0.25f * std::sin(timeSec * 40.f);
    float outerW = 12.f * pulse;
    float innerW  = 4.f  * pulse;

    sf::RectangleShape outer_glow({len,outerW});
    outer_glow.setOrigin({0.f,outerW/2.f});
    outer_glow.setPosition(eye_pos);
    outer_glow.setRotation(angle);
    outer_glow.setFillColor(sf::Color(255, 35, 35, 115));
    window.draw(outer_glow);

    sf::RectangleShape inner_glow({ len, innerW });
    inner_glow.setOrigin({ 0.f, innerW / 2.f });
    inner_glow.setPosition(eye_pos);
    inner_glow.setRotation(angle);
    inner_glow.setFillColor(sf::Color(255, 225, 225, 245));
    window.draw(inner_glow);

    float eyeR = 7.f * pulse;
    sf::CircleShape eyeFlare(eyeR);
    eyeFlare.setOrigin({0,0});
    eyeFlare.setPosition(eye_pos);
    eyeFlare.setFillColor(sf::Color(255, 90, 90, 180));
    window.draw(eyeFlare);

    float hitR = 11.f * pulse;
    sf::CircleShape hitFlare(hitR);
    hitFlare.setOrigin({ hitR, hitR });
    hitFlare.setPosition(block_pos);
    hitFlare.setFillColor(sf::Color(255, 160, 80, 190));
    window.draw(hitFlare);

}