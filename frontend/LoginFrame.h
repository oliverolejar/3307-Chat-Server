#ifndef LOGIN_FRAME_H
#define LOGIN_FRAME_H

#include <wx/wx.h>
#include "ChatFrame.h"
#include "../backend/src/ClientCore.h"

class LoginFrame : public wxFrame {
public:
    LoginFrame();

private:
    wxTextCtrl* usernameInput;
    wxButton* loginButton;

    void OnLogin(wxCommandEvent& event);
};

#endif
