/**
 * @file Item.h
 * @author Charmi Koppolu
 *
 * Base class for any item in our game.
 */

#ifndef SPARTANTOUCHDOWN_ITEM_H
#define SPARTANTOUCHDOWN_ITEM_H

#include <wx/graphics.h>
#include <wx/xml/xml.h>
#include <memory>
#include "Visitor.h"

class Game;

/**
 * Base class for any item in our game.
 */
class Item
{
private:
    /// Pointer to the game this item belongs to
    Game *mGame;

    /// X location for the center of the item (in pixels)
    double  mX = 0;
    /// Y location for the center of the item
    double  mY = 0;

    /// True if this item should be deleted safely next update
    bool mDeleteMe = false;

protected:
    Item(Game *game, std::wstring filename);

    /// The underlying Item image
    std::unique_ptr<wxImage> mImage;

    /// The bitmap we can display for this Item
    std::unique_ptr<wxBitmap> mBitmap;
public:
    virtual ~Item();
    /// Default constructor (disabled)
    Item() = delete;

    /// Copy constructor (disabled)
    Item(const Item &) = delete;

    /// Assignment operator
    void operator=(const Item &) = delete;

    /**
     * The X location of the item
     * @return X location in pixels
     */
    double GetX() const { return mX; }

    /**
     * The Y location of the item
     * @return Y location in pixels
     */
    double GetY() const { return mY; }

    /**
     * Set the item location
     * @param x X location in pixels
     * @param y Y location in pixels
     */
    void SetLocation(double x, double y) { mX = x; mY = y; }

    /**
     * Access the game this item is associated with.
     * @return Game*: game's ponter
     */
    Game* GetGame() const { return mGame; }

    //// Draw this item
    virtual void Draw(std::shared_ptr<wxGraphicsContext> graphics) = 0;

    /**
     * Accept a visitor
     * @param visitor The visitor we accept
     */
    virtual void Accept(Visitor* visitor) = 0;

    virtual wxXmlNode* XmlSave(wxXmlNode* parent);

    virtual void XmlLoad(wxXmlNode* parent);
    
    /**
     * Update the item throughout time
     * @param elapse
     */
    virtual void Update(double elapse) {};
    /**
     * Get the width value of said item
     * @return double object that holds the value
     */
    virtual double GetWidth() const { return mBitmap ? mBitmap->GetWidth() : 0; }

    /**
     * Get the height value of said item
     * @return double object that holds the value
     */
    virtual double GetHeight() const { return mBitmap ? mBitmap->GetHeight() : 0; }

    /**
     * Function that operate the scrolling functionality
     * @param scroll: the amount of unit
     */
    virtual void Scroll(double scroll) { SetLocation(mX + scroll, mY); }

    virtual bool CollisionTest(Item* item);

    /**
     * Get the ID string of this item.
     * @return A wxString containing the item’s ID
     */
    virtual wxString GetId() const { return wxEmptyString; }

    /**
     * Marks this item for deletion after update loop completes.
     */
    void MarkForDelete() { mDeleteMe = true; }

    /**
     * Check if the item is marked for deletion.
     * @return True if this item will be deleted on the next update
     */
    bool IsMarkedForDelete() const { return mDeleteMe; }
};


#endif //SPARTANTOUCHDOWN_ITEM_H