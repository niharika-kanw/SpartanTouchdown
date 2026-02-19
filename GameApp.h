/**
 * @file GameApp.h
 * @author Mitchell McAuley
 *
 * Definition of the GameApp class
 */
 
#ifndef GAMEAPP_H
#define GAMEAPP_H

/**
 * Initializes and runs the main game application
 */
class GameApp : public wxApp
{
private:

public:
    bool OnInit() override;
};

#endif //GAMEAPP_H
