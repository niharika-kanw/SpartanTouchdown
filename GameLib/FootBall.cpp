/**
 * @file FootBall.cpp
 * @author Trang Nguyen
 *
 * Implementation of the FootBall class
 */

#include "pch.h"
#include "FootBall.h"
#include "Game.h"
#include "Item.h"

/// The directory where the images are
const std::wstring ImageDir = L"resources/images/";
/// Football filename
const std::wstring FootBallImageName = ImageDir + L"footballMid.png";
/// The gravity component
const double Gravity = 1000;


/**
 * Constructor
 * @param game, filename: the game item and the filename of the football image
 */
FootBall::FootBall(Game *game, std::wstring filename) : Item(game, filename)
{
    // Load bitmaps once
    auto mid  = std::make_shared<wxBitmap>(ImageDir + L"footballMid.png",  wxBITMAP_TYPE_ANY);
    auto left = std::make_shared<wxBitmap>(ImageDir + L"footballLeft.png", wxBITMAP_TYPE_ANY);
    auto right= std::make_shared<wxBitmap>(ImageDir + L"footballRight.png",wxBITMAP_TYPE_ANY);

    if (!mid || !mid->IsOk() || !left || !left->IsOk() || !right || !right->IsOk())
    {
        wxLogError(L"Failed to load one or more football images");
    }

    mBitmapMid = mid;
    mBitmapLeft = left;
    mBitmapRight = right;
    mCurrentBitmap = mBitmapMid;

    mVelocityY = 0;       // Start with zero vertical velocity
    mIsOnGround = false;  // Allow gravity to act immediately
}

/**
 * Draw this football
 * @param graphics Device context to draw on
 */
void FootBall::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    if (!mCurrentBitmap || !mCurrentBitmap->IsOk()) return;

    double wid = mCurrentBitmap->GetWidth();
    double hit = mCurrentBitmap->GetHeight();
    graphics->DrawBitmap(*mCurrentBitmap,
                         GetX() - wid / 2,
                         GetY() - hit / 2,
                         wid, hit);

}

/**
 * Reset the velocity and the state of the ball
 */
void FootBall::Reset()
{
 mVelocityY = 0;
 mIsOnGround = false;

}

/**
 * Make the ball jump
 */
void FootBall::Jump ()
{
 if (mIsOnGround)
 {
  mVelocityY = mSpeed;
  mIsOnGround = false;
 }
}

/**
 * Update the ball frame by frame
 * @param elapsed: the amount of time that the ball moves
 */
void FootBall::Update(double elapsed)
{
    // Remember previous Y for swept collision tests
    mPrevY = GetY();
    // Apply gravity and calculate new position
    if (!mIsOnGround)
    {
        mVelocityY += Gravity * elapsed;
        SetLocation(GetX(), GetY() + mVelocityY * elapsed);
    }
}

/**
 * Changes the images of the football based on which way it is moving
 * @param scroll the direction the screen is scrolling
 */
void FootBall::Scroll(double scroll)
{
    const double deadzone = 1e-3;
    if (scroll < -deadzone)
    {
        // Moving right
        mFacing = +1;
        mCurrentBitmap = mBitmapRight;

        // Small bounce effect
        if (mIsOnGround)
        {
            mVelocityY = -200; // adjust this to control bounce height
            mIsOnGround = false;
        }
    }
    else if (scroll > deadzone)
    {
        // Moving left
        mFacing = -1;
        mCurrentBitmap = mBitmapLeft;

        // Small bounce effect
        if (mIsOnGround)
        {
            mVelocityY = -200; // small upward impulse
            mIsOnGround = false;
        }
    }
    else
    {
        // Idle - immediately return to middle image
        mFacing = 0;
        mCurrentBitmap = mBitmapMid;
    }
}