#ifndef CHAT_FRAME_H
#define CHAT_FRAME_H

#include <wx/wx.h>
#include <wx/listbox.h>
#include <vector>
#include <string>
#include "../backend/src/ChatMessage.h"
#include "../backend/src/ClientCore.h"

class ChatFrame : public wxFrame {
public:
    ChatFrame(const wxString& title, ClientCore* core = nullptr);

    void AppendMessage(const ChatMessage& message);
    void SetRoom(const wxString& roomName);
    void UpdateOnlineUsers(const std::vector<std::string>& users);

private:
    wxStaticText* roomLabel;
    wxStaticText* usersLabel;
    wxTextCtrl* messageView;
    wxListBox* onlineUsersList;
    wxTextCtrl* messageInput;
    wxButton* sendButton;
    wxTimer* pollTimer;
    ClientCore* clientCore;

    void OnSend(wxCommandEvent& event);
    void OnInputChanged(wxCommandEvent& event);
    void OnTimer(wxTimerEvent& event);
    void ProcessEvents();

    wxDECLARE_EVENT_TABLE();
};

enum {
    ID_SEND_BUTTON = wxID_HIGHEST + 1,
    ID_INPUT_BOX,
    ID_POLL_TIMER
};

#endif
