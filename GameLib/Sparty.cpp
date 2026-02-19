/**
 * @file Sparty.cpp
 * @author Trang Nguyen
 *
 * Implementation of class Sparty
 */
#include "pch.h"
#include "Sparty.h"

#include "CoinVisitor.h"
#include "Game.h"
#include "Item.h"

/// Speed at which the "Power Up!" message floats up
const double PowerUpSpeed = 600;
/// Font size for the "Power Up!" text
const int PowerUpFontSize = 30;


/**
 * Constructor
 * @param game Pointer to the game object
 * @param filename The image file used to draw Sparty
 */
Sparty::Sparty(Game* game, std::wstring filename) : Item(game, filename)
{
 mImage = std::make_unique<wxImage>(filename, wxBITMAP_TYPE_PNG);
 mBitmap = std::make_unique<wxBitmap>(*mImage);

 mSpartyY = 500;
 mSpartyX = 500;
}

/**
 * Draw this Sparty
 * @param graphics Graphics context to draw on
 */
void Sparty::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
 Item::Draw(graphics);

 // Draw "Power Up!" floating message
 if (mShowPowerUp && !mPowerUpDone)
 {
  graphics->PushState();

  // Scale up font size as mPowerUpScale increases
  int scaledFontSize = static_cast<int>(PowerUpFontSize * mPowerUpScale);
  wxFont font(wxFontInfo(scaledFontSize).Bold());

  wxColour darkGreen(0, 100, 0);
  graphics->SetFont(font, darkGreen);

  wxString msg = L"Power Up!";
  double tw = 0, th = 0;
  graphics->GetTextExtent(msg, &tw, &th);

  // Position text slightly to the right of Sparty
  const double horizontalOffset = 40;
  graphics->DrawText(msg,
                     mPowerUpX + horizontalOffset,
                     mPowerUpY - th / 2);

  graphics->PopState();
 }
}


/**
 * Accept a visitor
 * @param visitor The visitor
 */
void Sparty::Accept(Visitor* visitor)
{
 visitor->VisitSparty(this);
}

/**
 * When sparty is collected he must fall off the platform
 */
void Sparty::StartFalling()
{
 CoinVisitor visitor(false);
 GetGame()->Accept(&visitor);

 mShowPowerUp = true;
 mPowerUpDone = false;
 mPowerUpX = GetX();
 mPowerUpY = GetY();

 if (!mFalling)
 {
  mFalling = true;
  mVelocityY = 0;
 }
}

/**
 * moves Sparty about the screen
 * @param elapsed the time since the last call to Update
 */
void Sparty::Update(double elapsed)
{
 // Handle Sparty falling
 if (mFalling)
 {
  mVelocityY += Gravity * elapsed;
  SetLocation(GetX(), GetY() + mVelocityY * elapsed);

  if (GetY() > 1200)
  {
   MarkForDelete();
  }
 }

 // Handle "Power Up!" floating animation (float + grow)
 if (mShowPowerUp && !mPowerUpDone)
 {
  mPowerUpY -= PowerUpSpeed * elapsed;

  mPowerUpScale += 0.5 * elapsed;

  if (mPowerUpY < -50)
  {
   mPowerUpDone = true;
   mShowPowerUp = false;
   mPowerUpScale = 1.0;
  }
 }
}


