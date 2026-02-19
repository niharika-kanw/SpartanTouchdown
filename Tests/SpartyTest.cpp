/**
 * @file SpartyTest.cpp
 * @author Trang Nguyen
 *
 * Testing file for Sparty the item
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <Sparty.h>
#include <Game.h>
#include <Visitor.h>
#include <memory>

/// dummy image because the item constructor requires it
const std::wstring DummyImage = L"resources/images/wall1.png";

/**
 * Mock visitor class for testing Accept method
 */
class SpartyVisitorMock : public Visitor
{
public:
    /// has sparty been found
    bool mVisitedSparty = false;
    /// sparty, if he's been found
    Sparty* mVisitedSpartyPtr = nullptr;
    /// number of spartans in the level
    int mVisitCount = 0;

    /**
     * Visit a Sparty object
     * @param sparty The sparty being visited
     */
    void VisitSparty(Sparty* sparty) override
    {
        mVisitedSparty = true;
        mVisitedSpartyPtr = sparty;
        mVisitCount++;
    }
};

/**
 * Test fixture for Sparty tests
 */
class SpartyTest : public ::testing::Test
{
protected:
    /**
     * Create a game object for testing
     */
    std::shared_ptr<Game> CreateGame()
    {
        return std::make_shared<Game>();
    }
};

/**
 * Test Sparty constructor
 */
TEST_F(SpartyTest, Construct)
{
    auto game = CreateGame();
    Sparty sparty(game.get(), DummyImage);
}

/**
 * Test Sparty Accept method with visitor pattern
 */
TEST_F(SpartyTest, Accept)
{
    auto game = CreateGame();
    Sparty sparty(game.get(), DummyImage);
    SpartyVisitorMock visitor;

    // Verify visitor hasn't visited yet
    ASSERT_FALSE(visitor.mVisitedSparty);
    ASSERT_EQ(nullptr, visitor.mVisitedSpartyPtr);
    ASSERT_EQ(0, visitor.mVisitCount);

    // Accept the visitor
    sparty.Accept(&visitor);

    // Verify visitor visited the sparty
    ASSERT_TRUE(visitor.mVisitedSparty);
    ASSERT_EQ(&sparty, visitor.mVisitedSpartyPtr);
    ASSERT_EQ(1, visitor.mVisitCount);
}

/**
 * Test Sparty Accept method with multiple visits
 */
TEST_F(SpartyTest, AcceptMultiple)
{
    auto game = CreateGame();
    Sparty sparty(game.get(), DummyImage);
    SpartyVisitorMock visitor;

    // Accept visitor multiple times
    sparty.Accept(&visitor);
    sparty.Accept(&visitor);
    sparty.Accept(&visitor);

    // Verify visitor was called multiple times
    ASSERT_TRUE(visitor.mVisitedSparty);
    ASSERT_EQ(&sparty, visitor.mVisitedSpartyPtr);
    ASSERT_EQ(3, visitor.mVisitCount);
}

/**
 * Test Sparty Apply method activates double coins
 */
// TEST_F(SpartyTest, Apply)
// {
//     auto game = CreateGame();
//     Sparty sparty(game.get(), dummyImage);
//
//     // Verify coin multiplier is 1 initially
//     ASSERT_EQ(1, game->CoinMultiplier());
//
//     // Apply should activate double coins (multiplier = 2)
//     sparty.Apply();
//
//     // Verify coin multiplier is now 2
//     ASSERT_EQ(2, game->CoinMultiplier());
// }

/**
 * Test Sparty Apply method called multiple times
 */
// TEST_F(SpartyTest, ApplyMultiple)
// {
//     auto game = CreateGame();
//     Sparty sparty(game.get(), dummyImage);
//
//     // Initial multiplier should be 1
//     ASSERT_EQ(1, game->CoinMultiplier());
//
//     // Apply multiple times - each sets multiplier to 2
//     sparty.Apply();
//     ASSERT_EQ(2, game->CoinMultiplier());
//
//     sparty.Apply();
//     ASSERT_EQ(2, game->CoinMultiplier());
//
//     sparty.Apply();
//     ASSERT_EQ(2, game->CoinMultiplier());
// }

/**
 * Test multiple Sparty instances are independent
 */
TEST_F(SpartyTest, MultipleInstances)
{
    auto game = CreateGame();
    Sparty sparty1(game.get(), DummyImage);
    Sparty sparty2(game.get(), DummyImage);

    // Both instances should be created successfully
    // Test that they are different objects
    ASSERT_NE(&sparty1, &sparty2);
}

/**
 * Test multiple Sparty instances with visitor
 */
TEST_F(SpartyTest, MultipleInstancesVisitor)
{
    auto game = CreateGame();
    Sparty sparty1(game.get(), DummyImage);
    Sparty sparty2(game.get(), DummyImage);
    SpartyVisitorMock visitor;

    // Visit first sparty
    sparty1.Accept(&visitor);
    ASSERT_EQ(&sparty1, visitor.mVisitedSpartyPtr);

    // Visit second sparty
    sparty2.Accept(&visitor);
    ASSERT_EQ(&sparty2, visitor.mVisitedSpartyPtr);

    // Verify both were visited
    ASSERT_EQ(2, visitor.mVisitCount);
}

/**
 * Test that multiple Sparty objects applying affects game state
 */
// TEST_F(SpartyTest, MultipleApplyToSameGame)
// {
//     auto game = CreateGame();
//     Sparty sparty1(game.get(), dummyImage);
//     Sparty sparty2(game.get(), dummyImage);
//
//     // Initial multiplier
//     ASSERT_EQ(1, game->CoinMultiplier());
//
//     // First sparty applies
//     sparty1.Apply();
//     ASSERT_EQ(2, game->CoinMultiplier());
//
//     // Second sparty applies (still 2, not cumulative)
//     sparty2.Apply();
//     ASSERT_EQ(2, game->CoinMultiplier());
// }

/**
 * Test Sparty with different visitors
 */
TEST_F(SpartyTest, DifferentVisitors)
{
    auto game = CreateGame();
    Sparty sparty(game.get(), DummyImage);
    SpartyVisitorMock visitor1;
    SpartyVisitorMock visitor2;

    // Accept first visitor
    sparty.Accept(&visitor1);
    ASSERT_TRUE(visitor1.mVisitedSparty);
    ASSERT_EQ(1, visitor1.mVisitCount);
    ASSERT_FALSE(visitor2.mVisitedSparty);

    // Accept second visitor
    sparty.Accept(&visitor2);
    ASSERT_TRUE(visitor2.mVisitedSparty);
    ASSERT_EQ(1, visitor2.mVisitCount);
    ASSERT_EQ(1, visitor1.mVisitCount); // First visitor count unchanged
}

/**
 * Test that Sparty has proper game pointer
 */
TEST_F(SpartyTest, GamePointer)
{
    auto game = CreateGame();
    Sparty sparty(game.get(), DummyImage);

    // Sparty should maintain reference to game
    // Test that we can create multiple spartys with same game
    Sparty sparty2(game.get(), DummyImage);

    // Both should be valid
    SpartyVisitorMock visitor;
    sparty.Accept(&visitor);
    ASSERT_TRUE(visitor.mVisitedSparty);
}

/**
 * Test Apply effect on game state
 */
/*
TEST_F(SpartyTest, ApplyEffect)
{
    auto game = CreateGame();
    Sparty sparty1(game.get(), dummyImage);
    Sparty sparty2(game.get(), dummyImage);
    Sparty sparty3(game.get(), dummyImage);

    // Verify initial state
    ASSERT_EQ(1, game->CoinMultiplier());

    // Apply from different sparty instances
    sparty1.Apply();
    ASSERT_EQ(2, game->CoinMultiplier());

    sparty2.Apply();
    ASSERT_EQ(2, game->CoinMultiplier());

    sparty3.Apply();
    ASSERT_EQ(2, game->CoinMultiplier());
}
*/

