/**
 * @file Timer.cpp
 * @author Mitchell McAuley
 *
 * Implementation of the class Timer
 */

#include "pch.h"
#include "Timer.h"

#include <iomanip>
#include <sstream>

/// Size of the scoreboard text in virtual pixels
const int textSize = 60;
/**
 * Top left corner of the scoreboard in virtual pixels
 * @return wxPoint representing the top-left coordinates.
 */
const wxPoint ScoreboardTopLeft(150, 15);
/// One tick of the timer in milliseconds
const int oneSecond = 1000;
/// One tick of the animation timer in milliseconds
const int thirtyMilliseconds = 30;

/**
 * Constructor
 * @param parent The parent window frame
 * @param handler The event handler receiving timer events
 */
Timer::Timer(wxFrame * parent, wxEvtHandler* handler) : mAnimationTimer(handler)
{
    mAnimationTimer.Start(thirtyMilliseconds);
    mStopWatch.Start();
}

/**
 * Calculates the amount of elapsed time and decriments the timer on the screen.
 * @return elasped; the amount of time since the last OnTimer call
 */
double Timer::OnTimer()
{
    // Compute the time that has elapsed
    // since the last call to OnPaint.
    auto newTime = mStopWatch.Time();
    long diff = newTime - mTime;
    auto elapsed = (double)(diff) * 0.001;

    if (!mPaused)
    {
        mSecond += diff;
        if (mSecond >= oneSecond)
        {
            mClock++;
            mSecond = 0;
        }
    }

    mTime = newTime;
    return elapsed;
}
/**
 * Formats the countdown variable to minutes:seconds in a wxString so I can pass it to certain functions.
 * @param countdown The number of seconds to convert
 * @return A wxString containing the formatted time (MM:SS)
 */
wxString Timer::toString(int countdown)
{
    std::ostringstream oss;
    oss << countdown / 60 << ":" << std::setw(2) << std::setfill('0') << countdown % 60;
    return wxString(oss.str());
}

/**
 * When the player loses the game the timer must reset
 */
void Timer::Reset()
{
    mClock = 0;
    // Restart stopwatch and clear timing accumulators to avoid a huge first elapsed
    mStopWatch.Start();
    mTime = mStopWatch.Time();
    mSecond = 0;
}

/**
 * Draw the timer on the screen
 * @param gc: device to draw
 */
void Timer::Draw(std::shared_ptr<wxGraphicsContext> gc)
{
    if (!gc) return;
    // Draw time at the top-left, consistent across platforms
    gc->SetFont(wxFontInfo(textSize).Bold(), *wxRED);
    wxString msg = toString(mClock);
    gc->DrawText(msg, ScoreboardTopLeft.x, ScoreboardTopLeft.y);
}