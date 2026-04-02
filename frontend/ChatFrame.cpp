/**
 * @file ChatFrame.cpp
 * @brief Implements the ChatFrame class for chat UI and event handling.
 * 
 * This file contains the implementation of ChatFrame, including UI layout,
 * message sending, event polling, and updating the chat display based on
 * backend events received from ClientCore.
 * 
 * @author Jinil Desai
 * @author Gordon Su
 */

#include "ChatFrame.h"

wxBEGIN_EVENT_TABLE(ChatFrame, wxFrame)
    EVT_BUTTON(ID_SEND_BUTTON, ChatFrame::OnSend)
    EVT_TEXT_ENTER(ID_INPUT_BOX, ChatFrame::OnSend)
    EVT_TEXT(ID_INPUT_BOX, ChatFrame::OnInputChanged)
    EVT_TIMER(ID_POLL_TIMER, ChatFrame::OnTimer)
wxEND_EVENT_TABLE()

ChatFrame::ChatFrame(const wxString& title, ClientCore* core)
    : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(800, 600)),
      clientCore(core)
{
    wxPanel* panel = new wxPanel(this);

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    roomLabel = new wxStaticText(panel, wxID_ANY, "Room: Default");
    mainSizer->Add(roomLabel, 0, wxALL | wxEXPAND, 10);

    wxBoxSizer* middleSizer = new wxBoxSizer(wxHORIZONTAL);

    messageView = new wxTextCtrl(
        panel,
        wxID_ANY,
        "",
        wxDefaultPosition,
        wxDefaultSize,
        wxTE_MULTILINE | wxTE_READONLY
    );

    wxBoxSizer* usersSizer = new wxBoxSizer(wxVERTICAL);

    usersLabel = new wxStaticText(panel, wxID_ANY, "Online Users");
    onlineUsersList = new wxListBox(panel, wxID_ANY);

    usersSizer->Add(usersLabel, 0, wxLEFT | wxRIGHT | wxTOP, 10);
    usersSizer->Add(onlineUsersList, 1, wxALL | wxEXPAND, 10);

    middleSizer->Add(messageView, 3, wxALL | wxEXPAND, 10);
    middleSizer->Add(usersSizer, 1, wxEXPAND);

    mainSizer->Add(middleSizer, 1, wxEXPAND);

    wxBoxSizer* bottomSizer = new wxBoxSizer(wxHORIZONTAL);

    messageInput = new wxTextCtrl(
        panel,
        ID_INPUT_BOX,
        "",
        wxDefaultPosition,
        wxDefaultSize,
        wxTE_PROCESS_ENTER
    );

    sendButton = new wxButton(panel, ID_SEND_BUTTON, "Send");
    sendButton->Disable();

    bottomSizer->Add(messageInput, 1, wxALL | wxEXPAND, 10);
    bottomSizer->Add(sendButton, 0, wxALL, 10);

    mainSizer->Add(bottomSizer, 0, wxEXPAND);

    panel->SetSizer(mainSizer);

    SetRoom("default");

    pollTimer = new wxTimer(this, ID_POLL_TIMER);
    pollTimer->Start(100);

    if (clientCore == nullptr) {
        messageView->AppendText("[System] No client connection is attached to this window.\n");
    }
}

void ChatFrame::OnSend(wxCommandEvent& event)
{
    wxString text = messageInput->GetValue().Trim().Trim(false);

    if (text.IsEmpty()) {
        return;
    }

    if (clientCore != nullptr) {
        clientCore->sendMessage(std::string(text.mb_str()), "default");
    } else {
        messageView->AppendText("[Error] Cannot send message because the client is not connected.\n");
    }

    messageInput->Clear();
    sendButton->Disable();
    messageInput->SetFocus();
}

void ChatFrame::OnInputChanged(wxCommandEvent& event)
{
    wxString text = messageInput->GetValue().Trim().Trim(false);

    if (text.IsEmpty()) {
        sendButton->Disable();
    } else {
        sendButton->Enable();
    }
}

void ChatFrame::OnTimer(wxTimerEvent& event)
{
    ProcessEvents();
}

void ChatFrame::ProcessEvents()
{
    if (clientCore == nullptr) {
        return;
    }

    EventQueue& queue = clientCore->getEventQueue();

    while (!queue.empty()) {
        ClientEvent ev = queue.tryPop();

        if (ev.type.empty()) {
            continue;
        }

        if (ev.type == "message") {
            // Server sends payload with "sender"; keep a fallback for older "senderID"
            std::string sender = ev.data.value("sender", ev.data.value("senderID", ""));
            std::string room = ev.data.value("roomID", "");
            std::string content = ev.data.value("content", "");
            std::string timestamp = ev.data.value("timestamp", "");

            ChatMessage msg(sender, room, content, timestamp);
            AppendMessage(msg);
        }
        else if (ev.type == "online users") {
            if (ev.data.contains("users")) {
                std::vector<std::string> users =
                    ev.data["users"].get<std::vector<std::string>>();
                UpdateOnlineUsers(users);
            }
        }
        else if (ev.type == "error") {
            std::string message = ev.data.value("message", "Unknown error");
            messageView->AppendText(wxString("[Error] ") + wxString::FromUTF8(message.c_str()) + "\n");
        }
        else if (ev.type == "disconnected") {
            std::string message = ev.data.value("message", "Disconnected from server");
            messageView->AppendText(wxString("[Disconnected] ") + wxString::FromUTF8(message.c_str()) + "\n");
            sendButton->Disable();
        }
        else if (ev.type == "system") {
            std::string message = ev.data.value("message", "");
            messageView->AppendText(wxString("[System] ") + wxString::FromUTF8(message.c_str()) + "\n");
        }
        else if (ev.type == "login_result") {
            bool success = ev.data.value("success", false);
            std::string error = ev.data.value("error", "");

            if (success) {
                messageView->AppendText("[System] Login successful.\n");
            } else {
                messageView->AppendText(wxString("[Error] Login failed: ") + wxString::FromUTF8(error.c_str()) + "\n");
                sendButton->Disable();
            }
        }
    }
}

void ChatFrame::AppendMessage(const ChatMessage& message)
{
    messageView->AppendText(wxString::FromUTF8(message.format().c_str()) + "\n");
}

void ChatFrame::SetRoom(const wxString& roomName)
{
    roomLabel->SetLabel("Room: " + roomName);
}

void ChatFrame::UpdateOnlineUsers(const std::vector<std::string>& users)
{
    onlineUsersList->Clear();

    for (size_t i = 0; i < users.size(); ++i) {
        onlineUsersList->Append(wxString::FromUTF8(users[i].c_str()));
    }
}
