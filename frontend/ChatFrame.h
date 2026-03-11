#ifndef CHAT_FRAME_H
#define CHAT_FRAME_H

#include <wx/wx.h>
#include <wx/listbox.h>
#include <vector>
#include <string>
#include "ChatMessage.h"
#include "src/ClientCore.h"

class ChatFrame : public wxFrame {
public:
    ChatFrame(const wxString& title);

    void AppendMessage(const ChatMessage& message);
    void SetRoom(const wxString& roomName);
    void UpdateOnlineUsers(const std::vector<std::string>& users);

private:
    wxStaticText* roomLabel;
    wxStaticText* usersLabel;
    wxTextCtrl* messageView;
    wxListBox* onlineUsersList;
    wxTextCtrl* inputBox;
    wxButton* sendButton;
    ClientCore* clientCore;

    void OnSend(wxCommandEvent& event);
    void OnInputChanged(wxCommandEvent& event);
    
    wxDECLARE_EVENT_TABLE();
};

enum {
    ID_SEND_BUTTON = wxID_HIGHEST + 1,
    ID_INPUT_BOX
};

#endif