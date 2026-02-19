/**
 * @file CollisionVisitor.h
 * @author Mitchell McAuley
 *
 * Definition of the Collision Visitor class
 */
 
#ifndef COINVISITOR_H
#define COINVISITOR_H

#include "Visitor.h"
#include <memory>
#include "Coin.h"

class Game;
/**
 * Find the coin, if any, that is overlapping with the football.
 */
class CollisionVisitor : public Visitor{
private:
    /// The game's football
    std::shared_ptr<FootBall> mFootball;
    /// The coin we are looking for
    Coin * mCoin = nullptr;
    /// Sparty if we have collided with him
    Sparty * mSparty = nullptr;

public:
    /**
     * Constructor
     * @param f Shared pointer to the football used for collision detection
     */
    explicit CollisionVisitor(std::shared_ptr<FootBall>& f) : mFootball(f) {}

    void VisitCoin(Coin * coin) override;

    /**
     * Get the coin that collided with the football
     * @return Pointer to the collided coin, or nullptr if none
     */
    Coin * GetCoin() const { return mCoin; }

    /**
     * Get Sparty if a collision occurred
     * @return Pointer to Sparty, or nullptr if no collision
     */
    Sparty * GetSparty() const { return mSparty; }

    void VisitSparty(Sparty * sparty) override;
    void VisitGoalpost(GoalPost* goal) override;
    void VisitEnemy(Enemy* uom) override;
    void VisitPlatform(Platform* platform) override;
    void VisitBowser(Bowser* bowser) override;
};



#endif //COINVISITOR_H
