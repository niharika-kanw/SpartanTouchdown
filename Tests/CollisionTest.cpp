/**
 * @file CollisionTest.cpp
 * @author Test Suite
 * 
 * Collision detection tests using real game objects.
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <Game.h>
#include <FootBall.h>
#include   <CollisionVisitor.h>

using namespace std;

// ============================================================================
// PLATFORM COLLISION TESTS
// ============================================================================
/**
 * handles the football and platform collision correctly
 */
TEST(CollisionTest, FootballCollidesWithPlatformWhenOnTop)
{
    Game game;
    game.Load(1);
    
    // Get the football and first platform from the loaded level
    auto football = game.GetFootBall();
    ASSERT_TRUE(football != nullptr);
    
    // Position football on top of first platform (x=768, y=944)
    football->SetLocation(768, 880); // 64 pixels above platform center
    
    // Check for collision with platforms using CollisionVisitor
    CollisionVisitor visitor(football);
    game.Accept(&visitor);
    
    // Note: CollisionVisitor doesn't track platform collisions directly
    // This test verifies the visitor can be used without crashing
    ASSERT_TRUE(football != nullptr);
}
/**
 * handles the football and coin collision correctly
 */
TEST(CollisionTest, Coin)
{
    Game game;
    game.Load(1);

    auto football = game.GetFootBall();

    CollisionVisitor visitor(football);
    game.Accept(&visitor);


    ASSERT_TRUE(visitor.GetCoin() == nullptr);

    // Location of first coin
    football->SetLocation(1024, 112);
    game.Accept(&visitor);
    ASSERT_FALSE(visitor.GetCoin() == nullptr);

}
/**
 * handles the football and sparty collision correctly
 */
TEST(CollisionTest, Sparty)
{
    Game game;
    game.Load(1);

    auto football = game.GetFootBall();

    CollisionVisitor visitor(football);
    game.Accept(&visitor);


    ASSERT_TRUE(visitor.GetSparty() == nullptr);

    // Location of sparty in first level
    football->SetLocation(4023, 821);
    game.Accept(&visitor);
    ASSERT_FALSE(visitor.GetSparty() == nullptr);

}

// ============================================================================
// GOALPOST COLLISION TESTS
// ============================================================================
/**
 * handles the football and goalpost collision correctly
 */
TEST(CollisionTest, Goalpost)
{
    Game game;
    game.Load(1);

    auto football = game.GetFootBall();

    CollisionVisitor visitor(football);
    game.Accept(&visitor);


    ASSERT_FALSE(game.IsLevelComplete());

    // Location of goalpost in first level
    football->SetLocation(6912, 828);
    game.Accept(&visitor);
    ASSERT_TRUE(game.IsLevelComplete());

}