/**
 * @file GoalPost.cpp
 * @author Charmi Koppolu
 *
 * Implementation of the GoalPost class
 */

#include "pch.h"
#include "GoalPost.h"
#include "Game.h"
#include "FootBall.h"
#include <cmath>

/// The image file used for the goalpost
const std::wstring GoalPostImageName = L"resources/images/goalpost.png";

/**
 * Constructor
 * @param game, filename: Game item and the goal post image filename
 */
GoalPost::GoalPost(Game* game, std::wstring filename) : Item(game, filename)
{
    mImage  = std::make_unique<wxImage>(filename, wxBITMAP_TYPE_PNG);
    mBitmap = std::make_unique<wxBitmap>(*mImage);

    if (!mBitmap || !mBitmap->IsOk())
    {
        wxLogError(L"Failed to load goalpost image: %s", GoalPostImageName.c_str());
    }
}

/**
 * Draw the goalpost
 * @param graphics: Device context to draw on
 */
void GoalPost::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    if (!mBitmap || !mBitmap->IsOk()) return;

    double w = mBitmap->GetWidth();
    double h = mBitmap->GetHeight();

    // Draw the goalpost
    graphics->DrawBitmap(*mBitmap,
                         GetX() - w / 2.0,
                         GetY() - h / 2.0,
                         w, h);

    // Message is drawn as a centered HUD overlay in GameView now
}

/**
 * Testing the item and goalpost collision
 * @param item: pointer to the test item
 * @return boolean: indicate if the item actually collides with the goal post
 */
bool GoalPost::CollisionTest(Item* item)
{
    if (!item || !mBitmap || !mBitmap->IsOk()) return false;

    // Goalpost geometry
    const double gx = GetX();
    const double gy = GetY();
    const double gw = mBitmap->GetWidth();
    const double gh = mBitmap->GetHeight();

    // --- Define a thin vertical rectangle for the pole (bottom half only) ---
    const double poleHalfW = std::max(4.0, gw * 0.025);   // narrower pole (2.5% width)
    const double poleLeft   = gx - poleHalfW;
    const double poleRight  = gx + poleHalfW;
    const double poleBottom = gy + gh / 2.0;              // bottom of image touches platform
    const double poleTop    = poleBottom - (gh * 0.55);   // bottom 55% of the goalpost


    // Football AABB
    const double fx = item->GetX();
    const double fy = item->GetY();
    const double bw = item->GetWidth();
    const double bh = item->GetHeight();
    const double bLeft   = fx - bw / 2.0;
    const double bRight  = fx + bw / 2.0;
    const double bTop    = fy - bh / 2.0;
    const double bBottom = fy + bh / 2.0;

    // Overlap test with the pole rectangle
    const bool overlapX = !(bRight < poleLeft || bLeft > poleRight);
    const bool overlapY = !(bBottom < poleTop || bTop > poleBottom);

    return overlapX && overlapY;
}

/**
 * Set the playing time
 * @param seconds: number of seconds that the player interact with the game
 */
void GoalPost::StartDisplayTimer(double seconds)
{
    mDisplayTimer = seconds;
}

/**
 * Update the state of the game at the goalpost
 * @param elapsed: number of seconds that the player interact with the game
 */
void GoalPost::Update(double elapsed)
{
    if (mTriggered && mDisplayTimer > 0)
    {
        mDisplayTimer -= elapsed;
        if (mDisplayTimer < 0)
            mDisplayTimer = 0;
    }
}