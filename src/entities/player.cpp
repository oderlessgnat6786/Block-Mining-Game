#include "player.h"
#include <SFML/Graphics.hpp>
#include "core/configParser.h"
#include "physics/unitConverter.h"
#include <cmath>
#include "types/BlockID.h"
#include "world/chunk.h"
#include "blocks/BlockRegistry.h"
#include "blocks/block.h"
#include "types/Direction.h"

Player::Player(sf::Vector2i spawnPos, int hp, float speed, float jumpPower, float miningSpeed)
{

    ActiveMine.mining = false;
    ActiveMine.targetPos = sf::Vector2i(-1, -1);
    ActiveMine.damage = 0.f;
    ActiveMine.durability = 100.f;

    this->animFrame = 0;
    this->animRow = 0;
    this->animFrameTimer = 0;

    this->miningSpeed = miningSpeed;
    this->speed = convertToBlockUnits(speed);
    blockPos = spawnPos;
    this->hp = hp;
    pos = sf::Vector2f({(float)blockPos.x * Engine_Constants::getTileSize(), (float)blockPos.y * Engine_Constants::getTileSize()});
    this->jumpPower = std::sqrt(2 * Engine_Constants::getGravity() * convertToBlockUnits(jumpPower));
    onGround = true;
}

void Player::updateAnim(float dt)
{
    int prevRow = animRow;
    sf::Vector2f vel = this->getVelocity();

    if (vel.x > 0.f)
        direction = Direction::RIGHT;
    else if (vel.x < 0.f)
        direction = Direction::LEFT;
    else if (getGrounded())
        direction = Direction::NONE;

    if (!getGrounded() && vel.x == 0.f)
        animRow = 2; // jump (from idle)
    else if (getGrounded() && vel.x == 0.f)
        animRow = 0; // idle
    else if (getGrounded())
        animRow = 1; // walk

    if (prevRow != animRow)
    {
        animFrame = 0;       // restarts the animation frame
        animFrameTimer = 0.; // resets the frame timer
    } /*else if (!getGrounded() && animRow == 1)
    {
        animFrame = 3; // wide stride pose from walk_row.png
        animFrameTimer = 0.f;
    }*/
    else
    {
        float frameDur = 1.f / (float)(Engine_Constants::getAnimFrameRate());
        animFrameTimer += (this->getGrounded()) ? dt : 0;
        if (animFrameTimer >= frameDur)
        {
            animFrameTimer -= frameDur;
            animFrame = (animFrame + 1) % Engine_Constants::getAnimFrameRate(); // advances the frame or resets to 0 if animation is completed
        }
    }
}

sf::Vector2i Player::getBlockPos()
{
    return blockPos;
}

void Player::setVelocity_X(float x)
{
    this->velocity.x = x;
}

float Player::getSpeed()
{
    return speed;
}

void Player::setVelocity_Y(float y)
{
    velocity.y = y;
}

sf::Vector2f Player::getPos()
{
    return pos;
}

sf::Vector2f Player::getVelocity()
{
    return velocity;
}

sf::Vector2i Player::getMiningTargetPos()
{
    return ActiveMine.targetPos;
}

float Player::getMiningSpeed()
{
    return miningSpeed;
}

float Player::getMiningProgress()
{
    if (ActiveMine.durability <= 0.f)
        return 0.f;
    return (ActiveMine.damage / ActiveMine.durability);
}

void Player::setMiningSpeed(float miningSpeed)
{
    this->miningSpeed = miningSpeed;
}

bool Player::isMining()
{
    return ActiveMine.mining;
}

sf::Vector2i Player::getAnimationCoordinates()
{
    return sf::Vector2i(animFrame, animRow);
}

void Player::mine(sf::Vector2i pos, Chunk &chunk, const BlockRegistry &registry, float dt)
{
    BlockID id = chunk.getBlock(pos.y, pos.x);

    if (ActiveMine.targetPos != pos)
    {
        resetMining();
    }

    if (id != BlockID::AIR && id != BlockID::NONE && id != BlockID::BARRIER)
    {
        ActiveMine.mining = true;
        ActiveMine.targetPos = pos;
        const Block &block = registry.getBlockDefinition(id);
        ActiveMine.durability = block.getDurability();
        ActiveMine.damage += miningSpeed * dt;

        if (ActiveMine.damage >= ActiveMine.durability)
        {
            chunk.setBlock(pos.y, pos.x, BlockID::AIR);
            resetMining();
        }
    }
}

void Player::resetMining()
{
    ActiveMine.mining = false;
    ActiveMine.targetPos = sf::Vector2i(-1, -1);
    ActiveMine.damage = 0.f;
    ActiveMine.durability = 100.f;
}

float Player::getJumpPower()
{
    return jumpPower;
}

void Player::setGrounded(bool val)
{
    this->onGround = val;
}

bool Player::getGrounded()
{
    return onGround;
}

void Player::setVelocity(sf::Vector2f velocity)
{
    this->velocity = velocity;
}

void Player::setDirection(Direction direction)
{
    this->direction = direction;
}

Direction Player::getDirection()
{
    return direction;
}

void Player::updatePos(sf::Vector2f pos)
{
    this->pos = pos;
    blockPos = sf::Vector2i({(int)std::floor(pos.x / Engine_Constants::getTileSize()), (int)std::floor(pos.y / Engine_Constants::getTileSize())});
}

int Player::getHealth()
{
    return hp;
}