/**
 * @file Score.h
 * @author Charmi Koppolu
 *
 * Definition of class Score
 */

#ifndef SPARTANTOUCHDOWN_SCORE_H
#define SPARTANTOUCHDOWN_SCORE_H

/**
 * Score display and logic class for Spartan Touchdown.
 *
 * This class handles the player’s score, updates it when coins are collected,
 * shows it on the game window, and optionally decays over time.
 */
class Score
{
private:
    int mScore = 0;               ///< Current score
    double mElapsedSinceUpdate = 0.0; ///< Time accumulator for gradual changes

public:
    /// Constructor
    Score();

    /// Reset the score to zero
    void Reset();

    /// Add points to the score
    void AddPoints(int amount);

    /**
     * Get the current score
     * @return The player’s current score value
     */
    int GetScore() const { return mScore; }

    /// Update the score each frame (e.g., for decay effects)
    void Update(double elapsed);
    
    /// Draw the score on screen
    void Draw(std::shared_ptr<wxGraphicsContext> graphics, int width, int height);
};


#endif //SPARTANTOUCHDOWN_SCORE_H