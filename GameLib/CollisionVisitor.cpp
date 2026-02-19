/**
 * @file CollisionVisitor.cpp
 * @author Mitchell McAuley
 *
 * Implementation of Collision Visitor
 */

#include "pch.h"
#include "CollisionVisitor.h"

#include "Bowser.h"
#include "Coin.h"
#include "Enemy.h"
#include "FootBall.h"
#include "Sparty.h"
#include "Game.h"
#include "Platform.h"
/**
 * Visit a coin
 * @param coin: the coin that being visited
 */
void CollisionVisitor::VisitCoin(Coin* coin)
{
    if (coin->CollisionTest(mFootball.get()))
    {
        mCoin = coin;
    }
}

/**
 * Visit a Sparty item
 * @param sparty: the Sparty that being visited
 */
void CollisionVisitor::VisitSparty(Sparty* sparty)
{
    if (sparty->CollisionTest(mFootball.get()) && !sparty->IsFalling())
    {
        sparty->StartFalling();
        mSparty = sparty;
    }
}


/**
 * Visit a goalpost
 * @param goal: the goalpost that being visited
 */
void CollisionVisitor::VisitGoalpost(GoalPost* goal)
{
    if (goal->CollisionTest(mFootball.get()))
    {
        goal->SetTriggered(true);
        goal->StartDisplayTimer(2.0);
        goal->GetGame()->SetLevelComplete();
    }
}
/**
 * Visit an enemy
 * @param enemy: the enemy that being visited
 */
void CollisionVisitor::VisitEnemy(Enemy* enemy)
{
    if (enemy->CollisionTest(mFootball.get()))
    {
        enemy->GetGame()->SetLostState(true);
    }
}

/**
 * visit a platform
 * @param platform: the platform that being visited
 */
void CollisionVisitor::VisitPlatform(Platform* platform)
{
    auto platformLeft   = platform->GetX() - platform->GetWidth()  / 2.0;
    auto platformRight  = platform->GetX() + platform->GetWidth()  / 2.0;
    auto platformTop    = platform->GetY() - platform->GetHeight() / 2.0;
    auto platformBottom = platform->GetY() + platform->GetHeight() / 2.0;


    auto ourLeft    = mFootball->GetX() - mFootball->GetWidth()  / 2.0;
    auto ourRight   = mFootball->GetX() + mFootball->GetWidth()  / 2.0;
    auto ourTop     = mFootball->GetY() - mFootball->GetHeight() / 2.0;
    auto ourBottom  = mFootball->GetY() + mFootball->GetHeight() / 2.0;

    if (ourRight < platformLeft ||
    ourLeft > platformRight ||
    ourTop > platformBottom ||
    ourBottom < platformTop)
    {
        // No collision
        return;
    }

    double overlapLeft   = ourRight  - platformLeft;
    double overlapRight  = platformRight - ourLeft;
    double overlapTop    = ourBottom - platformTop;
    double overlapBottom = platformBottom - ourTop;

    // returns the dimension we're impeding on, ASSUMING TUNNELING IS HANDLED CORRECTLY.
    double minOverlap = std::min({ overlapLeft, overlapRight, overlapTop, overlapBottom });

    if (minOverlap == overlapLeft) {
        // Hit from left -> push football to the left of platform
        mFootball->SetLocation(platformLeft - mFootball->GetWidth() / 2.0, mFootball->GetY());
    }
    else if (minOverlap == overlapRight) {
        // Hit from right -> push football to the right of platform
        mFootball->SetLocation(platformRight + mFootball->GetWidth() / 2.0, mFootball->GetY());
    }
    else if (minOverlap == overlapTop) {
        // Hit from top -> football is above platform, stop falling
        mFootball->SetLocation(mFootball->GetX(), platformTop - mFootball->GetHeight() / 2.0);
        // Stop vertical velocity (like landing)
        mFootball->SetVelocityY(0);
        mFootball->SetOnGround(true);
    }
    else if (minOverlap == overlapBottom) {
        // Hit from below -> bump head on the platform
        mFootball->SetLocation(mFootball->GetX(), platformBottom + mFootball->GetHeight() / 2.0);
        // Stop upward velocity
        mFootball->SetVelocityY(0);
    }
}

/**
 * visit Bowser
 * @param bowser
 */
void CollisionVisitor::VisitBowser(Bowser* bowser)
{
    if (!bowser->IsDead() && bowser->CollisionTest(mFootball.get()))
    {
        // If hit from above, also kill Bowser
        if (bowser->GetY() - mFootball->GetY() > mFootball->GetHeight() - 5)
        {
            bowser->Died(true);
            return;
        }

        // Tilt Bowser when touched by football
        bowser->KickFootball();
        
        // Always kick football back to previous level when Bowser is touched
        // Only do this if not already sliding to prevent multiple triggers
        auto game = bowser->GetGame();
        if (game && !game->IsSlidingBack())
        {
            int currentLevel = game->GetCurrentLevel();
            int previousLevel = std::max(0, currentLevel - 1);
            game->StartSlidingBack(previousLevel);
        }
    }
}

