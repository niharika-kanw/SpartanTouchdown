/**
 * @file FootBallTest.cpp
 * @author Trang Nguyen
 *
 * Tests for the FootBall class.
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <FootBall.h>
#include <Game.h>
#include <wx/graphics.h>
#include <memory>

using namespace std;

/**
 * Mock class for testing FootBall without real graphics.
 */
class FootBallMock : public FootBall
{
public:
    /**
     * constructor
     * @param game g
     */
    FootBallMock(Game *game) : FootBall(game, L"")
    {
        // Replace loaded bitmaps with dummy ones to avoid file I/O issues
        mBitmapMid = make_shared<wxBitmap>(10, 10);
        mBitmapLeft = make_shared<wxBitmap>(10, 10);
        mBitmapRight = make_shared<wxBitmap>(10, 10);
        mCurrentBitmap = mBitmapMid;
    }

    /**
     *Only override Draw to avoid graphics rendering issues
     */
    void Draw(shared_ptr<wxGraphicsContext> graphics) override {}
};
/**
 * Football test
 */
class FootBallTest : public ::testing::Test
{
protected:
    /**
     * start the game
     * @return the game this test associated with
     */
    std::shared_ptr<Game> CreateGame()
    {
        return std::make_shared<Game>();
    }
};

/**
 * Test that the football constructs correctly and initializes as expected.
 */
TEST_F(FootBallTest, Construct)
{
    Game game;
    FootBallMock football(&game);

    ASSERT_FALSE(football.IsOnGround());
    ASSERT_DOUBLE_EQ(football.GetVelocityY(), 0);
}

/**
 * Test gravity updates the football's position and velocity.
 */
TEST_F(FootBallTest, GravityEffect)
{
    Game game;
    FootBallMock football(&game);

    football.SetLocation(100, 200);
    double startY = football.GetY();

    football.Update(0.1); // simulate 0.1 seconds falling

    ASSERT_GT(football.GetVelocityY(), 0);
    ASSERT_GT(football.GetY(), startY);
}

/**
 * Test jumping behavior when on the ground.
 */
TEST_F(FootBallTest, JumpBehavior)
{
    Game game;
    FootBallMock football(&game);

    football.SetOnGround(true);
    football.Jump();

    ASSERT_FALSE(football.IsOnGround());
    // Check that velocity changed (should be negative for upward movement)
    ASSERT_NE(football.GetVelocityY(), 0);
}

/**
 * Test that Scroll changes facing direction and bitmap.
 */
TEST_F(FootBallTest, ScrollChangesImage)
{
    Game game;
    FootBallMock football(&game);

    // Scroll right (negative = right movement)
    football.Scroll(-5);
    ASSERT_EQ(football.GetFacing(), 1);

    // Scroll left (positive = left movement)
    football.Scroll(5);
    ASSERT_EQ(football.GetFacing(), -1);

    // Idle scroll - set on ground and call multiple times for hysteresis
    football.SetOnGround(true);
    football.Scroll(0);
    football.Scroll(0); // Second call to exceed idle threshold
    ASSERT_EQ(football.GetFacing(), 0);
}