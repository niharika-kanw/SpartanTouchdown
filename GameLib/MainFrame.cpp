/**
 * @file MainFrame.cpp
 * @author Mitchell McAuley
 *
 * Implementation of the Main Frame
 */

#include "pch.h"
#include "MainFrame.h"
#include "GameView.h"
#include "ids.h"

/**
 * Initialize the MainFrame window.
 */
void MainFrame::Initialize()
{
    Create(nullptr, wxID_ANY, L"Spartan Touchdown", wxDefaultPosition, wxSize(1000, 800));

    auto sizer = new wxBoxSizer(wxVERTICAL);
    mGameView = new GameView();
    mGameView->Initialize(this);
    sizer->Add(mGameView, 1, wxEXPAND | wxALL);
    SetSizer(sizer);
    Layout();
    
    // Create menu bar with Levels menu
    auto menuBar = new wxMenuBar();
    auto levelsMenu = new wxMenu();
    auto fileMenu = new wxMenu();
    auto helpMenu = new wxMenu();

    //helpMenu->Append(wxID_ABOUT, "&About\tF1", "Show about dialog");

    levelsMenu->Append(IDM_LEVEL0, L"&Level 0");
    levelsMenu->Append(IDM_LEVEL1, L"&Level 1");
    levelsMenu->Append(IDM_LEVEL2, L"&Level 2");
    levelsMenu->Append(IDM_LEVEL3, L"&Level 3");

    menuBar->Append(fileMenu, L"&File");
    menuBar->Append(levelsMenu, L"&Levels");
    menuBar->Append(helpMenu, L"&Help");
    SetMenuBar(menuBar);
    
    CreateStatusBar(1, wxSTB_SIZEGRIP, wxID_ANY);
    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnExit, this, wxID_EXIT);
    Bind(wxEVT_COMMAND_MENU_SELECTED, &MainFrame::OnAbout, this, wxID_ABOUT);

    helpMenu->Append(wxID_ABOUT, "&About\tF1", "Show about dialog");
    fileMenu->Append(wxID_EXIT, "E&xit\tAlt-X", "Quit this program");

}

/**
 * About menu option handler
 * @param event
 */
void MainFrame::OnAbout(wxCommandEvent& event)
{
    wxMessageBox(L"SpartanTouchdown",
                 L"About Spartan Touchdown",
                 wxOK,
                 this);
}

/**
 * Exit menu option handlers
 * @param event: event handler
 */
void MainFrame::OnExit(wxCommandEvent& event)
{
    Close(true);
}


