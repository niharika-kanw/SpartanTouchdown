/**
 * @file LevelLoaderTest.cpp
 * @author Joe Vondrak
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <Timer.h>
#include <thread>
#include <chrono>

// Simple dummy handler to satisfy wxTimer owner requirement
struct DummyHandler : public wxEvtHandler {};

TEST(TimerTest, ClockIncrementsRoughlyOncePerSecond) {
    DummyHandler handler;
    Timer t(nullptr, &handler);
    t.Reset();

    // First call establishes baseline
    (void)t.OnTimer();

    std::this_thread::sleep_for(std::chrono::milliseconds(1050));
    (void)t.OnTimer();

#ifdef UNIT_TESTS
    // Expect at least 1s accumulated
    ASSERT_GE(t.GetClockForTest(), 1);
#endif
}

TEST(TimerTest, PausePreventsClockAdvance) {
    DummyHandler handler;
    Timer t(nullptr, &handler);
    t.Reset();
    (void)t.OnTimer();

#ifdef UNIT_TESTS
    int start = t.GetClockForTest();
#endif

    t.Pause(true);
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
    (void)t.OnTimer();

#ifdef UNIT_TESTS
    ASSERT_EQ(t.GetClockForTest(), start);
#endif
}

TEST(TimerTest, ResetClearsClockAndAccumulators) {
    DummyHandler handler;
    Timer t(nullptr, &handler);
    t.Reset();
    (void)t.OnTimer();
    std::this_thread::sleep_for(std::chrono::milliseconds(1050));
    (void)t.OnTimer();

#ifdef UNIT_TESTS
    ASSERT_GE(t.GetClockForTest(), 1);
#endif

    t.Reset();
    (void)t.OnTimer();
#ifdef UNIT_TESTS
    ASSERT_EQ(t.GetClockForTest(), 0);
#endif
}

TEST(TimerTest, FormatsLeadingZeroSeconds) {
    DummyHandler handler;
    Timer t(nullptr, &handler);
    ASSERT_EQ(t.toString(0),  L"0:00");
    ASSERT_EQ(t.toString(1),  L"0:01");
    ASSERT_EQ(t.toString(9),  L"0:09");
    ASSERT_EQ(t.toString(10), L"0:10");
    ASSERT_EQ(t.toString(59), L"0:59");
}

TEST(TimerTest, FormatsMinutesAndSeconds) {
    DummyHandler handler;
    Timer t(nullptr, &handler);
    ASSERT_EQ(t.toString(60),  L"1:00");
    ASSERT_EQ(t.toString(61),  L"1:01");
    ASSERT_EQ(t.toString(125), L"2:05");
}
