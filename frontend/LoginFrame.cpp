/**
 * @file LoginFrame.cpp
 * @brief Implements the LoginFrame class for handling login UI and logic.
 * 
 * This file contains the implementation of the LoginFrame class,
 * including UI setup, event handling, and asynchronous connection logic
 * using ClientCore.
 * 
 * @author Gordon Su
 */

#include "LoginFrame.h"

wxBEGIN_EVENT_TABLE(LoginFrame, wxFrame)
    EVT_CLOSE(LoginFrame::OnClose)
wxEND_EVENT_TABLE()

LoginFrame::LoginFrame()
    : wxFrame(nullptr, wxID_ANY, "Login", wxDefaultPosition, wxSize(420, 320)),
      isConnecting(false)
{
    wxPanel* panel = new wxPanel(this);

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    serverInput = new wxTextCtrl(panel, wxID_ANY, "127.0.0.1");
    portInput = new wxTextCtrl(panel, wxID_ANY, "8080");
    timeoutInput = new wxTextCtrl(panel, wxID_ANY, "10");
    usernameInput = new wxTextCtrl(panel, wxID_ANY);
    loginButton = new wxButton(panel, wxID_ANY, "Login");
    statusLabel = new wxStaticText(panel, wxID_ANY, "");

    mainSizer->Add(new wxStaticText(panel, wxID_ANY, "Server address:"), 0, wxALL, 10);
    mainSizer->Add(serverInput, 0, wxLEFT | wxRIGHT | wxBOTTOM | wxEXPAND, 10);

    mainSizer->Add(new wxStaticText(panel, wxID_ANY, "Port:"), 0, wxLEFT | wxRIGHT | wxTOP, 10);
    mainSizer->Add(portInput, 0, wxLEFT | wxRIGHT | wxBOTTOM | wxEXPAND, 10);

    mainSizer->Add(new wxStaticText(panel, wxID_ANY, "Username:"), 0, wxLEFT | wxRIGHT | wxTOP, 10);
    mainSizer->Add(usernameInput, 0, wxLEFT | wxRIGHT | wxBOTTOM | wxEXPAND, 10);

    mainSizer->Add(new wxStaticText(panel, wxID_ANY, "Connection timeout (seconds):"), 0, wxLEFT | wxRIGHT | wxTOP, 10);
    mainSizer->Add(timeoutInput, 0, wxLEFT | wxRIGHT | wxBOTTOM | wxEXPAND, 10);

    mainSizer->Add(statusLabel, 0, wxLEFT | wxRIGHT | wxBOTTOM, 10);
    mainSizer->Add(loginButton, 0, wxALL | wxALIGN_RIGHT, 10);

    panel->SetSizer(mainSizer);

    loginButton->Bind(wxEVT_BUTTON, &LoginFrame::OnLogin, this);
}

void LoginFrame::SetConnectingState(bool connecting, const wxString& status)
{
    isConnecting = connecting;

    serverInput->Enable(!connecting);
    portInput->Enable(!connecting);
    usernameInput->Enable(!connecting);
    timeoutInput->Enable(!connecting);
    loginButton->Enable(!connecting);

    if (connecting) {
        loginButton->SetLabel("Connecting...");
    } else {
        loginButton->SetLabel("Login");
    }

    statusLabel->SetLabel(status);
    Layout();
}

void LoginFrame::OnLogin(wxCommandEvent& event)
{
    if (isConnecting) {
        return;
    }

    wxString address = serverInput->GetValue().Trim().Trim(false);
    wxString portText = portInput->GetValue().Trim().Trim(false);
    wxString username = usernameInput->GetValue().Trim().Trim(false);
    wxString timeoutText = timeoutInput->GetValue().Trim().Trim(false);

    if (address.IsEmpty()) {
        wxMessageBox("Server address cannot be empty.", "Connection Error", wxOK | wxICON_ERROR, this);
        return;
    }

    if (username.IsEmpty()) {
        wxMessageBox("Username cannot be empty.", "Login Error", wxOK | wxICON_ERROR, this);
        return;
    }

    long portLong = 0;
    if (!portText.ToLong(&portLong) || portLong <= 0 || portLong > 65535) {
        wxMessageBox("Port must be a number between 1 and 65535.", "Connection Error", wxOK | wxICON_ERROR, this);
        return;
    }

    long timeoutLong = 0;
    if (!timeoutText.ToLong(&timeoutLong) || timeoutLong <= 0 || timeoutLong > 120) {
        wxMessageBox("Timeout must be between 1 and 120 seconds.", "Connection Error", wxOK | wxICON_ERROR, this);
        return;
    }

    SetConnectingState(true, "Connecting... please wait.");

    std::string addressStr(address.mb_str());
    std::string usernameStr(username.mb_str());
    int port = static_cast<int>(portLong);
    int timeoutSeconds = static_cast<int>(timeoutLong);

    // Launch connection attempt in a background thread.
    std::thread([this, addressStr, port, usernameStr, timeoutSeconds]() {
        ClientCore* core = new ClientCore();
        bool connected = core->connect(addressStr, port, usernameStr, timeoutSeconds);
        std::string errorMessage = core->getLastError();

        // Update UI on the main thread.
        wxTheApp->CallAfter([this, core, connected, errorMessage]() {
            if (connected) {
                SetConnectingState(false, "Connected.");

                ChatFrame* chat = new ChatFrame("Messaging App", core);
                chat->Show(true);

                Close();
            } else {
                delete core;
                SetConnectingState(false, "");

                wxMessageBox(
                    wxString::FromUTF8(errorMessage.c_str()),
                    "Connection Error",
                    wxOK | wxICON_ERROR,
                    this
                );
            }
        });
    }).detach();
}

void LoginFrame::OnClose(wxCloseEvent& event)
{
    if (isConnecting) {
        wxMessageBox(
            "Please wait for the current connection attempt to finish.",
            "Connecting",
            wxOK | wxICON_INFORMATION,
            this
        );
        event.Veto();
        return;
    }

    event.Skip();
}