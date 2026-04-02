/**
 * @file main.cpp
 * @brief Entry point for the messaging client application.
 * 
 * This file initializes the wxWidgets application and displays the LoginFrame,
 * which allows the user to connect to the chat server. Once the login succeeds,
 * the application transitions to the ChatFrame.
 * 
 * @author Gordon Su, Jinil Desai
 */

#include <wx/wx.h>
#include "LoginFrame.h"

/**
 * @class MyApp
 * @brief wxWidgets application class responsible for initializing the UI.
 * 
 * MyApp creates and displays the LoginFrame when the application starts.
 */

class MyApp : public wxApp {
public:
    /**
     * @brief Initializes the application and shows the login window.
     * @return True if initialization succeeds.
     */
    virtual bool OnInit() {
        LoginFrame* login = new LoginFrame();
        login->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);