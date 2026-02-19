/**
 * @file Fireball.h
 * @author Mitchell McAuley
 *
 * Definition of the Fireball class
 */
 
#ifndef FIREBALL_H
#define FIREBALL_H

#include "Enemy.h"

/**
 * Represents a fireball enemy that moves along a trajectory.
 */
class Fireball : public Enemy {
private:
    /// The fireball's movement direction (x, y) trajectory
    std::pair<double, double> mTrajectory;

public:
    Fireball(Game* game, std::wstring filename);
    void Update(double elapsed) override;

};



#endif //FIREBALL_H
