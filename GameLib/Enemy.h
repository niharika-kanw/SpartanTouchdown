/**
 * @file Enemy.h
 * @author nptra
 *
 * Definition of the Enemy class
 */

#ifndef SPARTANTOUCHDOWN_UOM_H
#define SPARTANTOUCHDOWN_UOM_H
#include <memory>
#include "Item.h"

class Game;

/**
 * Handles drawing, updating, and movement of enemy objects.
 */
class Enemy : public Item
{
private:
    /// Timer for oscillating enemy movement
    double mOscillationCountdown = 0;
    /// Amplitude of enemy oscillation
    int mAmplitude = 200;
    /// Ground height position for enemy movement
    int mGroundHeight;

public:
    Enemy() = delete;
    Enemy(const Enemy &) = delete;
    void operator=(const Enemy &) = delete;
    explicit Enemy(Game *game, std::wstring filename);
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;
    void Accept(Visitor* visitor) override;

    void Update(double elapsed) override;
    /**
     * Set movement boundaries for the enemy
     * @param minX The minimum X position
     * @param my The ground height position
     */
    void SetMovementBounds(double minX, double my);

    void XmlLoad(wxXmlNode* node) override;
};

#endif //SPARTANTOUCHDOWN_UOM_H