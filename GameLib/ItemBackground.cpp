/**
 * @file ItemBackground.cpp
 * @author Mitchell McAuley
 *
 * Implementation of ItemBackground class
 */

#include "pch.h"
#include "ItemBackground.h"

using namespace std;

/// Game area height in virtual pixels
const static int Height = 1024;

/**
 * Create a background object
 * @param game the game this background is a part of
 * @param filename the file this background is associated with
 */
ItemBackground::ItemBackground(Game * game, std::wstring filename) : Item(game, filename)
{
    mBackgroundImage = make_unique<wxImage>(filename, wxBITMAP_TYPE_ANY);
    mBackgroundBitmap = make_unique<wxBitmap>(*mBackgroundImage);
    if (!mBackgroundBitmap->IsOk())
        wxLogError(L"Failed to load background image!");

}

/**
 * Draw this background.
 * @param graphics The context on which to draw
 */
void ItemBackground::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    double imageWidth = mBackgroundImage->GetWidth();
    double imageHeight = mBackgroundImage->GetHeight();
    
    graphics->DrawBitmap(*mBackgroundBitmap,
        GetX(), 0,
        imageWidth, imageHeight);
}