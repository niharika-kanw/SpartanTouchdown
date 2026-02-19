/**
 * @file GameView.cpp
 * @author Niharika Kanwar
 *
 * Implementation of the GameView class
 * Control all the elements that appear on the screen
 */

#include "pch.h"
#include "GameView.h"
#include "ids.h"
#include <wx/dcbuffer.h>
#include <wx/graphics.h>

/// Size of the loss text size
const int LossTextSize = 80;
/**
 * Initialize the view window.
 * @param parent Parent frame
 */
void GameView::Initialize(wxFrame* parent)
{
    Create(parent, wxID_ANY);
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    mTimer = new Timer(parent, this);

    mScore = new Score();

    Bind(wxEVT_PAINT, &GameView::OnPaint, this);
    Bind(wxEVT_TIMER, &GameView::OnTimer, this);
    Bind(wxEVT_KEY_DOWN, &GameView::OnKeyDown, this);
    Bind(wxEVT_KEY_UP, &GameView::OnKeyUp, this);

    parent->Bind(wxEVT_MENU, &GameView::OnLoadLevel0, this, IDM_LEVEL0);
    parent->Bind(wxEVT_MENU, &GameView::OnLoadLevel1, this, IDM_LEVEL1);
    parent->Bind(wxEVT_MENU, &GameView::OnLoadLevel2, this, IDM_LEVEL2);
    parent->Bind(wxEVT_MENU, &GameView::OnLoadLevel3, this, IDM_LEVEL3);

    mGame.Load(1);
    // Ensure first elapsed is small after loading level
    mTimer->Reset();
    if (mScore) mScore->Reset();
    mLevelBeginTimer = 1.5;
}

/**
 * Paint event handler.
 * @param event Paint event
 */
void GameView::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);

    auto gc = std::shared_ptr<wxGraphicsContext>(wxGraphicsContext::Create(dc));
    if (!gc) return;

    double elapsed = mTimer->OnTimer();
    if (elapsed > 0.05) elapsed = 0.05; // Clamp first frame elapsed time
    wxSize size = GetClientSize();

    // Handle Level Completion (including final level “Congratulations!”)
    if (mGame.IsLevelComplete())
    {
        // Pause the timer immediately when goalpost is triggered
        mTimer->Pause(true);

        // Special Handling for Level 3 Completion
        if (mCurrentLevel == 3)
        {
            // Start congratulations message timer if not already running
            if (mCongratsTimer < 0.0)
            {
                mCongratsTimer = 2.0; // display duration (seconds)
            }

            mCongratsTimer -= elapsed;

            // Draw last frame of gameplay
            mGame.OnDraw(gc, size.GetWidth(), size.GetHeight());

            // Draw timer and score while frozen
            mTimer->Draw(gc);
            if (mScore) mScore->Draw(gc, size.GetWidth(), size.GetHeight());

            // Animated "Congratulations!" message
            wxString msg = L"Congratulations!";

            // Progress animation: fade + slight zoom
            double progress = std::max(0.0, std::min(1.0, 2.0 - mCongratsTimer)); // from 0→1 over 2s
            mCongratsAlpha = progress;                    // fade in
            mCongratsScale = 1.0 + 0.1 * sin(progress * M_PI); // small bounce/zoom effect

            // Save and reset transform
            wxGraphicsMatrix saved = gc->GetTransform();
            wxGraphicsMatrix identity = gc->CreateMatrix(1, 0, 0, 1, 0, 0);
            gc->SetTransform(identity);

            // Use same font, apply scale
            wxFont font(wxFontInfo(90).Bold());
            gc->SetFont(font, wxColour(0, 0, 255, static_cast<int>(255 * mCongratsAlpha)));

            // Measure text size
            double tw = 0, th = 0;
            gc->GetTextExtent(msg, &tw, &th);

            // Center position
            wxSize winSize = GetClientSize();
            double cx = (winSize.GetWidth() - tw * mCongratsScale) / 2.0;
            double cy = (winSize.GetHeight() - th * mCongratsScale) / 2.0;

            // Apply scaling transform
            wxGraphicsMatrix transform = gc->CreateMatrix(mCongratsScale, 0, 0, mCongratsScale, cx, cy);
            gc->SetTransform(transform);

            // Draw the text
            gc->DrawText(msg, 0, 0);

            // Restore original transform
            gc->SetTransform(saved);

            // When the congratulations timer finishes, reload level 3
            if (mCongratsTimer <= 0.0)
            {
                mCongratsTimer = -1.0;
                mGame.Load(3);
                mTimer->Pause(false);
                mTimer->Reset();
                mCongratsAlpha = 0.0;
                mCongratsScale = 1.0;
                if (mScore) mScore->Reset();
                mLevelBeginTimer = 1.5; // show “Level 3 Begin” after message
            }

            return;
        }

        // Normal Level Complete Logic for Levels 0–2
        if (mLevelAdvanceTimer < 0.0)
        {
            mLevelAdvanceTimer = 2.0; // 2-second pause before next level
        }

        mLevelAdvanceTimer -= elapsed;
        if (mLevelAdvanceTimer <= 0.0)
        {
            mLevelAdvanceTimer = -1.0;

            mTimer->Pause(false);
            mTimer->Reset();
            if (mScore) mScore->Reset();

            // Advance to next level (but not beyond level 3)
            if (mCurrentLevel != 3)
            {
                mCurrentLevel++;
            }

            mGame.Load(mCurrentLevel);
            mTimer->Reset();

            if (mScore) mScore->Reset();
            mLevelBeginTimer = 1.5; // show “Level X Begin” after load

            return;
        }

        // Draw frozen frame
        mGame.OnDraw(gc, size.GetWidth(), size.GetHeight());

        // Draw timer and score while frozen
        mTimer->Draw(gc);
        if (mScore) mScore->Draw(gc, size.GetWidth(), size.GetHeight());

        // Draw centered “Level Complete!” overlay
        wxString msg = L"Level Complete!";

        wxGraphicsMatrix saved = gc->GetTransform();
        wxGraphicsMatrix identity = gc->CreateMatrix(1, 0, 0, 1, 0, 0);
        gc->SetTransform(identity);

        wxFont font(wxFontInfo(80).Bold());
        gc->SetFont(font, *wxBLUE);

        double tw = 0, th = 0;
        gc->GetTextExtent(msg, &tw, &th);

        wxSize winSize = GetClientSize();
        double cx = (winSize.GetWidth()  - tw) / 2.0;
        double cy = (winSize.GetHeight() - th) / 2.0;

        gc->DrawText(msg, cx, cy);
        gc->SetTransform(saved);

        return;
    }

    // Normal gameplay and other overlays
    mGame.OnDraw(gc, size.GetWidth(), size.GetHeight());

    // Draw timer on top
    mTimer->Draw(gc);

    // Draw score on top
    if (mScore)
    {
        mScore->Draw(gc, size.GetWidth(), size.GetHeight());
    }

    // Handle Game Lost State
    if (mGame.InLostState())
    {
        Lost(gc, elapsed);
        mTimer->Draw(gc);
        if (mScore)
        {
            mScore->Draw(gc, size.GetWidth(), size.GetHeight());
        }
        return;
    }

    // Handle Level Begin message
    if (mLevelBeginTimer > 0.0)
    {
        // Pause the timer while “Level Begin” message is showing
        mTimer->Pause(true);
        mLevelBeginTimer -= elapsed;

        wxString msg = wxString::Format(L"Level %d Begin", mCurrentLevel);

        wxGraphicsMatrix saved = gc->GetTransform();
        wxGraphicsMatrix identity = gc->CreateMatrix(1, 0, 0, 1, 0, 0);
        gc->SetTransform(identity);

        wxFont font(wxFontInfo(80).Bold());
        gc->SetFont(font, *wxBLUE);

        double tw = 0, th = 0;
        gc->GetTextExtent(msg, &tw, &th);

        wxSize winSize = GetClientSize();
        double cx = (winSize.GetWidth()  - tw) / 2.0;
        double cy = (winSize.GetHeight() - th) / 2.0;

        gc->DrawText(msg, cx, cy);
        gc->SetTransform(saved);

        // Resume gameplay after message disappears
        if (mLevelBeginTimer <= 0.0)
        {
            mTimer->Pause(false);
            mTimer->Reset();
        }

        return;
    }

    // Detect Bowser-triggered slide-back and reset score/timer
    if (mGame.IsSlidingBack())
    {
        // Reset both timer and score for the new level after bounce-back
        mTimer->Reset();
        mTimer->Pause(false);
        if (mScore) mScore->Reset();
    }

    // Normal game update during active play
    mGame.Update(elapsed, mVelocity);
    
    // Only check collisions if not sliding back (prevents losing during slide animation)
    if (!mGame.IsSlidingBack())
    {
        mGame.CheckCollisions(mScore);
    }

    if (mScore && !mGame.IsLevelComplete())
    {
        mScore->Update(elapsed);
    }
}


/**
 * Loading function of level 0
 * @param event event handler
 */
void GameView::OnLoadLevel0(wxCommandEvent& event)
{
    mCurrentLevel = 0;
    mGame.Load(mCurrentLevel);
    mTimer->Pause(false);
    mTimer->Reset();
    if (mScore) mScore->Reset();
}

/**
 * Loading function of level 1
 * @param event event handler
 */
void GameView::OnLoadLevel1(wxCommandEvent& event)
{
    mCurrentLevel = 1;
    mGame.Load(mCurrentLevel);
    mTimer->Pause(false);
    mTimer->Reset();
    if (mScore) mScore->Reset();

    // Start "Level Begin" display
    mLevelBeginTimer = 1.5;
}

/**
 * Loading function of level 2
 * @param event event handler
 */
void GameView::OnLoadLevel2(wxCommandEvent& event)
{
    mCurrentLevel = 2;
    mGame.Load(mCurrentLevel);
    mTimer->Pause(false);
    mTimer->Reset();
    if (mScore) mScore->Reset();

    // Start "Level Begin" display
    mLevelBeginTimer = 1.5;
}

/**
 * Loading function of level 3
 * @param event event handler
 */
void GameView::OnLoadLevel3(wxCommandEvent& event)
{
    mCurrentLevel = 3;
    mGame.Load(mCurrentLevel);
    mTimer->Pause(false);
    mTimer->Reset();
    if (mScore) mScore->Reset();

    // Start "Level Begin" display
    mLevelBeginTimer = 1.5;
}

/**
 * Saving the state of the game with name
 * @param event event handler
 */
void GameView::OnFileSaveAs(wxCommandEvent& event)
{
    wxFileDialog saveFileDialog(
        this,
        L"Save Level file",
        L"", L"",
        L"Level Files (*.xml)|*.xml",
        wxFD_SAVE | wxFD_OVERWRITE_PROMPT
    );

    if (saveFileDialog.ShowModal() == wxID_CANCEL)
    {
        return;
    }

    auto filename = saveFileDialog.GetPath();
    mGame.Save(filename);
}

/**
 * File Open menu handler
 * @param event Menu event
 */
void GameView::OnFileOpen(wxCommandEvent& event)
{
    wxFileDialog loadFileDialog(
        this,
        L"Load Level file",
        L"", L"",
        L"Level Files (*.xml)|*.xml",
        wxFD_OPEN | wxFD_FILE_MUST_EXIST
    );

    if (loadFileDialog.ShowModal() == wxID_CANCEL)
    {
        return;
    }

    auto filename = loadFileDialog.GetPath();
    //mGame.Load(filename);
    if (mScore) mScore->Reset();
    Refresh();
}

/**
 * Event handler for the timer
 * @param event the animation timer has gone off
 */
void GameView::OnTimer(wxTimerEvent& event)
{
    Refresh();
}
/**
 * Event handler for key being pressed
 * @param event A key has been pressed
 */
void GameView::OnKeyDown(wxKeyEvent& event)
{
    auto football = mGame.GetFootBall();
    if (!football) return;

    switch (event.GetKeyCode())
    {
    case WXK_RIGHT:
        mVelocity = -500;
        break;

    case WXK_LEFT:
        mVelocity = 500;
        break;

    case WXK_SPACE:
        football->Jump();
        break;
    }
}

/**
 * Event hendler for key being unpressed
 * @param event A key has been unpressed
 */
void GameView::OnKeyUp(wxKeyEvent& event)
{
    // auto football = mGame.GetFootBall();
    // if (!football) return;

    switch (event.GetKeyCode())
    {
    case WXK_RIGHT:
    case WXK_LEFT:
        mVelocity = 0;
        break;
    }
}

/**
 * You lose!
 * Display the text and start the countdown until you can start again
 * @param graphics, elapsed the graphics that need to be drawn, the amount of time
 */
void GameView::Lost(std::shared_ptr<wxGraphicsContext> graphics, double elapsed)
{
    // Pause the timer when game is lost
    mTimer->Pause(true);

    // start the countdown
    if (mLossCountdown < 0)
    {
        mLossCountdown = 1;
    }

    mLossCountdown -= elapsed;

    if (mLossCountdown <= 0)
    {
        mGame.SetLostState(false);
        mLossCountdown = -1;

        // Restarts on same level after loss
        mGame.Load(mCurrentLevel);

        mTimer->Reset();
        mTimer->Pause(false);  // Unpause the timer
        if (mScore) mScore->Reset();

        // Show "Level X Begin" after restart
        mLevelBeginTimer = 1.5;
    }

    // Draw centered "You lose!" overlay
    wxString msg = L"You lose!";

    // Save current transform (the game draw uses scaling)
    wxGraphicsMatrix saved = graphics->GetTransform();
    wxGraphicsMatrix identity = graphics->CreateMatrix(1, 0, 0, 1, 0, 0);
    graphics->SetTransform(identity);

    wxFont font(wxFontInfo(80).Bold());
    graphics->SetFont(font, *wxBLUE);

    double tw = 0, th = 0;
    graphics->GetTextExtent(msg, &tw, &th);

    wxSize winSize = GetClientSize();
    double cx = (winSize.GetWidth()  - tw) / 2.0;
    double cy = (winSize.GetHeight() - th) / 2.0;

    graphics->DrawText(msg, cx, cy);

    // Restore original game transform
    graphics->SetTransform(saved);
}
