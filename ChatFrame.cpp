#include "ChatFrame.h"

wxBEGIN_EVENT_TABLE(ChatFrame, wxFrame)
    EVT_BUTTON(ID_SEND_BUTTON, ChatFrame::OnSend)
    EVT_TEXT_ENTER(ID_INPUT_BOX, ChatFrame::OnSend)
    EVT_TEXT(ID_INPUT_BOX, ChatFrame::OnInputChanged)
wxEND_EVENT_TABLE()

ChatFrame::ChatFrame(const wxString& title)
    : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(800, 600))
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

    inputBox = new wxTextCtrl(
        panel,
        ID_INPUT_BOX,
        "",
        wxDefaultPosition,
        wxDefaultSize,
        wxTE_PROCESS_ENTER
    );

    sendButton = new wxButton(panel, ID_SEND_BUTTON, "Send");
    sendButton->Disable();

    bottomSizer->Add(inputBox, 1, wxALL | wxEXPAND, 10);
    bottomSizer->Add(sendButton, 0, wxALL, 10);

    mainSizer->Add(bottomSizer, 0, wxEXPAND);

    panel->SetSizer(mainSizer);

    SetRoom("default");

    clientCore = new ClientCore();
    clientCore.connect();
    EventQueue eventQueue = clientCore.getEventQueue();

    std::vector<std::string> users;
    std::string type = "";

    do {
        ClientEvent clientEvent = eventQueue.tryPop();
        type = clientEvent.type;
        nlohmann::json data = clientEvent.data;

        std::string username = data.payload.value("senderID", "");
        std::string room = data.payload.value("roomID", "");
        std::string content = packet.payload.value("content", "");
        std::string timestamp = packet.payload.value("timestamp", "");
        if (username.length() > 0) {
            users.push_back(username);
            UpdateOnlineUsers();
            
            ChatMessage msg(username, room, content, timestamp);
            AppendMessage(msg);
        }
    } while (type.length() > 0);
}

void ChatFrame::OnSend(wxCommandEvent& event)
{
    wxString text = inputBox->GetValue().Trim().Trim(false);

    if (text.IsEmpty()) {
        return;
    }

    ChatMessage msg(
        "You",
        "default",
        std::string(text.mb_str()),
        ChatMessage::getCurrentTimestamp()
    );

    AppendMessage(msg);
    inputBox->Clear();
    sendButton->Disable();
    inputBox->SetFocus();
}

void ChatFrame::OnInputChanged(wxCommandEvent& event)
{
    wxString text = inputBox->GetValue().Trim().Trim(false);

    if (text.IsEmpty()) {
        sendButton->Disable();
    } else {
        sendButton->Enable();
    }
}

void ChatFrame::AppendMessage(const ChatMessage& message)
{
    messageView->AppendText(wxString::FromUTF8(message.format()) + "\n");
}

void ChatFrame::SetRoom(const wxString& roomName)
{
    roomLabel->SetLabel("Room: " + roomName);
}

void ChatFrame::UpdateOnlineUsers(const std::vector<std::string>& users)
{
    onlineUsersList->Clear();

    for (size_t i = 0; i < users.size(); ++i) {
        onlineUsersList->Append(wxString::FromUTF8(users[i]));
    }
}