/**
 * @file Game.cpp
 * @author Mitchell McAuley
 */

#include "pch.h"
#include <wx/graphics.h>
#include "Game.h"
#include "FootBall.h"
#include "ItemBackground.h"
#include "Platform.h"
#include "Coin.h"
//#include "CoinVisitor.h"
#include "CollisionVisitor.h"
#include "Sparty.h"
#include "Score.h"
#include "Level.h"
#include "Enemy.h"
#include "CoinVisitor.h"
using namespace std;

/// Directory path for all game images
wstring imageDir = L"resources/images/";
/// Game area height in virtual pixels
const static int Height = 1024;

/**
 * Consstructor
 */
Game::Game()
{
}

/**
 * Draws the game and all its items
 * @param graphics, width, height: the context on which to draw and the dimensions of the image
 */
void Game::OnDraw(std::shared_ptr<wxGraphicsContext> graphics, int width, int height)
{
    //
    // Automatic Scaling
    //
    mScale = double(height) / double(Height);
    graphics->Scale(mScale, mScale);

    auto virtualWidth = (double)width / mScale;
    graphics->PushState();

    // Center view on the football horizontally so it stays in frame
    if (mFootBall)
    {
        double centerX = virtualWidth / 2.0;
        double dx = centerX - mFootBall->GetX();
        graphics->Translate(dx, 0);
    }

    // Draw background and all non-football items first
    for (auto& item : mItems)
    {
        if (!item)
        {
            continue;  // Skip null items
        }
        
        // Don't draw the football yet
        if (item != mFootBall)
        {
            item->Draw(graphics);
        }
    }

    // Draw the football last so it appears on top
    if (mFootBall)
    {
        mFootBall->Draw(graphics);
    }

    graphics->PopState();
}


/**
 * Accept a visitor for the collection
 * @param visitor The visitor for the collection
 */
void Game::Accept(Visitor* visitor)
{
    for (auto item : mItems)
    {
        item->Accept(visitor);
    }
}

/**
 * Accept a visitor for the collection
 * @param filename The visitor for the collection
 */
void Game::Save(const wxString& filename)
{
    wxXmlDocument xmlDoc;

    auto* root = new wxXmlNode(wxXML_ELEMENT_NODE, "level");
    xmlDoc.SetRoot(root);

    for (auto item : mItems)
    {
        item->XmlSave(root);
    }
    if (!xmlDoc.Save(filename, wxXML_NO_INDENTATION))
    {
        wxMessageBox("Write to XML failed");
        return;
    }
}
/**
 * Loads Level using LevelLoader class
 * @param levelFile level file
 */
void Game::Load(int levelFile)
{
    mItems.clear();
    mLevelComplete = false;
    mGameLost = false;
    mCurrentLevel = levelFile;  // Update the current level
    mSlidingBack = false;       // Reset sliding state
    mSlideProgress = 0.0;
    mBowserKicked = false;      // Reset Bowser kicked flag

    Level level(this);
    mFootBall = level.Load(levelFile);

    // If level load failed (null football), create a default football to prevent crash
    if (!mFootBall)
    {
        wxLogError(L"Failed to load level %d, creating default football", levelFile);
        mFootBall = make_shared<FootBall>(this, L"resources/images/footballMid.png");
        mFootBall->SetLocation(100, 800);
        Add(mFootBall); // Add to game items
    }

    /// Make sure all the coins know when it's level 2
    if (levelFile == 2)
    {
        CoinVisitor visitor(true);
        Accept(&visitor);
    }
}

/**
 * updates the position of every item in the game.
 * @param elapsed, velocity The amount of time since the last refresh; the velocity of the football
 */
void Game::Update(double elapsed, double velocity)
{
    // If level complete, freeze everything
    if (mLevelComplete)
    {
        return;
    }

    // Handle sliding animation - slide everything left (backwards)
    if (mSlidingBack)
    {
        mSlideProgress += elapsed * 2.0; // 0.5 seconds for full animation (much faster)
        
        if (mSlideProgress >= 1.0)
        {
            // Animation complete - load the target level
            mSlidingBack = false;
            mSlideProgress = 0.0;
            Load(mTargetLevel);
            return;
        }
        
        // During sliding animation, scroll everything right (positive velocity)
        // This creates the effect of moving backwards to the previous level
        // Using the Scroll method to ensure cross-platform compatibility
        double slideVelocity = 2500.0; // Much faster slide for better Windows compatibility (positive = right direction)
        double slideScroll = elapsed * slideVelocity;
        
        // Scroll all items left to create the backward movement effect
        // Use Scroll() method instead of SetLocation() for better cross-platform support
        for (auto& item : mItems)
        {
            if (!item)
            {
                continue;  // Skip null items
            }
            
            item->Scroll(slideScroll);
            item->Update(elapsed);  // Update items during sliding so tilted image loads
        }
        
        // Also slide the football using Scroll
        if (mFootBall)
        {
            mFootBall->Scroll(slideScroll);
        }
        
        // During sliding animation, disable all collision detection and loss conditions
        // The football is invincible during the slide back to Level 2
        return;
    }

    double scroll = elapsed * velocity;

    // Scroll all items first so collisions/grounding are computed against the new positions
    for (auto& item : mItems)
    {
        if (!item)
        {
            continue;  // Skip null items
        }
        
        item->Scroll(scroll);
        item->Update(elapsed);
    }

    // After physics and scrolling, check out-of-bounds loss
    if (mFootBall && mFootBall->GetY() > Height/mScale)
    {
        mGameLost = true;
    }
}

/**
 * Handles the collisions for every item in the game
 * @param score the current score object
 */
void Game::CheckCollisions(Score* score)
{
    if (!mFootBall || !score) return;

    CollisionVisitor visitor(mFootBall);
    Accept(&visitor);

    Coin * coin = visitor.GetCoin();
    if (coin != nullptr && !coin->BeenCollected())
    {
        score->AddPoints(coin->GetValue());
        coin->Collected();
        //Erase(coin);
    }

    auto sparty = visitor.GetSparty();
    if (sparty != nullptr && !sparty->IsFalling())
    {
        sparty->StartFalling();
    }

}

/**
 * Erase this item from the game.
 * @param item the one we're trying to erase
 */
void Game::Erase(Item * item)
{
    mItems.erase(
        std::remove_if(mItems.begin(), mItems.end(),
            [&](const std::shared_ptr<Item>& it)
            {
                return item == it.get();
            }),
        mItems.end()
    );
}

void Game::StartSlidingBack(int targetLevel)
{
    mSlidingBack = true;
    mTargetLevel = targetLevel;
    mSlideProgress = 0.0;
}