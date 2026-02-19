/**
* @file Sparty.h
 * @author Trang Nguyen
 *
 * Definition of class Sparty
 */

#ifndef SPARTANTOUCHDOWN_SPARTY_H
#define SPARTANTOUCHDOWN_SPARTY_H

#include <memory>
#include "Item.h"

class Game;

/**
 * Sparty makes his appearance and makes sure you can maximize your points!
 */
class Sparty : public Item
{
private:
 double mSpartyX = 0; ///< Initial X position of Sparty
 double mSpartyY = 0; ///< Initial Y position of Sparty
 bool mFalling = false;        ///< True if Sparty is falling
 double mVelocityY = 0.0;      ///< Vertical velocity during fall
 const double Gravity = 3000.0; ///< Gravity acceleration in px/s^2

 bool mShowPowerUp = false;      ///< Whether to show "Power Up!"
 double mPowerUpY = 0;           ///< Current Y position of the text
 double mPowerUpX = 0;           ///< X position of text
 bool   mPowerUpDone  = false;   ///< Whether the message has finished floating
 double mPowerUpScale = 1.0;     ///< Current scale factor for text growth

public:
 Sparty() = delete;
 Sparty(const Sparty &) = delete;
 void operator=(const Sparty &) = delete;

 explicit Sparty(Game *game, std::wstring filename);

 void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

 void Accept(Visitor* visitor) override;

 void StartFalling();
 void Update(double elapsed) override;
 /**
  * Check if Sparty is currently falling
  * @return True if Sparty is falling, false otherwise
  */
 bool IsFalling() const { return mFalling; }
};

#endif //SPARTANTOUCHDOWN_SPARTY_H