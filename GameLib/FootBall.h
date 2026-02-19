/**
* @file FootBall.h
 * @author Trang Nguyen
 *
 * Definition of the FootBall class
 */

#ifndef SPARTANTOUCHDOWN_FOOTBALL_H
#define SPARTANTOUCHDOWN_FOOTBALL_H
#include "Item.h"

/**
 * Definition of the FootBall class
 */
class FootBall : public Item
{
private:
    /// the velocity of the football y wise
    double mVelocityY = 0;
    /// the speed of the ball
    double mSpeed = -800;
    /// indicate if the ball on the ground
    bool mIsOnGround = false;
    /// variable for ground level
    double mGroundLevel = 900;
    /// the timer that measure the jumping ball
    double mSpawnTimer = 0;
    /// the previous Y position
    double mPrevY = 0;
    /// Direction the football is facing (-1 left, 0 idle, +1 right)
    int mFacing = 0;
    /// Number of idle frames before switching animation
    int mIdleFrames = 0;
    /// Last Y position when the football was on the ground
    double mLastGroundY = 0;

protected:
    /// Cached bitmaps for animation states
    std::shared_ptr<wxBitmap> mBitmapMid;

    /// Cached bitmaps for animation states (left)
    std::shared_ptr<wxBitmap> mBitmapLeft;

    /// Cached bitmaps for animation states (right)
    std::shared_ptr<wxBitmap> mBitmapRight;

    /// Currently selected bitmap to draw
    std::shared_ptr<wxBitmap> mCurrentBitmap;

public:
    /// Default constructor (disabled)
    FootBall() = delete;

    /// Copy constructor (disabled)
    FootBall(const FootBall &) = delete;

    /// Assignment operator
    void operator=(const FootBall &) = delete;

    FootBall(Game *game, std::wstring filename);

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;
    void Jump();
    void Update(double elapsed) override;

    /**
     * Get the width value of football
     * @return the needed value
     */
    double GetWidth() const override{ return mCurrentBitmap ? mCurrentBitmap->GetWidth() : 0; }
    /**
     * Get the height value of football
     * @return the needed value
     */
    double GetHeight() const override{ return mCurrentBitmap ? mCurrentBitmap->GetHeight() : 0; }

    /**
     * Get the velocity value of football on Y-axis
     * @return the needed value
     */
    double GetVelocityY() const { return mVelocityY; }

    /**
     * Get the Y position that the football was at previously
     * @return the needed value
     */
    double GetPrevY() const { return mPrevY; }

    /**
     * Get the Y position that the football was at previously on the ground
     * @return the needed value
     */
    double GetLastGroundY() const { return mLastGroundY; }

    /**
     * Set the velocity value of football on Y-axis
     * @param v The new Y velocity
     */
    void SetVelocityY(double v) { mVelocityY = v; }
    /**
     * Set the state of Y position that the football is on the ground
     * @param on True if the football is touching the ground
     */
    void SetOnGround(bool on)   { mIsOnGround = on; }
    /**
     * Set the value of Y position that the football was on the ground previously
     * @param y The last grounded Y coordinate
     */
    void SetLastGroundY(double y) { mLastGroundY = y; }
    /**
     * Indicate that the ball is on the ground or not
     * @return boolean
     */
    bool IsOnGround() const { return mIsOnGround; }

    /**
     * Gets the current facing direction
     * @return -1 for left, 0 for center, 1 for right
     */
    int GetFacing() const { return mFacing; }

    /**
     * Accept a visitor
     * @param visitor The visitor we accept
     */
    void Accept(Visitor* visitor) override { visitor->VisitFootball(this); }

    void Scroll(double scroll) override;

    void Reset();
};


#endif //SPARTANTOUCHDOWN_FOOTBALL_H