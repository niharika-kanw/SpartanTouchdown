/**
 * @file Platform.cpp
 * @author Niharika Kanwar
 *
 * Implementation of class Platform
 */

#include "pch.h"
#include "Platform.h"
#include "Game.h"
#include "Visitor.h"
#include <wx/filename.h>

/**
 * Constructor
 * @param game The game this platform belongs to
 * @param mid Path to the middle platform image
 * @param left Path to the left platform image
 * @param right Path to the right platform image
 */
Platform::Platform(Game* game, std::wstring mid, std::wstring left, std::wstring right) : Item(game, mid)
{
    mMidImage = std::make_shared<wxBitmap>(wxString(mid), wxBITMAP_TYPE_ANY);
    if (left.empty() || right.empty())
    {
        mLeftImage = std::make_shared<wxBitmap>(wxString(left), wxBITMAP_TYPE_ANY);
        mRightImage = std::make_shared<wxBitmap>(wxString(right), wxBITMAP_TYPE_ANY);
    }
}

/**
 * Load the platform images
 * @param leftImg Path to left image
 * @param midImg Path to middle image
 * @param rightImg Path to right image
 */
void Platform::LoadImages(const std::string& leftImg, const std::string& midImg, const std::string& rightImg)
{
    // Get the images directory path from Game
    std::wstring imageDir = L"resources/images/";

    // Load left image
    if (!leftImg.empty()) {
        mLeftImage = std::make_shared<wxBitmap>(imageDir + wxString(leftImg), wxBITMAP_TYPE_ANY);
    }

    // Load middle image
    if (!midImg.empty()) {
        mMidImage = std::make_shared<wxBitmap>(imageDir + wxString(midImg), wxBITMAP_TYPE_ANY);
    }

    // Load right image
    if (!rightImg.empty()) {
        mRightImage = std::make_shared<wxBitmap>(imageDir + wxString(rightImg), wxBITMAP_TYPE_ANY);
    }
}

/**
 * draw the platform.
 * @param graphics Graphics context to draw on
 */
void Platform::Draw(std::shared_ptr<wxGraphicsContext> graphics)
{
    if (!graphics) return;

    double x = GetX();
    double y = GetY();

    // Calculate drawing positions (center-based to top-left based)
    double drawX = x - mWidth / 2.0;
    double drawY = y - mHeight / 2.0;

    // Draw left piece
    if (mLeftImage && mLeftImage->IsOk()) {
        double leftWidth = mLeftImage->GetWidth();
        graphics->DrawBitmap(*mLeftImage, drawX, drawY, leftWidth, mHeight);
    }

    // Draw middle pieces (repeat to fill width)
    if (mMidImage && mMidImage->IsOk()) {
        double midWidth = mMidImage->GetWidth();
        double leftWidth = mLeftImage ? mLeftImage->GetWidth() : 0;
        double rightWidth = mRightImage ? mRightImage->GetWidth() : 0;
        double middleSpace = mWidth - leftWidth - rightWidth;

        double currentX = drawX + leftWidth;
        while (currentX < drawX + mWidth - rightWidth) {
            double pieceWidth = std::min(midWidth, drawX + mWidth - rightWidth - currentX);
            graphics->DrawBitmap(*mMidImage, currentX, drawY, pieceWidth, mHeight);
            currentX += midWidth;
        }
    }

    // Draw right piece
    if (mRightImage && mRightImage->IsOk()) {
        double rightWidth = mRightImage->GetWidth();
        double rightX = drawX + mWidth - rightWidth;
        graphics->DrawBitmap(*mRightImage, rightX, drawY, rightWidth, mHeight);
    }
}

/**
 * Accept a visitor
 * @param visitor The visitor we accept
 */
void Platform::Accept(Visitor* visitor)
{
    if (visitor) {
        visitor->VisitPlatform(this);
    }
}

/**
 * Reads an xml node for dimensions and location of platform
 * @param node the node containing information about the platform
 */
void Platform::XmlLoad(wxXmlNode* node)
{
    Item::XmlLoad(node);

    node->GetAttribute("width", "0").ToDouble(&mWidth);
    node->GetAttribute("height", "0").ToDouble(&mHeight);
}
