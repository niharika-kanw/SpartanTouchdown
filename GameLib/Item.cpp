/**
 * @file Item.cpp
 * @author Charmi Koppolu
 */

#include "pch.h"
#include "Item.h"
#include "Game.h"

/**
 * Constructor
 * @param game, filename The game this item is a member of, filename of the object
 */
Item::Item(Game* game, std::wstring filename) : mGame(game)
{

}

/**
 * Destructor
 */
Item::~Item()
{

}

/**
 * XML file saving function
 * @param parent: the parent frame that has these element's position
 * @return wxXmlNode*: pointer towards the file type?
 */
wxXmlNode* Item::XmlSave(wxXmlNode* parent)
{
    auto* itemNode = new wxXmlNode(wxXML_ELEMENT_NODE, "item");
    parent->AddChild(itemNode);
    itemNode->AddAttribute("x", wxString::Format("%.3f", GetX()));
    itemNode->AddAttribute("y", wxString::Format("%.3f", GetY()));
    return itemNode;
}

/**
 * XML loading function
 * @param node: the node that need to be loaded
 */
void Item::XmlLoad(wxXmlNode* node)
{
    double x = 0.0, y = 0.0;
    node->GetAttribute("x", "0").ToDouble(&x);
    node->GetAttribute("y", "0").ToDouble(&y);
    SetLocation(x, y);
}
/**
 * Checks for collision between Items
 * @param item
 * @return boolean indicates if the collision happens
 */
bool Item::CollisionTest(Item* item)
{

    auto itemLeft   = item->GetX() - item->GetWidth()  / 2.0;
    auto itemRight  = item->GetX() + item->GetWidth()  / 2.0;
    auto itemTop    = item->GetY() - item->GetHeight() / 2.0;
    auto itemBottom = item->GetY() + item->GetHeight() / 2.0;


    auto ourLeft    = GetX() - GetWidth()  / 2.0;
    auto ourRight   = GetX() + GetWidth()  / 2.0;
    auto ourTop     = GetY() - GetHeight() / 2.0;
    auto ourBottom  = GetY() + GetHeight() / 2.0;

    if (ourRight  < itemLeft  ||  // Completely to the left
        ourLeft   > itemRight ||  // Completely to the right
        ourTop    > itemBottom||  // Completely below
        ourBottom < itemTop)      // Completely above
    {
        return false;
    }

    return true;
}

/**
 * Draw this item
 * @param graphics Device context to draw on
 */
void Item::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    if (!mBitmap || !mBitmap->IsOk()) return;

    const double width  = mBitmap->GetWidth();
    const double height = mBitmap->GetHeight();

    graphics->DrawBitmap(*mBitmap,
                         GetX() - width / 2.0,
                         GetY() - height / 2.0,
                         width, height);
}