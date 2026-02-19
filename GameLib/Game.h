/**
 * @file Game.h
 * @author Mitchell McAuley
 *
 * Definition of the Game class
 * where we manage main functionality of the game
 */
 
#ifndef GAME_H
#define GAME_H

#include <vector>
#include <memory>
#include <map>
#include <wx/graphics.h>
#include <wx/xml/xml.h>
#include "Item.h"
#include "FootBall.h"
#include "Score.h"
#include "GoalPost.h"

/**
 * Main class that keeps track of the game and everything inside of it
 */
class Game {
private:
    /// Scaling factors for virtual pixels
    double mScale = 1.0;
    /// The list of objects' pointer
    std::vector<std::shared_ptr<Item>> mItems;
    /// Pointer to the football object
    std::shared_ptr<FootBall> mFootBall;

    bool mLevelComplete = false;  ///< True when football reaches goalpost
    bool mGameLost = false; ///< True when the game is in the lost state
    /// Suppress loss check for a brief period after load
    double mStartupGrace = 0.0;
    /// Current level number
    int mCurrentLevel = 1;
    /// True when Bowser kicks football back to previous level
    bool mBowserKicked = false;
    /// True when football is sliding back to previous level
    bool mSlidingBack = false;
    /// Target level to slide back to
    int mTargetLevel = 0;
    /// Sliding animation progress (0.0 to 1.0)
    double mSlideProgress = 0.0;

    /**
     * Load an item from an XML node
     * @param node The XML node to load from
     */
    void XmlItem(wxXmlNode* node);
public:
    /// Default constructor
    Game();
    /// Draw all game elements
    void OnDraw(std::shared_ptr<wxGraphicsContext> graphics, int width, int height);

    /// Get the football object
    /// @return Shared pointer to the football
    std::shared_ptr<FootBall> GetFootBall() const { return mFootBall; }

    /// Check if the level is complete
    /// @return True if level is complete
    bool IsLevelComplete() const { return mLevelComplete; }
    /// Mark level as complete
    void SetLevelComplete() { mLevelComplete = true; }

    /// Accept a visitor for all game items
    void Accept(Visitor* visitor);
    /// Update the game each frame
    void Update(double elapsed, double velocity);
    /// Save the game state to a file
    void Save(const wxString& filename);
    /// Load a level
    void Load(int level);

    /// Get current level number
    /// @return The current level
    int GetCurrentLevel() const { return mCurrentLevel; }
    /// Set Bowser kicked flag
    void SetBowserKicked() { mBowserKicked = true; }
    /// Check if Bowser has kicked the football
    /// @return True if Bowser kicked the football
    bool IsBowserKicked() const { return mBowserKicked; }
    /// Start sliding animation to previous level
    /// @param targetLevel The level to slide back to
    void StartSlidingBack(int targetLevel);
    /// Check if the game is currently sliding back
    /// @return True if sliding back animation is active
    bool IsSlidingBack() const { return mSlidingBack; }
    /// Get current slide progress
    /// @return Progress value between 0.0 and 1.0
    double GetSlideProgress() const { return mSlideProgress; }
    /// Check collisions and update score
    void CheckCollisions(Score* score);

    /**
     * Show the state of the game
     * @return boolean indicate of the game's state
     */
    bool InLostState() const { return mGameLost; }

    /// Set lost state
    /// @param state True to mark the game as lost
    void SetLostState(bool state) { mGameLost = state; }

    /// Remove an item from the game
    void Erase(Item * item);

    /**
     * Clear the underlying vector
     */
    void Clear() { mItems.clear(); }
    /**
     * Add an item to the game
     * @param item the item that needs to be added
     */
    void Add(std::shared_ptr<Item> item) { mItems.push_back(item); }
};



#endif //GAME_H
