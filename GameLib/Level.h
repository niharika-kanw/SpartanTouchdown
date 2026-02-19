/**
 * @file Level.h
 * @author Mitchell McAuley
 *
 * Definition of Level class
 */
 
#ifndef LEVEL_H
#define LEVEL_H

#include "Game.h"
/**
 * Handles game level loading and XML declarations
 */
class Level {
private:
    /**
     * Represents an item declaration used in the level XML file
     */
    struct Declaration
    {
        /// Item ID
        std::wstring id;
        /// Image file path
        std::wstring image;
        /// Value of the item
        std::wstring value;
        /// Left-facing image file path
        std::wstring imgLeft;
        /// Right-facing image file path
        std::wstring imgRight;

        /**
         * Constructor for a Declaration
         * @param _id The item ID
         * @param _file The image file name
         */
        Declaration(std::wstring& _id, std::wstring& _file) : id(_id), image(_file) {}
    };

    /// Declarations loaded from the XML file
    std::vector<std::shared_ptr<Declaration>> mDeclarations;
    /// The game this level belongs to
    Game * mGame;
public:
    /**
     * The constructor
     * @param game the said game
     */
    Level(Game* game) : mGame(game) {}
    Level() = delete;
    ~Level() = default;

    std::shared_ptr<FootBall> Load(int level);
    void AddDeclaration(wxXmlNode * node);
    void XmlItem(wxXmlNode * node);

};



#endif //LEVEL_H
