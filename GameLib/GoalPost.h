/**
 * @file GoalPost.h
 * @author Charmi Koppolu
 *
 * Definition of GoalPost class
 */

#ifndef SPARTANTOUCHDOWN_GOALPOST_H
#define SPARTANTOUCHDOWN_GOALPOST_H


#include "Item.h"
#include <memory>
#include <wx/bitmap.h>

class Game;

/**
 * The GoalPost item marks the finish line.
 * When the football collides with it, “Level Complete!” is displayed for 2 seconds.
 */
class GoalPost : public Item
{
private:
    std::unique_ptr<wxImage>  mImage;     ///< goalpost image
    std::unique_ptr<wxBitmap> mBitmap;    ///< goalpost bitmap
    bool   mTriggered = false;            ///< true once football hits it
    double mDisplayTimer = 0.0;           ///< countdown for “Level Complete!”
    static constexpr double CollisionDistance = 50.0; ///< pixel threshold

public:
    explicit GoalPost(Game* game,  std::wstring filename);

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;
    /**
     * Accept a visitor
     * @param visitor The visitor interacting with this goalpost
     */
    void Accept(Visitor* visitor) override { visitor->VisitGoalpost(this); }

    bool CollisionTest(Item* item) override;
    void StartDisplayTimer(double seconds);
    void Update(double elapsed) override;

    /**
     * Show the state of the goalpost
     * @return boolean
     */
    bool IsTriggered() const { return mTriggered; }

    /**
     * Set the state of the goalpost
     * @param triggered True to mark the goalpost as triggered, false otherwise
     */
    void SetTriggered(bool triggered) { mTriggered = triggered; }

    /**
     * Show the state of the messaging
     * @return boolean
     */
    bool IsMessageShowing() const { return mTriggered && mDisplayTimer > 0; }

};


#endif //SPARTANTOUCHDOWN_GOALPOST_H
