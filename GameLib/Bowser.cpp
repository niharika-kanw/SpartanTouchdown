/**
 * @file Bowser.cpp
 * @author Trang Nguyen
 *
 * Implementation of the Bowser class
 */

#include "pch.h"
#include "Bowser.h"
#include "Game.h"
#include "Item.h"
#include "Fireball.h"

/// The image that bowser becomes when he gets killed
const std::wstring deathImg = L"resources/images/bowser_shell.png";
/// The image of bowser when he kicks the football
const std::wstring tiltedImg = L"resources/images/tiltedBowser.png";
/// The image of bowser's fireballs
const std::wstring FireballImg = L"resources/images/fireball.png";
/// The horizontal range bowser walks between
const double Domain = 120;
/// How often bowser creates a fireball in seconds
const double Frequency = 5;
/// Bowser's horizontal movement speed
const double Velocity = .5;

/**
 * Constructor
 * @param game Pointer to the game object
 * @param filename Bowser's image.
 */
Bowser::Bowser(Game* game, std::wstring filename) : Item(game, filename)
{
    mImage = std::make_unique<wxImage>(filename, wxBITMAP_TYPE_PNG);
    mBitmap = std::make_unique<wxBitmap>(*mImage);
    // Store original dimensions to maintain size consistency when swapping images
    mBaseW = mBitmap->GetWidth();
    mBaseH = mBitmap->GetHeight();
}

/**
 * Draw this Sparty
 * @param graphics Graphics context to draw on
 */
void Bowser::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    Item::Draw(graphics);
}

/**
 * Accept a visitor
 * @param visitor The visitor
 */
void Bowser::Accept(Visitor* visitor)
{
    visitor->VisitBowser(this);
}

void Bowser::XmlLoad(wxXmlNode* node)
{
    node->GetAttribute("y", "0").ToInt(&mGroundHeight);
    node->GetAttribute("x", "0").ToInt(&mBaseX);
    SetLocation(mBaseX, mGroundHeight);
}

/**
 * allows bowser to move along with the rest of the items on the screen
 * @param scroll the amount the screen is sliding when moving
 */
void Bowser::Scroll(double scroll)
{
    Item::Scroll(scroll);
    mBaseX += scroll;
}

/**
 * moves bowser about the screen
 * @param elapse the time since Update was last called
 */
void Bowser::Update(double elapse)
{
    // Check if dead (should not kick after death, but handle it anyway)
    if (mDead)
    {
        return;
    }

    // Breathe fire
    mFireballCountdown += elapse;
    if (mFireballCountdown >= Frequency)
    {
        mFireballCountdown = 0;

        auto fire = std::make_shared<Fireball>(GetGame(), FireballImg);
        fire->SetLocation(GetX(), GetY());
        GetGame()->Add(fire);
    }

    // Movement
    mOscillationCountdown += elapse;
    double theta = mOscillationCountdown * Velocity;

    SetLocation(mBaseX + Domain * sin(theta), mGroundHeight + -mAmplitude * abs(sin(10*theta)));

    if (theta >= 2 * M_PI)
    {
        mOscillationCountdown = 0;
    }
}

/**
 * bowser has died
 * @param dead true/false
 */
void Bowser::Died(bool dead)
{
    mImage = std::make_unique<wxImage>(deathImg, wxBITMAP_TYPE_PNG);
    mBitmap = std::make_unique<wxBitmap>(*mImage);
    mDead = dead;
}

/**
 * add his tilted image
 */
void Bowser::KickFootball()
{
    mImage = std::make_unique<wxImage>(tiltedImg, wxBITMAP_TYPE_PNG);
    mImage->Rescale(mBaseW, mBaseH, wxIMAGE_QUALITY_HIGH);
    mBitmap = std::make_unique<wxBitmap>(*mImage);
}

