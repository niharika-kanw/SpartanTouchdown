/**
 * @file Fireball.cpp
 * @author Mitchell McAuley
 */

#include "pch.h"
#include "Fireball.h"
#include <cstdlib>
#include <random>

/// The speed of the fireball
const double Speed = 60;

/**
 * Construct the fireball
 * @param game the game this fireball is associated with
 * @param filename the image of the fireball
 */
Fireball::Fireball(Game* game, std::wstring filename) : Enemy(game, filename)
{
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<double> dist(-M_PI/6, M_PI/6);

    double theta = dist(rng);
    mTrajectory = { -Speed * cos(theta), -Speed * sin(theta) };

}
/**
 * updates the position of the fireball throughout time
 * @param elapsed the amount of time since the last frame
 */
void Fireball::Update(double elapsed)
{
    SetLocation(GetX() + mTrajectory.first * elapsed, GetY() + mTrajectory.second * elapsed);
    
    // Remove fireball if it goes off-screen (to prevent memory leak)
    if (GetY() < -100 || GetY() > 1200 || GetX() < -100 || GetX() > 20000)
    {
        MarkForDelete();
    }
}
