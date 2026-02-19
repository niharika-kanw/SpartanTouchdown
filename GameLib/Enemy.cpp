/**
 * @file Enemy.cpp
 * @author Trang Nguyen
 *
 * Implementation of the Enemy class
 */
#include "pch.h"
#include "Enemy.h"
#include "Game.h"
#include "Item.h"
#include "Platform.h"

/// How fast they jumps up and down
const double Velocity = 2;

/**
 * Constructor
 * @param game, filename: the game item and the filename of said enemy
 */
Enemy::Enemy(Game* game, std::wstring filename) : Item(game, filename)
{
    mImage = std::make_unique<wxImage>(filename, wxBITMAP_TYPE_PNG);
    mBitmap = std::make_unique<wxBitmap>(*mImage);
}

/**
 * Draw the according enemy image
 * @param graphics: the image that need to be drawn
 */
void Enemy::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    Item::Draw(graphics);
}

/**
 * Accept the type visitor
 * @param visitor: the visitor object
 */
void Enemy::Accept(Visitor* visitor)
{
    visitor->VisitEnemy(this);
}

/**
 * Update the enemy position
 * @param elapsed Time since last update in seconds
 */
void Enemy::Update(double elapsed)
{
    // I want to the enemy to follow the path abs(sin(t))
    mOscillationCountdown += elapsed;
    double theta = mOscillationCountdown * Velocity;

    SetLocation(GetX(), -mAmplitude * abs(sin(theta)) + mGroundHeight);

    if (theta >= 2 * M_PI)
    {
        mOscillationCountdown = 0;
    }
}

/**
 * Load this item from the XML file
 * @param node the node that's needed to load
 */
void Enemy::XmlLoad(wxXmlNode* node)
{
    Item::XmlLoad(node);

    node->GetAttribute("y", "0").ToInt(&mGroundHeight);
}
