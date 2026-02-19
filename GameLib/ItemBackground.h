/**
 * @file ItemBackground.h
 * @author Mitchell McAuley
 *
 * Definition of the Background item
 */
 
#ifndef ITEMBACKGROUND_H
#define ITEMBACKGROUND_H

#include "Item.h"

class Game;

/**
 * Background image
 */
class ItemBackground : public Item {
private:
    /// The underlying background image
    std::unique_ptr<wxImage> mBackgroundImage;

    /// The bitmap we can display for this background
    std::unique_ptr<wxBitmap> mBackgroundBitmap;

public:
    /// Default constructor (disabled)
    ItemBackground() = delete;
    /// Destructor (disabled)
    //~ItemBackground() = delete;
    ItemBackground(Game * game, std::wstring filename);
    /// Setter for virtualWidth
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /**
      * Accept a visitor
      * @param visitor The visitor we accept
      */
    void Accept(Visitor* visitor) override { visitor->VisitBackground(this); }

};



#endif //ITEMBACKGROUND_H
