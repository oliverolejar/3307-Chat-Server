#ifndef LOGIN_FRAME_H
#define LOGIN_FRAME_H

#include <wx/wx.h>
#include <thread>
#include "ChatFrame.h"
#include "../backend/src/ClientCore.h"

class LoginFrame : public wxFrame {
public:
    LoginFrame();

private:
    wxTextCtrl* serverInput;
    wxTextCtrl* portInput;
    wxTextCtrl* timeoutInput;
    wxTextCtrl* usernameInput;
    wxButton* loginButton;
    wxStaticText* statusLabel;

    bool isConnecting;

    void OnLogin(wxCommandEvent& event);
    void OnClose(wxCloseEvent& event);
    void SetConnectingState(bool connecting, const wxString& status = "");

    wxDECLARE_EVENT_TABLE();
};

#endif
