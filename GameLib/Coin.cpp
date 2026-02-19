/**
 * @file Coin.cpp
 * @author Joseph Vondrak
 *
 * Implementation of the Coin class
 */

#include "pch.h"
#include "Coin.h"
#include "Item.h"
#include "FootBall.h"
#include <wx/image.h>
#include <wx/xml/xml.h>
#include "Game.h"

/// The speed the coins exit the scree once they have been collected
const double ExitSpeed = 600;
/// The base speed the coins move when on level 2
const double Speed = 12;
/// The font size of the text the coins display when they have been ccllected
const int FontSize = 20;


/**
 * Constructor
 * @param game, filename, val: game item, directory of the Coin image and the value of the coin itself
 */
Coin::Coin(Game *game, std::wstring filename, int val) : Item(game, filename), mValue(val)
{
    mImage  = std::make_unique<wxImage>(filename, wxBITMAP_TYPE_PNG);
    mBitmap = std::make_unique<wxBitmap>(*mImage);

    if (!mBitmap || !mBitmap->IsOk())
    {
        wxLogError(L"Failed to load coin image: %s", filename.c_str());
    }
}

/**
 * Draw the image of Coin
 * @param graphics: the graphic object that need to be drawn
 */
void Coin::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    Item::Draw(graphics);

    if (mCollected)
    {
        graphics->SetFont(wxFontInfo(FontSize), *wxBLACK);
        graphics->DrawText(std::to_wstring(mValue), GetX(), GetY());
    }
}

/**
 * Return the pointer of the Coin to XML file
 * @param parent: the graphic object that need to be drawn
 * @return wxXmlNode*: pointer to the wxXmlNode value of the object
 */
wxXmlNode* Coin::XmlSave(wxXmlNode* parent)
{
//     auto* node = new wxXmlNode(wxXML_ELEMENT_NODE, "coin");
//     parent->AddChild(node);
//
//     node->AddAttribute("id",    mId);
//     node->AddAttribute("image", mImage);
//     node->AddAttribute("value", wxString::Format("%d", mValue));
//     node->AddAttribute("x",     wxString::Format("%.2f", GetX()));
//     node->AddAttribute("y",     wxString::Format("%.2f", GetY()));
     return parent;
}

/**
 * Call the XML load function on a coin
 * @param node: the coin node
 */
void Coin::XmlLoad(wxXmlNode *node)
{
    Item::XmlLoad(node);
}

/**
 * Update the position of the coin.
 * @param elapsed: the amount of time that the animation works
 */
void Coin::Update(double elapsed)
{
    if (mCollected)
    {
        SetLocation(GetX(), GetY() - elapsed * ExitSpeed);
    }
    if (mLevel2)
    {
        // double x = GetX() - GetGame()->GetFootBall()->GetX();
        // int dx = abs(x) > 1000 ? 0 : x > 0 ? 1 : -1;

        SetLocation(GetX() - Speed * elapsed, GetY());
    }
}