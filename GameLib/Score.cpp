/**
 * @file Score.cpp
 * @author Charmi Koppolu
 *
 * Implementation of class Score
 */

#include "pch.h"
#include "Score.h"
#include <iomanip>
#include <sstream>
#include <wx/graphics.h>
/**
 * Constructor
 */
Score::Score()
{
    // No UI setup needed - we'll draw directly
}

/**
 * Resets score to zero and updates display.
 */
void Score::Reset()
{
    mScore = 0;
    mElapsedSinceUpdate = 0;
}

/**
 * Adds a given number of points to the score.
 * @param amount Number of points to add.
 */
void Score::AddPoints(int amount)
{
    mScore += amount;
    if (mScore < 0) mScore = 0; // prevent negative scores
}

/**
 * Optional per-frame update (for time-based scoring or decay)
 * @param elapsed Time since last frame in seconds
 */
void Score::Update(double elapsed)
{
    mElapsedSinceUpdate += elapsed;

    // Example: lose 1 point every 1 second
    while (mElapsedSinceUpdate >= 1.0)
    {
        if (mScore > 0)
        {
            mScore--;
        }
        mElapsedSinceUpdate -= 1.0; // Subtract 1.0 instead of resetting to 0
    }
}

/**
 * Draw the scoreboard
 * @param graphics, width, height: device to draw with dimensions
 */
void Score::Draw(std::shared_ptr<wxGraphicsContext> graphics, int width, int height)
{
    // Set up font and color for score display
    wxFont font(wxFontInfo(62).Bold());
    graphics->SetFont(font, wxColour(255, 0, 0)); // Red color

    // Format score text
    wxString scoreText = wxString::Format(L"%d", mScore);

    // Position score in top-right corner
    double textWidth, textHeight;
    graphics->GetTextExtent(scoreText, &textWidth, &textHeight);

    double x = width - textWidth - 10; // 20 pixels from right edge
    double y = 15; // 20 pixels from top

    // Draw the score
    graphics->DrawText(scoreText, x, y);
}