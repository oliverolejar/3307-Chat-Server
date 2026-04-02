/**
 * @file LoginFrame.h
 * @brief Declares the LoginFrame class responsible for handling user login UI.
 * 
 * This file defines the LoginFrame class, which provides the graphical interface
 * for entering server connection details and starting a login attempt.
 * It interacts with ClientCore to establish a backend connection and
 * launches the ChatFrame upon successful authentication.
 * 
 * @author Gordon Su
 */

#ifndef LOGIN_FRAME_H
#define LOGIN_FRAME_H

#include <wx/wx.h>
#include <thread>
#include "ChatFrame.h"
#include "../backend/src/ClientCore.h"

/**
 * @class LoginFrame
 * @brief A wxFrame that provides the login interface for the messaging client.
 * 
 * LoginFrame allows the user to enter a server address, port number, username,
 * and connection timeout value. It manages connection attempts,
 * displays status messages, and opens the ChatFrame upon successful login.
 * It also prevents the window from closing while a connection attempt is
 * in progress.
 */

class LoginFrame : public wxFrame {
public:
    /**
     * @brief Constructs the login window and initializes UI components.
     * 
     * Sets up text fields, labels, buttons, and event bindings needed
     * for the login process.
     */
    LoginFrame();

private:
    wxTextCtrl* serverInput;    ///< Text field for entering the server address.
    wxTextCtrl* portInput;      ///< Text field for entering the server port.
    wxTextCtrl* timeoutInput;   ///< Text field for entering the connection timeout in seconds.
    wxTextCtrl* usernameInput;  ///< Text field for entering the username.
    wxButton* loginButton;      ///< Button used to initiate the login attempt.
    wxStaticText* statusLabel;  ///< Label used to display connection status.

    bool isConnecting;  ///< Indicates whether a connection attempt is in progress.

    /**
     * @brief Handles the login button click event.
     * 
     * Validates user input, displays error messages when necessary, and initiates
     * an asynchronous connection attempt using ClientCore.
     * @param event The wxWidgets event associated with the login button click.
     */
    void OnLogin(wxCommandEvent& event);

    /**
     * @brief Handles the window close event.
     * 
     * Prevents the window from closing while a connection attempt is active.
     * @param event The wxWidgets close event.
     */
    void OnClose(wxCloseEvent& event);

    /**
     * @brief Updates the UI to reflect whether a connection attempt is active.
     * 
     * Disables or enables input fields and updates the login button label
     * and status message.
     * 
     * @param connecting True if a connection attempt is in progress.
     * @param status An optional status message to display (empty by default).
     */
    void SetConnectingState(bool connecting, const wxString& status = "");

    wxDECLARE_EVENT_TABLE();
};

#endif