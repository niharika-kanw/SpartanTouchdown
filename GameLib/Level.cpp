/**
 * @file Level.cpp
 * @author Mitchell McAuley
 *
 * Implementation of the Level class
 */

#include "pch.h"
#include "Level.h"
#include "ItemBackground.h"
#include "Sparty.h"
#include "Coin.h"
#include <sstream>

#include "Bowser.h"
#include "Platform.h"
#include "Enemy.h"

using namespace std;

/// The path to the levels directory
const wstring fileDir = L"resources/levels/level";
/// The path to the image directory
const wstring imgDir = L"resources/images/";

/**
 * Implementation of the Load function
 * @param level: number indicates the level
 * @return shared_ptr<FootBall>: shared pointer to FootBall item
 */
shared_ptr<FootBall> Level::Load(int level)
{
    wxString file = fileDir + to_wstring(level) + L".xml";

    wxXmlDocument xmlDoc;
    if(!xmlDoc.Load(file))
    {
        wxMessageBox(L"Unable to load file");
        return nullptr;
    }

    mGame->Clear();

    // Get the XML document root node
    auto root = xmlDoc.GetRoot();
    long w = 0, h = 0, sx = 0, sy = 0;
    root->GetAttribute("width", "0").ToLong(&w);
    root->GetAttribute("height", "0").ToLong(&h);
    root->GetAttribute("start-x", "0").ToLong(&sx);
    root->GetAttribute("start-y", "0").ToLong(&sy);

    auto football = make_shared<FootBall>(mGame, imgDir + L"footballMid.png");
    football->SetLocation(sx, sy);
    mGame->Add(football);

    //
    // Traverse the children of the root
    // node of the XML document in memory!!!!
    //
    auto node = root->GetChildren();

    auto declaration = node->GetChildren();
    for( ; declaration; declaration=declaration->GetNext())
    {
        AddDeclaration(declaration);
    }

    node = node->GetNext();
    auto item = node->GetChildren();
    for( ; item; item=item->GetNext())
    {
        XmlItem(item);
    }

    // The game must know about our knew football object
    return football;
}

/**
 * handles nodes under the 'declarations' portion of the xml file
 * @param node the node containing information on this declaration
 */
void Level::AddDeclaration(wxXmlNode * node)
{
    wstring id, image;
    id = node->GetAttribute(L"id", L"");
    image = node->GetAttribute(L"image", L"");

    // if platform
    bool plat = false;
    if (image.empty())
    {
        image = node->GetAttribute(L"mid-image", L"");
        plat = true;
    }

    auto dec = make_shared<Declaration>(id, image);

    if (plat)
    {
        dec->imgLeft = node->GetAttribute(L"left-image", L"");
        dec->imgRight = node->GetAttribute(L"right-image", L"");
    }

    dec->value = node->GetAttribute(L"value", L"-1");

    mDeclarations.push_back(dec);
}

/**
 * creates an object for the corresponding xml node
 * @param node xml node containing information about this object
 */
void Level::XmlItem(wxXmlNode * node)
{
    auto name = node->GetName();
    shared_ptr<Item> item;

    shared_ptr<Declaration> dec;
    wstring id = node->GetAttribute(L"id", "").ToStdWstring();
    for (const auto& decl : mDeclarations)
    {
        if (decl && decl->id == id)
            dec = decl;
    }

    // If declaration not found, skip this item
    if (!dec)
    {
        wxLogWarning(L"Declaration not found for id: %s", id.c_str());
        return;
    }

    wstring image = imgDir + dec->image;

    if (name == L"background")
    {
        item = make_shared<ItemBackground>(mGame, image);
    }
    else if (name == L"sparty")
    {
        item = make_shared<Sparty>(mGame, image);
    }
    else if (name == L"coin")
    {
        item = make_shared<Coin>(mGame, image, stoi(dec->value));
    }
    else if (name == L"platform" || name == L"wall")
    {
        item = make_shared<Platform>(mGame, image, imgDir + dec->imgLeft, imgDir + dec->imgRight);
    }
    else if (name == L"goalpost")
    {
        item = make_shared<GoalPost>(mGame, image);
    }
    else if (name == L"power-up")
    {
        item = make_shared<Sparty>(mGame, image);
    }
    else if (name == L"enemy")
    {
        item = make_shared<Enemy>(mGame, image);
    }
    else if (name == L"bowser")
    {
        item = make_shared<Bowser>(mGame, image);
    }

    if (item != nullptr)
    {
        item->XmlLoad(node);
        mGame->Add(item);
    }
}