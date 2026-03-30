#include "LoginFrame.h"

LoginFrame::LoginFrame()
    : wxFrame(nullptr, wxID_ANY, "Login", wxDefaultPosition, wxSize(400, 300))
{
    wxPanel* panel = new wxPanel(this);

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    serverInput = new wxTextCtrl(panel, wxID_ANY, "127.0.0.1");
    portInput = new wxTextCtrl(panel, wxID_ANY, "8080");
    usernameInput = new wxTextCtrl(panel, wxID_ANY);
    loginButton = new wxButton(panel, wxID_ANY, "Login");

    mainSizer->Add(new wxStaticText(panel, wxID_ANY, "Server address:"), 0, wxALL, 10);
    mainSizer->Add(serverInput, 0, wxALL | wxEXPAND, 10);

    mainSizer->Add(new wxStaticText(panel, wxID_ANY, "Port:"), 0, wxLEFT | wxRIGHT | wxTOP, 10);
    mainSizer->Add(portInput, 0, wxALL | wxEXPAND, 10);

    mainSizer->Add(new wxStaticText(panel, wxID_ANY, "Username:"), 0, wxLEFT | wxRIGHT | wxTOP, 10);
    mainSizer->Add(usernameInput, 0, wxALL | wxEXPAND, 10);

    mainSizer->Add(loginButton, 0, wxALL | wxALIGN_RIGHT, 10);

    panel->SetSizer(mainSizer);

    loginButton->Bind(wxEVT_BUTTON, &LoginFrame::OnLogin, this);
}

void LoginFrame::OnLogin(wxCommandEvent& event)
{
    wxString address = serverInput->GetValue().Trim().Trim(false);
    wxString portText = portInput->GetValue().Trim().Trim(false);
    wxString username = usernameInput->GetValue().Trim().Trim(false);

    if (address.IsEmpty()) {
        wxMessageBox("Server address cannot be empty.", "Connection Error", wxOK | wxICON_ERROR);
        return;
    }

    if (username.IsEmpty()) {
        wxMessageBox("Username cannot be empty.", "Login Error", wxOK | wxICON_ERROR);
        return;
    }

    long portLong = 0;
    if (!portText.ToLong(&portLong) || portLong <= 0 || portLong > 65535) {
        wxMessageBox("Port must be a number between 1 and 65535.", "Connection Error", wxOK | wxICON_ERROR);
        return;
    }

    ClientCore* core = new ClientCore();

    bool connected = core->connect(
        std::string(address.mb_str()),
        static_cast<int>(portLong),
        std::string(username.mb_str())
    );

    if (!connected) {
        wxMessageBox(
            wxString::FromUTF8(core->getLastError().c_str()),
            "Connection Error",
            wxOK | wxICON_ERROR
        );
        delete core;
        return;
    }

    ChatFrame* chat = new ChatFrame("Messaging App", core);
    chat->Show(true);

    Close();
}