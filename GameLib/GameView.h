/**
 * @file GameView.h
 * @author Niharika Kanwar
 *
 * Definition of the GameView class
 */

#ifndef SPARTANTOUCHDOWN_GAMEVIEW_H
#define SPARTANTOUCHDOWN_GAMEVIEW_H

#include "Game.h"
#include "Timer.h"
#include "Score.h"

/**
 * Handles all the menu options for the application and updates the game
 * with certain events
 */
class GameView : public wxWindow
{
private:
    /// The game instance that manages all game objects and logic
    Game mGame;
    /// Timer used to track frame updates and elapsed time
    Timer * mTimer;
    /// The current score being tracked in the game
    Score* mScore = nullptr;
    /// The horizontal velocity of the scrolling
    double mVelocity = 0.0;
    void OnPaint(wxPaintEvent& event);

    /// Time to display "Level X Begin" message
    double mLevelBeginTimer = -1.0;
    ///Countdown for level completion
    double mLevelAdvanceTimer = -1.0;
    /// Time to display loss message after loss
    double mLossCountdown = -1.0;
    /// Time to display "Congratulations!" message after completing final level
    double mCongratsTimer = -1.0;

    double mCongratsAlpha = 0.0;   ///< fade-in opacity (0–1)
    double mCongratsScale = 1.0;   ///< scale effect

    ///Current Level selection
    int mCurrentLevel = 1;

    void OnLoadLevel0(wxCommandEvent& event);
    void OnLoadLevel1(wxCommandEvent& event);
    void OnLoadLevel2(wxCommandEvent& event);
    void OnLoadLevel3(wxCommandEvent& event);

public:
    void Initialize(wxFrame* parent);

    void OnFileSaveAs(wxCommandEvent& event);
    void OnFileOpen(wxCommandEvent& event);
    void OnTimer(wxTimerEvent& event);
    void OnKeyUp(wxKeyEvent& event);
    void OnKeyDown(wxKeyEvent& event);
    void Lost(std::shared_ptr<wxGraphicsContext> graphics, double elapsed);
};
#endif //SPARTANTOUCHDOWN_GAMEVIEW_H