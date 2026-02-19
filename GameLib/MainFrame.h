/**
 * @file MainFrame.h
 * @author Mitchell McAuley
 *
 * Definition of class Main Frame
 */
#ifndef MAINFRAME_H
#define MAINFRAME_H

#include "wx/wx.h"

class GameView;
/**
 * The top-level (main) frame of the application
 */
class MainFrame : public wxFrame {

private:
    /// The game view window that displays and manages the game content
    GameView *mGameView = nullptr;
    void OnExit(wxCommandEvent& event);
    void OnAbout(wxCommandEvent& event);

public:
    void Initialize();
};



#endif //MAINFRAME_H
