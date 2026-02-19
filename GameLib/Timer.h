/**
* @file Timer.h
 * @author Mitchell McAuley
 *
 * Definition of the Timer class
 */


#ifndef TIMER_H
#define TIMER_H

#include "Item.h"

/**
 * Timer class inheriting from wxStopWatch
 */
class Timer{

private:
    /// The timer that allows for animation
    wxTimer mAnimationTimer;
    /// Stopwatch used to measure elapsed time
    wxStopWatch mStopWatch;
    /// The last stopwatch time
    long mTime = 0;
    /// Accumulates the elapsed time until one second has passed
    long mSecond = 0;
    /// If true, do not advance the visible timer
    bool mPaused = false;
    /// The number that gets displayed on the screen. Starts at 60.
    int mClock = 0;
public:
    /// Constructor
    Timer(wxFrame *parent, wxEvtHandler* handler);
    //void Initialize(wxFrame *parent);
    double OnTimer();
    /// Formats the countdown variable to minutes:seconds in a wxString so I can pass it to certain functions.
    wxString toString(int countdown);

    /// Pause and unpause the timer
    void Reset();
    /**
     * Pausing function for timer
     * @param paused state of the timer
     */
    void Pause(bool paused) { mPaused = paused; }

    /// Draw the timer text on the game canvas
    void Draw(std::shared_ptr<wxGraphicsContext> gc);

#ifdef UNIT_TESTS
    /// Test-only: expose current clock value for assertions
    int GetClockForTest() const { return mClock; }
#endif
};



#endif //TIMER_H
