/**
 * @file Coin.h
 * @author Joseph Vondrak
 *
 * Definition of Coin class
 */


#ifndef COIN_H
#define COIN_H

#include <memory>
#include "Item.h"
#include <wx/bitmap.h>
#include <wx/xml/xml.h>

/**
* Coin Class
*/
class Coin : public Item {
private:
    /// The id of the Coin item
    wxString mId;
    /// Value of the coin (10 or 100)
    int mValue = 0;
    /// True if the coin has been collected
    bool mCollected = false;
    /// True if the coin is on level 2
    bool mLevel2 = false;

public:
    Coin() = delete;
    Coin(const Coin&) = delete;
    void operator=(const Coin&) = delete;

    Coin(Game* game, std::wstring filename, int value);

    /// Draw the coin
    void Draw(std::shared_ptr<wxGraphicsContext> graphics) override;

    /// Accept a visitor
    /// @param visitor The visitor object
    void Accept(Visitor* visitor) override { visitor->VisitCoin(this); }

    wxXmlNode* XmlSave(wxXmlNode* parent) override;
    void XmlLoad(wxXmlNode* node) override;

    /**
     * Get the value of said coin
     * @return the coin's value
     */
    int GetValue() const { return mValue; }
    /**
     * Get the value of said coin
     * @param value the coin's value
     */
    void SetValue(int value) { mValue = value; }

    /// When the coin has been collected by the player
    void Collected() { mCollected = true; }
    /// Check if the coin has been collected
    /// @return True if collected, false otherwise
    bool BeenCollected() const { return mCollected; }
    void Update(double elapsed) override;
    /// The coin must know when the game is on level 2
    void Level2() { mLevel2 = true; }

};

#endif // COIN_H