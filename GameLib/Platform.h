/**
 * @file Platform.h
 * @author Niharika Kanwar
 *
 * Platform class for the game
 */

#ifndef SPARTANTOUCHDOWN_PLATFORM_H
#define SPARTANTOUCHDOWN_PLATFORM_H

#include "Item.h"
#include <wx/bitmap.h>
#include <string>

/**
 * Class for platforms in the game
 */
class Platform : public Item
{
private:
    double mWidth;          ///< Width of the platform
    double mHeight;         ///< Height of the platform
    wxString mId;        ///< Platform ID from XML

    // Platform images (left, middle, right pieces)
    std::shared_ptr<wxBitmap> mLeftImage;   ///< Left piece image
    std::shared_ptr<wxBitmap> mMidImage;    ///< Middle piece image
    std::shared_ptr<wxBitmap> mRightImage;  ///< Right piece image

public:
    /// Constructor for the Platform class
    Platform(Game* game, std::wstring filename, std::wstring left, std::wstring right);

    /**
     * Destructor
     */
    virtual ~Platform() = default;

    /**
     * Load the platform images
     * @param leftImg Path to left image
     * @param midImg Path to middle image
     * @param rightImg Path to right image
     */
    void LoadImages(const std::string& leftImg, const std::string& midImg, const std::string& rightImg);

    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /**
     * Accept a visitor
     * @param visitor The visitor we accept
     */
    void Accept(Visitor* visitor) override;

    /**
     * Get platform width
     * @return Width in pixels
     */
    double GetWidth() const override { return mWidth; }

    /**
     * Get platform height
     * @return Height in pixels
     */
    double GetHeight() const override { return mHeight; }

    /**
     * Get platform ID
     * @return Platform ID string
     */
    wxString GetId() const override { return mId; }

    void XmlLoad(wxXmlNode* parent) override;
};

#endif //SPARTANTOUCHDOWN_PLATFORM_HARTANTOUCHDOWN_PLATFORM_H