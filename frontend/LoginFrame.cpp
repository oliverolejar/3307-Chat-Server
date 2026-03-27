#include "LoginFrame.h"

LoginFrame::LoginFrame()
    : wxFrame(nullptr, wxID_ANY, "Login", wxDefaultPosition, wxSize(400, 300))
{
    wxPanel* panel = new wxPanel(this);
    
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    usernameInput = new wxTextCtrl(panel, wxID_ANY);
    loginButton = new wxButton(panel, wxID_ANY, "Login");

    mainSizer->Add(new wxStaticText(panel, wxID_ANY, "Enter username:"), 0, wxALL, 10);
    mainSizer->Add(usernameInput, 0, wxALL | wxEXPAND, 10);
    mainSizer->Add(loginButton, 0, wxALL | wxALIGN_RIGHT, 10);

    panel->SetSizer(mainSizer);

    loginButton->Bind(wxEVT_BUTTON, &LoginFrame::OnLogin, this);
}

void LoginFrame::OnLogin(wxCommandEvent& event)
{
    wxString username = usernameInput->GetValue().Trim();

    if (username.IsEmpty()) {
        wxMessageBox("Username cannot be empty.");
        return;
    }

    ClientCore* core = new ClientCore();
    core->connect("127.0.0.1", 8080, std::string(username.mb_str()));
    ChatFrame* chat = new ChatFrame("Messaging App", core);
    chat->Show(true);

    Close();
}