/**
 * @file EnemyTest.cpp
 * @author Trang Nguyen
 *
 * Test file for Enemy items
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <Enemy.h>
#include <Game.h>
#include <Visitor.h>
#include <memory>

/// image filename for testing dummy
const std::wstring dummyImage = L"resources/images/wall1.png";
/**
 * Mock visitor for testing
 */
class UoMVisitorMock : public Visitor
{
public:
    /// found an enemy?
    bool mVisitedUoM = false;
    /// The enemym if it has been found
    Enemy* mVisitedUoMPtr = nullptr;
    /// Current count of enemies
    int mVisitCount = 0;

    /**
     * Visit a Sparty object
     * @param uom The sparty being visited
     */
    void VisitEnemy(Enemy* uom) override
    {
        mVisitedUoM = true;
        mVisitedUoMPtr = uom;
        mVisitCount++;
    }
};

/**
 * Test fixture for Enemy tests
 */
class EnemyTest : public ::testing::Test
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
 * Test UoM constructor
 */
TEST_F(EnemyTest, UoMConstruct)
{
    auto game = CreateGame();
    Enemy uom(game.get(), dummyImage);
}

/**
 * Test UoM Accept method with visitor pattern
 */
TEST_F(EnemyTest, UoMAccept)
{
    auto game = CreateGame();
    Enemy uom(game.get(), dummyImage);
    UoMVisitorMock visitor;

    // Verify visitor hasn't visited yet
    ASSERT_FALSE(visitor.mVisitedUoM);
    ASSERT_EQ(nullptr, visitor.mVisitedUoMPtr);
    ASSERT_EQ(0, visitor.mVisitCount);

    // Accept the visitor
    uom.Accept(&visitor);

    // Verify visitor visited the UoM
    ASSERT_TRUE(visitor.mVisitedUoM);
    ASSERT_EQ(&uom, visitor.mVisitedUoMPtr);
    ASSERT_EQ(1, visitor.mVisitCount);
}

/**
 * Test UoM Accept method with multiple visits
 */
TEST_F(EnemyTest, UoMAcceptMultiple)
{
    auto game = CreateGame();
    Enemy uom(game.get(), dummyImage);
    UoMVisitorMock visitor;

    // Accept visitor multiple times
    uom.Accept(&visitor);
    uom.Accept(&visitor);
    uom.Accept(&visitor);

    // Verify visitor was called multiple times
    ASSERT_TRUE(visitor.mVisitedUoM);
    ASSERT_EQ(&uom, visitor.mVisitedUoMPtr);
    ASSERT_EQ(3, visitor.mVisitCount);
}

/**
 * Test UoM Update moves the enemy
 */
TEST_F(EnemyTest, UoMUpdate)
{
    auto game = CreateGame();
    Enemy uom(game.get(), dummyImage);

    // Set initial position
    uom.SetLocation(100, 200);
    double startY = uom.GetY();

    // Update should move the enemy
    uom.Update(0.1);

    // Y position should have changed
    ASSERT_NE(startY, uom.GetY());
}

/**
 * Test UoM with different visitors
 */
TEST_F(EnemyTest, UoMDifferentVisitors)
{
    auto game = CreateGame();
    Enemy uom(game.get(), dummyImage);
    UoMVisitorMock visitor1;
    UoMVisitorMock visitor2;

    // Accept first visitor
    uom.Accept(&visitor1);
    ASSERT_TRUE(visitor1.mVisitedUoM);
    ASSERT_EQ(1, visitor1.mVisitCount);
    ASSERT_FALSE(visitor2.mVisitedUoM);

    // Accept second visitor
    uom.Accept(&visitor2);
    ASSERT_TRUE(visitor2.mVisitedUoM);
    ASSERT_EQ(1, visitor2.mVisitCount);
    ASSERT_EQ(1, visitor1.mVisitCount); // First visitor count unchanged
}

/**
 * Test multiple UoM instances are independent
 */
TEST_F(EnemyTest, UoMMultipleInstances)
{
    auto game = CreateGame();
    Enemy uom1(game.get(), dummyImage);
    Enemy uom2(game.get(), dummyImage);

    // Both instances should be different objects
    ASSERT_NE(&uom1, &uom2);
}