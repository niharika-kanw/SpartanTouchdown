/**
 * @file Bowser.h
 * @author Trang Nguyen
 *
 * Definition of the Bowser class
 */

#ifndef SPARTANTOUCHDOWN_BOWSER_H
#define SPARTANTOUCHDOWN_BOWSER_H

#include <memory>
#include "Item.h"

class Game;
/**
 * Definition of the Bowser class
 */
class Bowser : public Item
{
private:
    /// Whether bowser is dead or not
    bool mDead = false;
    /// Time until the next fireball
    double mFireballCountdown = 0;
    /// Timer for oscillating movement
    double mOscillationCountdown = 0;
    /// Amplitude of Bowser’s oscillation
    int mAmplitude = 25;

    /// Where bowser should originally be pinned in the game before movement starts
    int mGroundHeight;
    /// Bowser’s base X position
    int mBaseX;
    /// Original width of Bowser to maintain size consistency
    int mBaseW = 0;
    /// Original height of Bowser to maintain size consistency
    int mBaseH = 0;

public:
    /// Disable copy constructor
    Bowser(const Bowser&) = delete;
    /// Disable default assignment
    void operator=(const Bowser &) = delete;
    /// Constructor
    explicit Bowser(Game *game, std::wstring filename);
    /// Draw Bowser on the screen
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;
    /// Accept a visitor
    void Accept(Visitor *visitor) override;
    /// Update Bowser each frame
    void Update(double elapse) override;
    /// Kill bowser
    void Died(bool dead);
    /// Check if Bowser is dead
    /// @return True if Bowser is dead, false otherwise
    bool IsDead() { return mDead; }
    /// Kick the football (tilt bowser and send football back)
    void KickFootball();
    /// Load Bowser from XML node
    /// @param node The XML node to load from
    void XmlLoad(wxXmlNode* node) override;
    /// Handle scrolling for Bowser
    void Scroll(double scroll) override;

};


#endif //SPARTANTOUCHDOWN_BOWSER_H
