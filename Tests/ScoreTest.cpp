/**
 * @file ScoreTest.cpp
 * @author Niharika Kanwar
 * 
 * Tests for the Score class.
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <Score.h>
#include <wx/graphics.h>
#include <wx/dcmemory.h>

/**
 * Mock Score class for testing without graphics dependencies.
 */
class MockScore : public Score {
public:
    MockScore() : Score() {}

    /**
     * override the draw function so it doesn't do anything funky
     * @param graphics gc
     * @param width w
     * @param height h
     */
    void Draw(std::shared_ptr<wxGraphicsContext> graphics, int width, int height) {
        // Mock implementation - just verify it doesn't crash
        SUCCEED();
    }
    
    /**
     * Helper method to test decay behavior by simulating time
     */
    void SimulateTimePassage(double totalTime) {
        // Simulate multiple small updates to test decay logic
        double remaining = totalTime;
        while (remaining > 0.0) {
            double step = std::min(remaining, 0.1); // Small steps
            Score::Update(step); // Explicitly call parent Update
            remaining -= step;
        }
    }
    
    /**
     * Override Update to ensure it calls parent
     */
    void Update(double elapsed) {
        Score::Update(elapsed); // Call parent implementation
    }
};

// ============================================================================
// SCORE ADD AND RESET TESTS
// ============================================================================
/**
 * Testing the score Reset function
 */
TEST(ScoreTest, ResetSetsScoreToZero)
{
    Score s;
    s.AddPoints(10);
    s.Reset();
    ASSERT_EQ(s.GetScore(), 0);
}
/**
 * Testing the score Adding function
 */
TEST(ScoreTest, AddPointsAccumulates)
{
    Score s;
    s.AddPoints(10);
    s.AddPoints(5);
    ASSERT_EQ(s.GetScore(), 15);
}
/**
 * Testing the score another adding functionality
 */
TEST(ScoreTest, AddPointsClampsAtZero)
{
    Score s;
    s.AddPoints(5);
    s.AddPoints(-20);
    ASSERT_EQ(s.GetScore(), 0);
}
/**
 * More adding functionality test
 */
TEST(ScoreTest, AddZeroDoesNotChange)
{
    Score s;
    s.AddPoints(7);
    s.AddPoints(0);
    ASSERT_EQ(s.GetScore(), 7);
}

// ============================================================================
// SCORE DECAY TESTS
// ============================================================================
/**
 * Testing the score decaying funtionality
 */
TEST(ScoreTest, DecaysOnceAfterOneSecondAccumulated)
{
    Score s;
    s.AddPoints(5);
    // 0.8s -> no decay yet
    s.Update(0.4);
    s.Update(0.4);
    ASSERT_EQ(s.GetScore(), 5);
    // Cross the 1.0s boundary
    s.Update(0.2);
    ASSERT_EQ(s.GetScore(), 4);
}
/**
 * Testing the score decrement through time
 */
TEST(ScoreTest, MultipleSecondsCauseMultipleDecrements)
{
    Score s;
    s.AddPoints(4);
    // 2.1 seconds should decrement twice
    s.Update(2.1);
    ASSERT_EQ(s.GetScore(), 2);
}
/**
 * Testing the score decrement limit
 */
TEST(ScoreTest, NeverGoesNegativeFromDecay)
{
    Score s;
    s.AddPoints(1);
    s.Update(5.0);
    ASSERT_EQ(s.GetScore(), 0);
}
/**
 * Testing the score Reset function
 */
TEST(ScoreTest, PartialSecondsCarryOverBetweenUpdates)
{
    Score s;
    s.AddPoints(3);
    s.Update(0.5);
    s.Update(0.49);
    ASSERT_EQ(s.GetScore(), 3);
    s.Update(0.01); // crosses 1.0s -> -1
    ASSERT_EQ(s.GetScore(), 2);
}

// ============================================================================
// SCORE DRAW TESTS
// ============================================================================
/**
 * test for the graphics contoxt
 */
TEST(ScoreTest, DrawDoesNotCrashWithValidGC)
{
    Score s;
    s.AddPoints(123);

    wxBitmap bmp(400, 300, 32);
    wxMemoryDC mdc(bmp);
    auto gc = std::shared_ptr<wxGraphicsContext>(wxGraphicsContext::Create(mdc));
    ASSERT_TRUE(gc != nullptr);

    // Should render without throwing/crashing
    s.Draw(gc, 400, 300);
    SUCCEED();
}

// ============================================================================
// MOCK-BASED ADVANCED TESTS
// ============================================================================
/**
 * test for the game
 */
TEST(ScoreTest, MockDrawWithoutGraphics)
{
    MockScore s;
    s.AddPoints(42);
    
    // Test that mock draw doesn't crash with null graphics
    s.Draw(nullptr, 100, 100);
    SUCCEED(); // If we get here, the mock draw worked
    
    // Test with valid graphics
    wxBitmap bmp(200, 150, 32);
    wxMemoryDC mdc(bmp);
    auto gc = std::shared_ptr<wxGraphicsContext>(wxGraphicsContext::Create(mdc));
    s.Draw(gc, 200, 150);
    SUCCEED(); // Mock draw should handle this gracefully
}
/**
 * basic functionality for the score class
 */
TEST(ScoreTest, MockStateIsolation)
{
    MockScore s1, s2;
    
    // Test that mock instances are independent
    s1.AddPoints(10);
    s2.AddPoints(20);
    
    ASSERT_EQ(s1.GetScore(), 10);
    ASSERT_EQ(s2.GetScore(), 20);
    
    // Test that updates don't affect each other
    s1.Update(1.1); // Should decay once
    s2.Update(0.5); // Should not decay yet
    
    ASSERT_EQ(s1.GetScore(), 9); // Should decay
    ASSERT_EQ(s2.GetScore(), 20); // Should not decay yet
}
/**
 * Ensure the time decreases over time
 */
TEST(ScoreTest, MockSimulatedTimePassage)
{
    MockScore s;
    s.AddPoints(3);
    
    // Test precise time simulation
    s.SimulateTimePassage(2.1); // Should decay twice
    ASSERT_EQ(s.GetScore(), 1);
    
    // Test more time
    s.SimulateTimePassage(1.0); // Should decay once more
    ASSERT_EQ(s.GetScore(), 0);
}
/**
 * Testing the score's most simple functions
 */
TEST(ScoreTest, MockBasicFunctionality)
{
    MockScore s;
    s.AddPoints(10);
    
    // Test basic functionality works
    ASSERT_EQ(s.GetScore(), 10);
    
    // Test reset works
    s.Reset();
    ASSERT_EQ(s.GetScore(), 0);
    
    // Test add points works
    s.AddPoints(5);
    ASSERT_EQ(s.GetScore(), 5);
}
