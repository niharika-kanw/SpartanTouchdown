/**
 * @file GoalPostTest.cpp
 * @author Charmi Koppolu
 *
 * Tests for the GoalPost class.
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <GoalPost.h>
#include <FootBall.h>
#include <Game.h>
#include <wx/graphics.h>
#include <memory>

using namespace std;

/**
 * Mock class for testing GoalPost without real rendering.
 * Simulates bitmap size via overridden width/height methods.
 */
class GoalPostMock : public GoalPost
{
public:
    /**
     * constructor
     * @param game g
     */
    explicit GoalPostMock(Game* game) : GoalPost(game, L"resources/images/wall1.png") {}

    /**
     * Draw override
     */
    void Draw(shared_ptr<wxGraphicsContext> /*graphics*/) override {}

    double GetWidth() const override { return 100.0; }   ///< Simulated bitmap width
    double GetHeight() const override { return 200.0; }  ///< Simulated bitmap height
};

/**
 * Mock football for collision testing with goalpost.
 */
class FootBallMockForGoal : public FootBall
{
public:

    /**
     * Constructor
     * @param game
     */
    explicit FootBallMockForGoal(Game* game) : FootBall(game, L"resources/images/wall1.png")
    {
        // Create dummy bitmaps so width/height are valid
        mBitmapMid   = make_shared<wxBitmap>(20, 20);
        mBitmapLeft  = make_shared<wxBitmap>(20, 20);
        mBitmapRight = make_shared<wxBitmap>(20, 20);
        mCurrentBitmap = mBitmapMid;
    }

    /**
     * Draw function
     * @param
     */
    void Draw(shared_ptr<wxGraphicsContext> graphics) override {}
};

/**
 * Test that the GoalPost constructs correctly.
 */
TEST(GoalPostTest, Construct)
{
    Game game;
    GoalPostMock goalpost(&game);

    ASSERT_FALSE(goalpost.IsTriggered());
    ASSERT_FALSE(goalpost.IsMessageShowing());
}

/**
 * Test that collision occurs when the football overlaps the goalpost pole.
 */
TEST(GoalPostTest, CollisionAtCenter)
{
    Game game;
    GoalPostMock goalpost(&game);
    FootBallMockForGoal football(&game);

    goalpost.SetLocation(400, 400);
    football.SetLocation(400, 400);

    ASSERT_TRUE(goalpost.CollisionTest(&football));
}

/**
 * Test that collision does not occur when football is far away horizontally.
 */
TEST(GoalPostTest, NoCollisionFarX)
{
    Game game;
    GoalPostMock goalpost(&game);
    FootBallMockForGoal football(&game);

    goalpost.SetLocation(400, 400);
    football.SetLocation(800, 400);

    ASSERT_FALSE(goalpost.CollisionTest(&football));
}

/**
 * Test that collision does not occur when football is far above or below.
 */
TEST(GoalPostTest, NoCollisionFarY)
{
    Game game;
    GoalPostMock goalpost(&game);
    FootBallMockForGoal football(&game);

    goalpost.SetLocation(400, 400);
    football.SetLocation(400, 50);  // far above

    ASSERT_FALSE(goalpost.CollisionTest(&football));
}

/**
 * Test that triggering the goalpost starts the display timer and
 * message shows for the correct duration.
 */
TEST(GoalPostTest, TriggerAndDisplayTimer)
{
    Game game;
    GoalPostMock goalpost(&game);

    goalpost.SetTriggered(true);
    goalpost.StartDisplayTimer(2.0);

    ASSERT_TRUE(goalpost.IsTriggered());
    ASSERT_TRUE(goalpost.IsMessageShowing());

    goalpost.Update(1.0);
    ASSERT_TRUE(goalpost.IsMessageShowing());

    goalpost.Update(1.1);
    ASSERT_FALSE(goalpost.IsMessageShowing());
}

/**
 * Test that Update has no effect when not triggered.
 */
TEST(GoalPostTest, UpdateNoTrigger)
{
    Game game;
    GoalPostMock goalpost(&game);

    goalpost.Update(0.5);

    ASSERT_FALSE(goalpost.IsTriggered());
    ASSERT_FALSE(goalpost.IsMessageShowing());
}

/**
 * Test integration-like scenario matching GameView logic.
 * When football collides with goalpost, goalpost triggers and starts timer.
 */
TEST(GoalPostTest, CollisionTriggersGoalPost)
{
    Game game;
    GoalPostMock goalpost(&game);
    FootBallMockForGoal football(&game);

    goalpost.SetLocation(500, 500);
    football.SetLocation(500, 500);

    ASSERT_FALSE(goalpost.IsTriggered());

    // Simulate collision trigger as in Game::Update
    if (goalpost.CollisionTest(&football))
    {
        goalpost.SetTriggered(true);
        goalpost.StartDisplayTimer(2.0);
    }

    ASSERT_TRUE(goalpost.IsTriggered());
    ASSERT_TRUE(goalpost.IsMessageShowing());

    goalpost.Update(2.5);
    ASSERT_FALSE(goalpost.IsMessageShowing());
}